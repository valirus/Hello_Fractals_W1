# Fractal Implementation - Week 2 Assignment

This repository contains the implementation of three classical fractals using **C++**. The goal of this project is to explore complex number dynamics and iterative mathematical systems through scientific programming.

## Implemented Fractals

- **Mandelbrot Set**: Visualized using a Continuous Potential Filter to achieve smooth color gradients.
- **Julia Set**: Computed using a fixed constant $c = -0.8 + 0.156i$.
- **Burning Ship Fractal**: My choice for the third fractal, focusing on non-analytic iterative rules.

## The Burning Ship: Choice and Context

For my third fractal, I implemented the Burning Ship because of its aggressive, sharp geometry. By applying the absolute value of the real and imaginary parts before each squaring step, the standard symmetry of the complex plane is broken. This creates structures that look like masts and sails, which I found particularly interesting as they mirror my profile picture—an oil painting of a ship in a golden, stormy sea. The "ship" formed by the mathematical rule perfectly captures the silhouette of the vessel in that painting.

Using the thermal palette I developed, the resulting image simulates a scene of ships catching fire on a chaotic ocean. It serves as a great example of how a small change in an iterative rule can generate a highly evocative visual narrative.

## Project Structure

- `mandelbrot.cpp` / `mandelbrot_fractal.png`: Source code and rendered output for the Mandelbrot set.
- `julia.cpp` / `julia_fractal.png`: Source code and rendered output for the Julia set.
- `burningship.cpp` / `burningship_fractal.png`: Source code and rendered output for the Burning Ship fractal.
- `stb_image_write.h`: Header library used for PNG generation.
- `README.md`: Project documentation and instructions.

## How to Run

Ensure you have a **g++** compiler installed and the `stb_image_write.h` file in the same directory as the source code.

### Compilation

```
g++ mandelbrot.cpp -o mandelbrot
g++ julia.cpp -o julia
g++ burningship.cpp -o burningship

```

### Execution

```
./mandelbrot
./julia
./burningship
```

