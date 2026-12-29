# sphere

A C++ project using [raylib](https://www.raylib.com/).

## Layout

```
sphere/
├── CMakeLists.txt
├── Makefile
├── src/        # .cpp sources
├── include/    # project headers
├── assets/     # textures, sounds, shaders (copied next to the binary)
└── build/      # out-of-source build dir (git-ignored)
```

## Build & run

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
