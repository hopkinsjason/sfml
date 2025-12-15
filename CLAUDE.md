# CLAUDE.md

This file provides guidance for Claude Code when working with this project.

## Project Overview

This is a **C++ SFML project template** for building graphics applications using SFML 3.0.2 (Simple and Fast Multimedia Library). It's designed as a minimal, cross-platform starting point for game development or graphics programming.

## Build System

**CMake 3.28+** with FetchContent for automatic dependency management.

### Build Commands

```bash
# Configure (from project root)
cmake -B build

# Build
cmake --build build

# Run the executable
./build/bin/main
```

### Build Configuration

- C++ Standard: **C++17**
- SFML Version: **3.0.2** (fetched automatically from GitHub)
- Output Directory: `build/bin/`

## Project Structure

```
├── CMakeLists.txt    # Build configuration with SFML dependency
├── src/
│   └── main.cpp      # Application entry point
├── build/            # Build artifacts (generated)
└── _deps/            # SFML source (auto-fetched)
```

## Key Files

- [CMakeLists.txt](CMakeLists.txt) - CMake build configuration, SFML dependency setup
- [src/main.cpp](src/main.cpp) - Main application with SFML window and render loop

## SFML Modules Available

The project links against `SFML::Graphics`, which includes:
- **Graphics** - Sprites, textures, shapes, text rendering
- **Window** - Window creation, input handling, OpenGL context
- **System** - Vectors, time, threads, streams

Additional modules can be linked by adding to `target_link_libraries`:
- `SFML::Audio` - Sound and music playback
- `SFML::Network` - TCP/UDP sockets, HTTP, FTP

## Code Patterns

### Event Handling (C++17 style)
```cpp
while (const std::optional event = window.pollEvent())
{
    if (event->is<sf::Event::Closed>())
        window.close();
}
```

### Render Loop Structure
```cpp
while (window.isOpen())
{
    // 1. Handle events
    // 2. Update game state
    // 3. Clear, draw, display
    window.clear();
    window.draw(drawable);
    window.display();
}
```

## Platform Notes

- **macOS**: Uses system clang, builds out of the box
- **Linux**: Requires graphics/audio dev packages (see README.md)
- **Windows**: Use Visual Studio 2022 or CMake with MSVC

## Adding New Source Files

1. Create file in `src/` directory
2. Add to `add_executable()` in CMakeLists.txt:
   ```cmake
   add_executable(main src/main.cpp src/newfile.cpp)
   ```
