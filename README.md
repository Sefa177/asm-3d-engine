# 🧊 ASM-3D-Engine (x86-64 Assembly + Pure C11 Software 3D Rasterizer)

A zero-GPU, zero-OpenGL, zero-SDL **3D Software Graphics Engine** powered by a custom **x86-64 NASM Assembly** framebuffer blitter/rasterizer and a **Pure C11** 3D perspective projection pipeline.

## ✨ Architecture & Highlights
- **x86-64 Assembly Pixel & Buffer Core (`asm/raster.asm`):**
  - `asm_clear_buffer`: High-speed 64-bit `rep stosq` framebuffer clearing (writes 2 pixels per CPU cycle).
  - `asm_put_pixel`: Bounds-checked direct ARGB32 memory write routine in System V AMD64 ABI.
  - `asm_draw_line`: Integer-only Bresenham line rasterizer written purely in x86-64 assembly registers.
- **3D Projection & Mesh Pipeline (`src/math3d.c`, `src/main.c`):**
  - 3-axis Euler rotation matrices ($R_x, R_y, R_z$), perspective divide, and real-time 60+ FPS wireframe/vertex rendering directly onto an X11 `XImage` buffer.
- **Interactive Camera & Mesh Switching:**
  - Switch live between a **3D Hyper-Cube (Tesseract)**, **Octahedron**, and **3D Torus Knot** with real-time rotation speed control.

## 📂 Project Structure
```text
asm-3d-engine/
├── Makefile
├── README.md
├── asm/
│   └── raster.asm      # x86-64 NASM framebuffer clear, put_pixel & Bresenham line
├── include/
│   ├── raster.h        # C-to-Assembly ABI function prototypes
│   └── math3d.h        # 3D vector, rotation & perspective projection structs
└── src/
    ├── math3d.c        # 3D transformation & mesh generators
    └── main.c          # X11 native window loop, FPS counter & keyboard controls
```

## 🛠️ Build & Run

### Dependencies (Ubuntu / Debian / Linux Mint)
```bash
sudo apt update && sudo apt install -y nasm gcc make libx11-dev
```

### Compile and Launch
```bash
make run
```

## 🎮 Controls

| Key | Action |
| :--- | :--- |
| **1 / 2 / 3** | Switch 3D Mesh (Cube / Octahedron / 3D Torus) |
| **W / S** | Increase / Decrease Rotation Speed |
| **Space** | Pause / Resume Rotation |
| **ESC / Q** | Quit Engine |

## 📄 License
MIT License
