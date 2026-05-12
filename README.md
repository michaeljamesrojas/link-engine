# Link Engine

A custom C/C++ game engine built from scratch, inspired by Pearl Abyss-style proprietary engines. No third-party game engines or high-level frameworks — every core system is implemented manually.

## Tech Stack

- **Language:** C++20
- **Rendering:** SDL2 + SDL2_Renderer
- **Audio:** SDL2_mixer
- **Fonts:** SDL2_ttf
- **Editor UI:** Dear ImGui (SDL2 + SDL_Renderer2 backend)
- **Serialization:** nlohmann/json (header-only)
- **File Dialogs:** tinyfiledialogs (source included)

## Prerequisites

### Windows

- [Visual Studio 2022](https://visualstudio.microsoft.com/) with the **Desktop development with C++** workload
- No additional installs needed — SDL2 libraries are included in `third_party/`

### Ubuntu 24.04

- GCC / G++, CMake, and pkg-config:
  ```bash
  sudo apt update
  sudo apt install build-essential cmake pkg-config
  ```
- SDL2 development libraries:
  ```bash
  sudo apt install libsdl2-dev libsdl2-ttf-dev libsdl2-mixer-dev
  ```

## Building

### Windows (Visual Studio)

1. Open `GE/GE.vcxproj` in Visual Studio 2022.
2. Select the **Debug | x64** configuration.
3. Build and run (F5).

### Ubuntu 24.04 (CMake)

```bash
mkdir build && cd build
cmake ..
make -j$(nproc)
./LinkEngine
```

For a Release build:

```bash
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
```

## Project Structure

```
GE/
  main.cpp                  Entry point
  engine/
    app/                    Application, Editor, Project
    ecs/                    Entity-Component-System, Scenes, Serialization
    platform/               Window, Input, Audio (SDL2 boundary)
    reflection/             Runtime reflection
    rendering/              Renderer
    shared/                 Math, Time, PropertyDescriptor
  third_party/
    imgui/                  Dear ImGui (source)
    nlohmann/               nlohmann/json (header-only)
    SDL2-2.30.11/           SDL2 (Windows binaries)
    SDL2_ttf-2.22.0/        SDL2_ttf (Windows binaries)
    SDL2_mixer-2.8.0/       SDL2_mixer (Windows binaries)
    tinyfiledialogs/        tinyfiledialogs (source)
  assets/                   Game assets
```

## License

Proprietary. All rights reserved.
