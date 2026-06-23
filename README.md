# `memstress` memory stress test tool

## 1. How to use:

Compile in debug mode as:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

or in release mode as:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Or use the provided Makefile:

```bash
make debug
make release
make clean
```

and run the tool as:

```bash
./build/memstress [options]
```