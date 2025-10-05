# 🚀 CUDA Projects & Benchmarks

This repository is a personal collection of experiments, benchmarks, and learning exercises using **NVIDIA CUDA**.  
It focuses on understanding GPU parallelism, optimizing performance, and comparing **CPU vs GPU** implementations for various algorithms.

The goal is to build a solid intuition for:
- GPU architecture and execution model (threads, blocks, grids)
- Memory hierarchy and performance tuning
- Parallel patterns such as reductions, scans, and tiling
- Profiling and benchmarking techniques

---

## 🧩 Repository Overview

Each project in this repository is **self-contained**, including:
- A **CPU implementation** (for reference and benchmarking)
- A **CUDA GPU implementation**
- A small **benchmark harness** that compares runtime and performance
- Optional notes, results, and lessons learned

Common utilities (e.g., timing, data initialization) are located under the [`Common/`](./common/) directory.

---

## ⚙️ Build Instructions

You’ll need:
- **NVIDIA CUDA Toolkit** (v12+ recommended)
- **CMake**
- A C++17-compatible compiler

### Build using CMake
```bash
mkdir build && cd build
cmake ..
make -j
```


---

## 🧠 Learning Focus

This repository is about *understanding* performance, not just achieving it.  
Each project aims to highlight specific aspects of GPU programming such as:
- Shared memory usage  
- Warp divergence  
- Memory coalescing  
- Kernel launch configuration  
- Data transfer costs between host and device

---

## 📈 Benchmarking Approach

For every algorithm, both CPU and GPU versions are tested using the same data.  
Timing is measured with high-resolution clocks on the host, and occasionally with CUDA events for device-only timing.

Example metrics tracked:
- Total runtime (including transfers)
- Device compute time
- Speedup vs CPU

---

## 🔬 Notes

This repository is intended as an educational and experimental space rather than a production library.  
It evolves as new techniques or CUDA concepts are explored.  
Each project will include its own documentation and performance notes as they are added.

---

## 📜 License

This repository is released under the MIT License — see [LICENSE](./LICENSE) for details.

---

> 🧠 *“The best way to understand parallelism is to measure it.”*
