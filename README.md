# sphere

A C++ project using [raylib](https://www.raylib.com/).

## Layout

```
sphere/
├── CMakeLists.txt
├── Makefile
├── run.sh      # build/run helper
├── src/        # .cpp sources
├── include/    # project headers
├── assets/     # textures, sounds, shaders (copied next to the binary)
└── build/      # out-of-source build dir (git-ignored)
```

## Build & run

Quickest:

```sh
./run.sh            # build debug + run
./run.sh release    # optimized build + run
./run.sh build      # build only
./run.sh cmake      # build with CMake + run
./run.sh clean      # delete build/
```

Manual CMake:

```sh
cmake -S . -B build
cmake --build build -j
./build/sphere
```

Or with plain make (output in `build/make/<debug|release>/`):

```sh
make          # debug build
make run      # build + run
make release  # optimized build
make clean
```

CMake uses a system-installed raylib if found, otherwise downloads it via CMake FetchContent.
