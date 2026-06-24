# `memstress` memory stress test tool

## 1. How to compile:

For now debug and release builds are supported. You can build the tool as:

```bash
# -- debug build
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build

# -- release build
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

An interface to `make` is also provided:

```bash
make debug
make release
make clean
```
## 2. How to run:

Once built, you can run the tool as:

```bash
./build/memstress [options]
```

```terminaloutput
Usage:
  ./build/memstress (-s SIZE | -p PERCENTAGE) Options:
  -s, --size SIZE
        Amount to allocate (e.g. 1024M, 8G, 1T)

  -p, --percentage PERCENTAGE
        Percentage to fill [0-100]

  -e  --estimate
        Estimate the RAM bandwidth and exit

  -t, --time-to-run SECONDS
        Runtime duration (>0)
```

| option                        | description                                                                                                       |
|-------------------------------|-------------------------------------------------------------------------------------------------------------------|
| `-s`, `--size` <string>       | Specify the amount of memory to allocate (e.g. 1024M, 8G, 1T)                                                     |
| `-p`, `--percentage`  <float> | Specify the percentage with respect to the total available memory to fill [0.0-100.0]                             |
| `-e`, `--estimate`            | If specify, estimate the ram bandwidth and exit without continuing with the stress test.                          |
| `-t`, `--time-to-run` <int>     | Specify the runtime duration **for each individual benchmark** in seconds (>0). It applies if `-e` is not setted. |

> **Notes:**
> - One of `-s` or `-p` must be specified, but not both.

***Optionnal parameters***
- `-DITER_BW_ESTIMATION <int>`: set this option to override the default number of iterations for the bandwidth estimation. The default is 30 iterations. It applies only when `-e` is specified.
- `-DEVENT_FILENAME <filename>`: set this option to specify the filename for the event log. The default is `memstress_events.log`. It applies only when actual stress test is performed (i.e. when `-e` is not specified).
