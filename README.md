# C++ OOP and Data Structures

A set of C++17 modules illustrating object-oriented design and classic data structures: a fraction class, an arbitrary-precision integer, dynamic and linear matrices behind a common interface, several sensor buffer implementations, generic lists and binary trees, and a cryptarithmetic solver.

## Modules

| Module | Contents | Main demo |
|---|---|---|
| `fractions/` | `fract` class: constructors, copy and assignment, getters and setters, instance counter | `fractions/main.cpp` |
| `bigint/` | `BigInt` class: addition, multiplication, `std::setw`-aware output, power series (Euler problem 48) | `bigint/main.cpp` |
| `matrices/` | `SafeMatrix` interface with `DynMatrix` (array of rows) and `LinearMatrix` (flat storage) | `matrices/main.cpp` |
| `sensor-buffers/` | `BaseSensorBuffer` and three derived buffers (vector, list, indexed FIFO) | `sensor-buffers/main.cpp` |
| `lists-trees/` | Generic doubly linked list `Liste<T>` and binary search tree `Arbre<T>` | `lists-trees/main.cpp` |
| `solver/` | `SolverSum`: backtracking solver for encoded additions such as `SEND + MORE = MONEY` | `solver/main.cpp` |

## Build

Requirements: GNU Make and a C++17 compiler (GCC or Clang).

```sh
make all          # builds the six executables in build/
make fractions    # builds a single module (same for the other module names)
make clean        # removes build/
```

Each executable is written to `build/<module>`:

```sh
./build/fractions
./build/bigint
./build/matrices
./build/lists-trees
./build/solver
```

The compiler and flags can be overridden:

```sh
make CXX=clang++ CXXFLAGS="-std=c++17 -O2 -Wall -Wextra"
```

## Running the sensor buffer demo

`sensor-buffers` reads its input from the current working directory. The small sample is provided in `sensor-buffers/data/sensors.txt`:

```sh
cp sensor-buffers/data/sensors.txt .
./build/sensor-buffers
```

The demo also times a large benchmark on `largedata.txt`. That file is not part of the repository; without it, the benchmark reports open errors and the small scenario still runs.

## Notes

- `solver` reports timings for a normal and an optimized search; the optimized version prunes branches column by column.
- Some demos print trace messages from the constructors and destructors of `fract`; this is intentional and shows object lifetimes.
- The demos use `assert` for self-checks. Build in debug mode to keep them active.

## Limitations

- The integer types in `BigInt` use `int` arithmetic in parts of the power-series computation, so the intermediate results of `serieInt` and `puissanceInt` overflow for larger arguments; `BigInt` itself is not affected.
- `lists-trees` and `matrices` are not exercised by automated tests; their `main.cpp` files serve as examples.
- No continuous integration is configured.

## Licensing

This project is released under the MIT License. See [LICENSE](LICENSE).
