# raytracer-cpp
**Language:** English | [Bahasa Indonesia](README-IND.md)

**raytracer-cpp** is a CPU-based 3D path tracer that turns scene descriptions written in C++ into realistic `.png` images. It works on the same core principles used behind 3D animated films: tracing how light bounces off surfaces, bends through glass, and casts soft shadows.

Everything runs on the CPU using **standard C++20** and multithreading, without requiring a GPU, Blender, or any game engine. The project also stays lightweight by relying on a single external header file, [`stb_image_write.h`](https://github.com/nothings/stb), to encode raw pixel data into PNG images.

![Demo Render Result](docs/render.png)

*Sample 1280x720 render at 150 samples per pixel using 16 threads, completed in 23.19 seconds on a MacBook Pro 2019.*

---

## What Can You Build With It?

You can arrange 3D scenes directly inside `src/main.cpp` and render them at any resolution you like. The features currently built into the engine include:

* **Core 3D shapes (`Sphere` and `Triangle`):** Spheres handle smooth curved objects, while triangles serve as the building blocks for flat surfaces and future complex 3D meshes. Ray-triangle intersection uses the **Möller-Trumbore** algorithm to keep calculations compact and accurate.
* **Four physically based materials:**
  * **Matte surfaces (`Lambertian`):** Behaves like stone, unfinished wood, or painted walls. Incoming rays scatter in random directions, giving objects a soft appearance without mirror-like reflections.
  * **Metal (`Metal`):** Reflects the surrounding scene like a mirror or polished steel. A `fuzz` parameter controls how smooth or slightly rough the finish looks.
  * **Glass and water (`Dielectric`):** Lets light pass through and bend according to **Snell's law**, flipping objects seen through a glass sphere just like a real lens. It also models the **Fresnel effect** using **Schlick's approximation**, so glass reflects more strongly when viewed at shallow angles.
  * **Light sources (`Emissive`):** Turns any object into a glowing lamp that lights nearby surfaces.
* **Physical camera (`Camera`):** Lets you set the camera position (`lookfrom`), target point (`lookat`), and vertical field of view (`vfov`). It also simulates lens aperture (`aperture` and `focus_dist`) for natural *depth of field*, softly blurring objects that sit too close to or too far from the focus plane instead of applying a post-processing filter.
* **Spatial acceleration (`BVH` and `AABB`):** Checking every ray against hundreds of objects one by one would slow rendering down considerably. The engine wraps objects in *Axis-Aligned Bounding Boxes* (AABB) and organizes them into a tree called a *Bounding Volume Hierarchy* (BVH). If a ray misses a parent box, it skips every object inside that box right away.
* **Parallel rendering (`ThreadPool`):** The image canvas is split into `32x32` pixel tiles and handed out to multiple CPU threads so different regions of the image render simultaneously.

---

## How It Works

In the real world, light leaves the sun or a lamp, bounces around a room, and only a tiny fraction reaches your eyes. Simulating light forward from the source would waste most of the computer's work on rays that never hit the camera.

Path tracing flips the process around by shooting rays backward from the camera through each pixel. When you run a render, here is what happens step by step:

1. **Read command-line options.**
   The program parses any arguments you pass in the terminal (resolution, sample count, bounce limit, thread count, and output path). Any flag you leave out falls back to its default value.
2. **Build the scene and BVH tree.**
   All spheres, triangles, materials, lights, and camera settings are placed in memory, then indexed inside a BVH tree for fast intersection queries.
3. **Split the image across worker threads.**
   The canvas is divided into `32x32` pixel tiles (for example, a `1280x720` image splits into `920` tiles). Each tile goes into the `ThreadPool` queue to be processed in parallel across your CPU cores.
4. **Trace rays and follow their bounces.**
   Rather than firing a single ray per pixel, the renderer fires dozens or hundreds of slightly offset rays (controlled by `--samples`). At `1280x720` and `150` samples, that comes out to about 138.2 million primary rays.
   * If a ray misses every object, it picks up the sky gradient color (`background_color`).
   * If it hits an object, the surface material decides whether the ray reflects, refracts, emits light, or gets absorbed, repeating recursively up to the `--depth` limit.
   * To prevent threads from waiting on each other when generating random bounce directions, every thread keeps its own local random number generator (`thread_local std::mt19937_64`).
5. **Smooth the colors and save the PNG.**
   The collected light samples for each pixel are averaged to reduce grainy noise and smooth out edges. Before writing the file, the colors go through **gamma correction** (gamma 2.0 via `std::sqrt`) so brightness looks natural on standard displays. Finally, `stb_image_write.h` encodes the pixel buffer as a `.png` file.

---

## Project Structure

To keep the codebase clean and easy to grow, declarations in header files (`.hpp`) are separated from their implementations (`.cpp`):

```text
raytracer-cpp/
├── .vscode/                  # VS Code settings (CMake Tools, build task, LLDB debugger)
├── include/rt/               # Header files (.hpp): class and function declarations
│   ├── core/                 # Core math and camera types (vec3, ray, camera, scene)
│   ├── geometry/             # 3D shapes and acceleration (hittable, aabb, bvh, sphere, triangle)
│   ├── materials/            # Surface scattering models (material, lambertian, metal, dielectric, emissive)
│   ├── render/               # Rendering loop and thread pool (renderer, thread_pool)
│   └── utils/                # Helpers (cli, image_writer, random, timer)
├── src/                      # Source files (.cpp): actual logic and implementations
│   └── main.cpp              # Program entry point and demo scene setup
├── third_party/
│   └── stb_image_write.h     # Single-header PNG writer library
├── output/                   # Default directory where rendered PNGs are saved
├── docs/                     # Optional: copy of the preview image used by this README
├── .gitignore                # Keeps build artifacts and temporary files out of Git
├── CMakeLists.txt            # Build configuration for cross-platform compilation
└── README.md                 # Project documentation (this file)
```

*(If you push this repository to GitHub, leave `build/` and macOS `.DS_Store` files ignored via `.gitignore`, as anyone can regenerate the build directory locally with CMake.)*

---

## Prerequisites

Before building the project on your machine, make sure you have:

* A C++ compiler with **C++20** support (Apple Clang, GCC, Clang, or MSVC).
* **CMake** version `3.20` or newer to read `CMakeLists.txt` and configure the build.
* An existing `output/` folder inside the project directory, because `stb_image_write` writes only into folders that already exist and will not create missing ones for you.

---

## Building and Running on Different Operating Systems

### macOS

If you have never compiled C++ on your Mac before, install Apple's Command Line Tools (a lightweight developer package containing `clang`, rather than the full Xcode app) along with CMake via Homebrew. You can skip the first command if `c++ --version` already prints a compiler version.

```bash
xcode-select --install
brew install cmake
```

From the project root, create the `output/` folder, configure a **Release** build (enabling `-O3 -march=native` optimizations), compile, and run:

```bash
mkdir -p output
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/raytracer --width 1280 --height 720 --samples 150 --output output/render.png
```

The `-j` flag compiles source files in parallel across multiple CPU cores so the build finishes quickly.

### Linux

Install a C++ compiler and CMake using your distribution's package manager:

* **Ubuntu / Debian:**
  ```bash
  sudo apt update && sudo apt install -y build-essential cmake
  ```
* **Fedora / RHEL (DNF):**
  ```bash
  sudo dnf install -y gcc-c++ cmake
  ```

Then configure, build, and run with the same commands as on macOS:

```bash
mkdir -p output
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
./build/raytracer --width 1280 --height 720 --samples 150 --output output/render.png
```

### Windows

#### Option 1: MSYS2 / MinGW-w64 (Recommended)

Using GCC inside MSYS2 lets you build without modifying `CMakeLists.txt`. Open the MSYS2 UCRT64 shell and run:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-ninja
mkdir -p output
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/raytracer.exe --width 1280 --height 720 --samples 150 --output output/render.png
```

#### Option 2: Visual Studio (MSVC)

`CMakeLists.txt` currently uses GCC/Clang flags (`-Wall -Wextra -Wpedantic` and `-O3 -march=native`). To compile with MSVC, replace the `target_compile_options` block in `CMakeLists.txt` with:

```cmake
target_compile_options(raytracer PRIVATE
  $<$<CXX_COMPILER_ID:MSVC>:/W4 $<$<CONFIG:Release>:/O2>>
  $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic $<$<CONFIG:Release>:-O3 -march=native>>
)
```

Then build and run from *Developer PowerShell for VS*:

```powershell
New-Item -ItemType Directory -Force output
cmake -S . -B build
cmake --build build --config Release
.\build\Release\raytracer.exe --width 1280 --height 720 --samples 150 --output output/render.png
```

### Everyday Use in VS Code

Avoid clicking the **Run (Play) icon** in the top-right corner of VS Code. That button typically compiles only the single file currently open (such as `main.cpp`) and skips the rest of the `.cpp` files under `src/`, which causes build errors.

Instead, use the integrated terminal or press `Cmd + Shift + B` (macOS) / `Ctrl + Shift + B` (Linux/Windows) to build. You generally only need to run the `cmake -S . -B build ...` step **once** at the beginning (unless you delete the `build/` folder).

* To re-render without changing code, simply run `./build/raytracer`.
* After editing code, rebuild and run in one line with `cmake --build build -j && ./build/raytracer`.

---

## Command-Line Options

You do not need to edit or recompile the code just to adjust image dimensions or render quality. Pass any of these flags when running `./build/raytracer`:

| Flag | Description | Default |
| :--- | :--- | :--- |
| `--width <px>` | Output image width in pixels. | `960` |
| `--height <px>` | Output image height in pixels. | `540` |
| `--samples <n>` | Rays fired per pixel. Higher values produce cleaner, less noisy images but take longer to render. | `100` |
| `--depth <n>` | Maximum number of ray bounces, preventing endless loops between mirrors or inside glass. | `30` |
| `--threads <n>` | Number of CPU worker threads. `0` auto-detects available hardware threads (falling back to `4` if detection fails). | `0` |
| `--output <path>` | Destination file path for the generated `.png` image. | `output/render.png` |
| `--help`, `-h` | Prints the list of CLI options in the terminal. | - |

### Comparing Single-Thread vs. Multi-Thread Performance

To see how much faster multithreading runs on your CPU, try rendering the same scene with one thread and then with all available threads:

```bash
./build/raytracer --width 800 --height 450 --samples 50 --threads 1 --output output/single.png
./build/raytracer --width 800 --height 450 --samples 50 --output output/multi.png
```

---

## Sample Benchmark

Here is a reference timing measured directly on the development machine:

| Machine & Compiler | Resolution | Samples | Threads | Render Time |
| :--- | :---: | :---: | :---: | :---: |
| MacBook Pro 2019 (Intel x86_64), Apple Clang 21.0.0 (`-O3 -march=native`) | `1280x720` | `150` | `16` | `23.19 seconds` |

*Actual render times vary depending on CPU architecture, thermal throttling, scene complexity, and `--depth`.*

---

## Customizing the 3D Scene

All objects shown in the rendered image are defined inside `build_demo_scene()` in `src/main.cpp`. You can add new spheres or triangles, swap materials and colors, or reposition the `rt::Camera`.

For example, here is how to add a gold metallic sphere:

```cpp
auto gold = std::make_shared<rt::Metal>(rt::Color(0.95, 0.76, 0.38), 0.1);
scene.add(std::make_shared<rt::Sphere>(rt::Point3(0.0, 1.0, 0.0), 1.0, gold));
```

To change the sky gradient, call `scene.set_background(top_color, bottom_color)` before rendering. Once you save your changes, run `cmake --build build -j && ./build/raytracer` to see the updated render.

---

## Troubleshooting

* **File save failure (`Gagal menyimpan file ke ...` in the current console output):** Double-check that the destination folder (such as `output/`) already exists before running the renderer, since the program does not create missing directories automatically.
* **Empty or missing `third_party/stb_image_write.h`:** If the compiler complains about missing `stb_image_write` definitions, re-download the header from inside the project root:
  ```bash
  curl -sL [https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h](https://raw.githubusercontent.com/nothings/stb/master/stb_image_write.h) -o third_party/stb_image_write.h
  ```
* **Warm laptop and loud fans while rendering:** That behavior is normal because path tracing pushes every active CPU thread to calculate millions of ray intersections. Make sure your laptop's vents are unobstructed while rendering; modern CPUs handle thermal limits automatically.

---

## Roadmap

The core engine is structured to make future additions straightforward. Planned upgrades include:

* An `.obj` 3D model loader so scenes are not limited to spheres and hand-coded triangles.
* A dark studio (*Cornell Box*) preset with dramatic area lighting.
* Procedural textures such as 3D checkerboard flooring.
* An optional SDL2 live preview window to watch tiles fill in while a render is in progress.

---

## Credits

* [`stb_image_write.h`](https://github.com/nothings/stb) by Sean Barrett, used for writing RGB pixel buffers to PNG format.