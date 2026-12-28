#!/usr/bin/env python3
import argparse
import platform
import os
import sys
import difflib
import subprocess
import shutil
from dataclasses import dataclass
from pathlib import Path

stages = {
    "tokens": "lexer",
    "ast": "parser",
    "hir": "sema",
    "ir": "cfg",
    "c": "codegen"
}

@dataclass
class Test:
  name: str
  path: Path
  short_path: Path
  flags: list[str]

def collect_tests(root: Path):
  tests = []

  for case in sorted(root.rglob("*.zw")):
    if not case.is_file():
      continue

    tests.append(Test(name = case.name, path = case, short_path = case.relative_to(root), flags = []))

  for test in tests:
    with open(test.path, "r", encoding="utf-8") as file:
      line = file.readline()
      if "// check:" in line:
        test.flags = [flag.strip() for flag in line.split(":", 1)[1].strip().split(",") if flag.strip()]

  return tests

def update_or_check_tests(tests: list[Test], root: Path, compiler: Path, check: bool):
  has_missing = False

  if check:
    failed = 0
    passed = 0

  for test in tests:
    base_path = root / test.short_path

    for flag in test.flags:
      if flag != "errors" and flag not in stages:
        print(f"error: unknown flag '{flag}' in '{test.short_path}'", file=sys.stderr)
        if check:
          failed += 1
        continue

      if flag == "errors":
        result = subprocess.run([str(compiler), "-emit-" + flag, test.path],
                       cwd=root,
                       capture_output=True,
                       encoding="utf-8")
      else:
        result = subprocess.run([str(compiler), "-emit-" + flag, "-stop-after", stages[flag], test.path],
                       cwd=root,
                       capture_output=True,
                       encoding="utf-8")

      actual_path = test.path.with_suffix(".zw." + flag)
      expected_path = base_path.with_suffix(".zw." + flag)

      if not check:
        expected_path.parent.mkdir(parents=True, exist_ok=True)

      check_this_file = False
      read_from_stderr = False
      if result.returncode != 0:
        if flag == "errors":
          if not check:
            with open(expected_path, "w", encoding="utf-8") as file:
              file.write(result.stderr)

            print(f"updated: {test.short_path} ({flag})")
          else:
            read_from_stderr = True
            check_this_file = True
        else:
          print(f"error: {test.short_path} ({flag}) crashed with exit code {result.returncode}:", file=sys.stderr)
          print(result.stderr)

          if check:
            failed += 1

          actual_path.unlink(missing_ok=True)
      else:
        if flag == "errors":
          print(f"error: succesfully compiled, but expected to fail in test '{test.short_path}'", file=sys.stderr)
          if check:
            failed += 1
        elif not check:
          shutil.move(actual_path, expected_path)
          print(f"updated: {test.short_path} ({flag})")
        else:
          check_this_file = True

      if check_this_file:
        if read_from_stderr:
          actual = result.stderr
        else:
          actual = actual_path.read_text(encoding="utf-8")

        if os.path.exists(expected_path):
          expected = expected_path.read_text(encoding="utf-8")
        else:
          print(f"error: missing '{test.short_path}.{flag}' file.", file=sys.stderr)
          has_missing = True
          failed += 1
          if not read_from_stderr:
            actual_path.unlink(missing_ok=True)
          continue

        if actual != expected:
          failed += 1
          print(f"fail: {test.short_path} ({flag})")
          diff = "".join(
              difflib.unified_diff(
                expected.splitlines(keepends=True),
                actual.splitlines(keepends=True),
                fromfile=f"expected/{test.short_path}.{flag}",
                tofile=f"actual/{test.short_path}.{flag}"
              )
            )
          print(diff)
        else:
          passed += 1

        if not read_from_stderr:
            actual_path.unlink(missing_ok=True)

  if has_missing:
    print("note: run with --update to generate expected files.")

  if check:
    return (passed, failed)

def main():
  parser = argparse.ArgumentParser()
  parser.add_argument("--compiler", type=Path, default=Path("bin/zwangc.exe" if platform.system() == "Windows" else "bin/zwangc"))
  parser.add_argument("--tests-dir", type=Path, default=Path("tests/golden"))
  parser.add_argument("--update", action="store_true")
  args = parser.parse_args()

  root_dir = args.tests_dir.resolve()
  compiler = args.compiler.resolve()

  if not compiler.is_file():
    print(f"error: compiler not found at '{compiler}'", file=sys.stderr)
    sys.exit(1)

  cases = collect_tests(root_dir / "cases")

  if not cases:
    print(f"warning: no test cases found in '{root_dir / 'cases'}'", file=sys.stderr)
    sys.exit(0)

  if args.update:
    print(f"[golden]: updating expected files using {compiler.name}...")
    update_or_check_tests(cases, root_dir / "expected", compiler, check=False)
    return

  passed, failed = update_or_check_tests(cases, root_dir / "expected", compiler, check=True)

  print(f"[golden]: {passed + failed} tests | {passed} passed | {failed} failed")

  if failed > 0:
    sys.exit(1)

if __name__ == "__main__":
  main()
