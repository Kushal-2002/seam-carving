# Question 1: Seam Carving

## Overview
This project implements *seam carving*, an advanced image resizing algorithm for content-aware scaling using **OpenCV** in C++. The code removes vertical and horizontal seams of minimum energy to shrink images while preserving visual content.

---

## Features
- Seam carving (vertical & horizontal) for intelligent resizing
- Energy map calculation based on color gradients
- Drawing seams for visualization
- Safe resizing to target width and height
- Works with color images (CV_8UC3)

---

## Dependencies
- **OpenCV** (tested with OpenCV 3.x/4.x)
- C++11 or newer compiler

---

## Usage

**Compile:**

g++ 2025201072_A1_Q1.cpp -o q1 `pkg-config --cflags --libs opencv4`


**Run:**
./q1 input_image.jpg final_width final_height

- `input_image.jpg` — path to the source image
- `final_width` — target width (pixels, must be less than original width)
- `final_height` — target height (pixels, must be less than original height)

---

## How It Works
1. **Energy Calculation:** Each pixel's energy is computed using the sum of squared color gradients from neighbors.
2. **Dynamic Programming Matrix:** Cumulative minimum energy for vertical/horizontal seams is computed.
3. **Seam Detection:** The lowest-energy seam path through the matrix is traced.
4. **Seam Removal:** The seam is removed to shrink the image by one pixel per iteration.
5. **Visualization:** Detected seam is drawn in red before removal.
6. **Iteration:** Steps repeat until target size is reached.
7. **Output:** Resized image is saved as `final_resized.jpg`.

---

## Files
- `seam_carve.cpp` — main code
- `final_resized.jpg` — output image (overwritten after each seam)

---

## Notes
- No STL containers or advanced C++ features are used; only pointer-based arrays.
- Visualization windows appear during execution; close them to proceed.
- Designed for educational/demo purposes.
- Does not handle increasing image size.
- Memory is cleaned up before exit.

---
