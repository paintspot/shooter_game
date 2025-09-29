# Top-Down Shooter (SFML, C++17)

Small top-down shooter example using SFML and CMake.

Build (Windows PowerShell):

```powershell
# create build directory
mkdir build; cd build
cmake .. -G "Visual Studio 16 2019"  # or use your preferred generator
cmake --build . --config Release
```

Or with MSYS/MinGW or Ninja:

```powershell
mkdir build; cd build
cmake .. -G "Ninja"
cmake --build .
```

Notes:
- You need SFML (2.5+) installed and discoverable by CMake. On Windows you can download the SDK from https://www.sfml-dev.org/
- Place a font file at `assets/arial.ttf` if you want the score to render. The game will run without it but the score won't be shown.
- The code is intentionally minimal and structured to be extended.

Tips if CMake doesn't find the right SFML SDK:
- Point CMake to a specific SFML installation using -DSFML_DIR. Examples (PowerShell):

```powershell
# SFML 2.6.2 in your Documents
cmake .. -DSFML_DIR="C:/Users/Korvfabriken/Documents/libraries/SFML-2.6.2/lib/cmake/SFML" -G "Ninja"

# or SFML 2.6.1 on E: drive
cmake .. -DSFML_DIR="E:/SFML-2.6.1/lib/cmake/SFML" -G "Visual Studio 17 2022"

# or SFML 3.0
cmake .. -DSFML_DIR="E:/SFML-3.0.0/lib/cmake/SFML" -G "Visual Studio 17 2022"
```

- Important: Use the SFML build that matches your compiler (MSVC vs MinGW). If you build with MSVC, link against MSVC-built SFML. If you use MinGW (GCC) toolchain, use MinGW-built SFML.
