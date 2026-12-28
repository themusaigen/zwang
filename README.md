# zwang

A statically-typed compilable language written in C++23. Inspired by C++/Rust.

> [!WARNING]
> The language is under development. The provided features, code examples, or syntax may not correspond to reality or may be changed at any time. Use it at your own risk.

The language is currently more for self-learning purposes than for practical ones. Also, if Zwang grows to a real language, it is not a killer of C/C++/Rust/etc and does not plan to be one.

## Overview / Features / Plans

0. No GC/RC. Zwang uses manual memory management + RAII (as C++).
1. No borrow checker. Zwang tries to be more strict with C++, but more free with Rust. This can lead to UB or footgun.
3. Conversion implicit-less.
4. Explicit copy/move semantics within the syntax.
5. Anything is private or immutable.
6. Builtin `Result<T, E>`, `Option<T>` into the syntax.
7. Exception-less. All `throw`, `try/catch` things is syntax sugar around `Result`.
8. Anything can throw an error, even destructor or constructor.
9. Defer. Defer can replace user-type's destructors.
10. Type algebra. (`A | B | C`, `A & B`, `A & ~B`)
11. No build system. Use language itself (`build.zw`) to compile complex program.

## Examples

See `examples` directory.

## Build from source

Requirements:
* GNU Make
* Git (Zwang will download [fmtlib](https://github.com/fmtlib/fmt), [TinyCC (libtcc)](https://repo.or.cz/tinycc.git))
* C++ compiler with C++23 support.
* (Optional) bear & clangd-tidy for static analysis with command `make tidy`


|C++ compiler|State|
|------------|-----|
|clang++|Supported & tested|
|g++|Supported & tested|
|clang-cl|Supported & tested|
|msvc|Supported & tested|
|mingw|Supported (maybe) & Untested|


> [!NOTE]
> `Supported & tested` means that I compiled `zwang` using this compiler, but it doesn’t mean that I always compile using it and check the compilation status. (Focus on the most commonly used compilers: g++/clang++ Linux)

```bash
git clone https://github.com/themusaigen/zwang.git
cd zwang
make BUILD_TYPE=release
```

`make` builds or rebuilds `zwangc`, `libzwang`, zwang's tests and runs them automatically.
`make` uses `BUILD_TYPE=debug` by default.

Use `make BUILD_TESTS=OFF` to build only `zwangc`, `libzwang`.
Use `make V=1` for verbosity.

## License

`zwang` is licensed under Apache2 License. See [LICENSE](LICENSE.txt) for details.

This project uses the following third-party libraries:
* **[doctest](https://github.com/doctest/doctest)** - licensed under the MIT License.
* **[fmt](https://github.com/fmtlib/fmt)** - licensed under the MIT License.
* **[TinyCC (libtcc)](https://repo.or.cz/tinycc.git)** - licensed under the GNU Lesser General Public License v2.1 (LGPL-2.1).

