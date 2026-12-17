#!/usr/bin/env python3
import argparse
import platform
import os
import difflib
import subprocess
import shutil
from dataclasses import dataclass
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

@dataclass
class Test:
  name: str
  path: Path

def collect_tests(root: Path):
  tests = []

  for case in sorted(root.rglob("*.zw")):
    if not case.is_file():
      continue

    tests.append(Test(name = case.name, path = case))

  return tests

def verify_tests(tests: list[Test], root: Path):
  has_missings = False
  for test in tests:
    base_path = root / test.name
    for ext in [".tokens", ".ast", ".hir", ".c"]:
      expected_path = base_path.with_suffix(".zw" + ext)

      if not os.path.exists(expected_path):
        print(f"error: missing '{ext}' file for '{test.name}' test.")
        has_missings = True

  if has_missings:
    print("note: try run with '--update' to generate expected files.")

  return not has_missings

def update_tests(tests: list[Test], compiler: Path, root: Path):
  cases_path = root.parent / "cases"

  for test in tests:
    base_path = root / test.name

    subprocess.run([str(compiler), "--emit-tokens", "--emit-ast", "--emit-hir", "--emit-c", "--emit-errors", "--skip-compilation", test.path],
                   cwd=root,
                   encoding="utf-8")

    for ext in [".tokens", ".tokens.errors", ".ast",  ".ast.errors", ".hir", ".hir.errors", ".c"]:
      source_path = test.path.with_suffix(".zw" + ext)
      if not os.path.exists(source_path):
        continue

      destination_path = base_path.with_suffix(".zw" + ext)
      shutil.move(source_path, destination_path)

def check_tests(tests: list[Test], compiler: Path, root: Path):
  cases_path = root.parent / "cases"

  passed = 0
  failed = 0

  for test in tests:
    base_path = root / test.name

    subprocess.run([str(compiler), "--emit-tokens", "--emit-ast", "--emit-hir", "--emit-c", "--emit-errors", "--skip-compilation", test.path],
                   cwd=root,
                   encoding="utf-8")

    for ext in [".tokens", ".tokens.errors", ".ast",  ".ast.errors", ".hir", ".hir.errors", ".c"]:
      actual_path = test.path.with_suffix(".zw" + ext)
      if not os.path.exists(actual_path):
        continue

      expected_path = base_path.with_suffix(".zw" + ext)

      actual = actual_path.read_text(encoding="utf-8")
      expected = expected_path.read_text(encoding="utf-8")

      if actual != expected:
        failed += 1
        diff = "".join(
            difflib.unified_diff(
              expected.splitlines(keepends=True),
              actual.splitlines(keepends=True),
              fromfile=f"expected/{test.name}",
              tofile=f"actual/{test.name}"
            )
          )
        print(diff)
      else:
        passed += 1

      os.remove(actual_path)

  return (passed, failed)

def main():
  # TODO: better test model and other shit, less hacks with `--skip-compilation`

  parser = argparse.ArgumentParser()
  parser.add_argument("--compiler", type=Path, default=Path("bin/zwangc.exe" if platform.system() == "Windows" else "bin/zwangc"))
  parser.add_argument("--tests-dir", type=Path, default=Path("tests/golden"))
  parser.add_argument("--update", action="store_true")
  args = parser.parse_args()

  root_dir = args.tests_dir.resolve()
  compiler = args.compiler.resolve()

  cases = collect_tests(root_dir / "cases")

  if args.update:
    update_tests(cases, compiler, root_dir / "expected")
    return

  if not verify_tests(cases, root_dir / "expected"):
    return

  passed, failed = check_tests(cases, compiler, root_dir / "expected")

  print(f"[golden]: {passed + failed} tests | {passed} passed | {failed} failed")

if __name__ == "__main__":
  main()
