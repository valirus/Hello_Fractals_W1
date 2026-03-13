#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <vector>
#include <iostream>
#include <cmath>

/*
    Importing the necessary libraries for mathematical operations, 
    dynamic arrays (vectors), and image generation
*/

// Using standard namespace to avoid typing "std::" repeatedly
using namespace std;

int main() {
    /*
        Setting up the "photo" canvas: 800x800 pixels with RGB colors 
        (3 color channels for depth)
    */
    const int width = 800;
    const int height = 800;
    const int channels = 3;

    // This is our large 1D array of pixels. We map each 2D coordinate to 3 consecutive values (RGB) in this long linear "rope"
    vector<unsigned char> pixels(width * height * channels); 

    // The mathematical coordinates for our camera (Zooming out to see the full Julia Set!)
    const double min_x = -1.5, max_x = 1.5;
    const double min_y = -1.5, max_y = 1.5;
    
    // This is our "patience" limit for chaotic numbers.
    const int max_iter = 10000;
    
    /*
        Scanning the screen: panning from left to right (x) and top to bottom (y).
        We will correct the "ci" (imaginary part) mapping to prevent the fractal from flipping upside down.
    */
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            
            // Modification to the Mandelbrot logic:
            // NOW THE PIXEL IS Z (The Traveler)
            // Instead of starting at 0, the traveler starts exactly at the screen's mathematical coordinate
            double zr = min_x + (max_x - min_x) * x / width;
            double zi = max_y - (max_y - min_y) * y / height;
            
            // NOW C IS A CONSTANT (The Seed of the Julia Set)
            // You can change these two numbers to get infinitely different mystical shapes!
            double cr = -0.8;
            double ci = 0.156;
            
            // Counter for the number of bounces (iterations)
            int iter = 0;

            /* Mathematical escape radius is usually 4 (distance > 2 for complex numbers using Pythagoras), 
                but here we use 256.0. We need the point to fly away further to average these distances 
                later for our Continuous Potential anti-aliasing filter
            */

            // Keep bouncing as long as we haven't escaped (dist < 256) and we still have patience (iter < max_iter)
            while (zr * zr + zi * zi < 256.0 && iter < max_iter) {
                // Temporal variable to hold the new real part of Z before updating
                double temp = zr * zr - zi * zi + cr;
                // Updating Z = Z^2 + C (handling the real and imaginary parts separately)
                zi = 2.0 * zr * zi + ci;
                zr = temp;
                iter++;
            }

            /*
                Finding the exact memory index for the current pixel in our 1D array. 
                We skip full rows (y * width), add the current column (x), and finally 
                multiply by 3 since each pixel takes up 3 slots (R, G, B channels)
            */

            int index = (y * width + x) * channels;
            
            // The Julia rule: if the number never escaped our patience limit, it belongs to the set. We paint it black.
            if (iter == max_iter) {
                pixels[index + 0] = 0;
                pixels[index + 1] = 0;
                pixels[index + 2] = 0;

            } else {
                /*
                    The Continuous Potential Filter: 
                    Since the growth is doubly exponential (Z^2), we use base-2 logarithms to smooth out the jaggies.
                    First, we use log properties (dividing by 2) to get the log of the distance without needing a slow sqrt().
                    Then, a double log extracts the exact fractional overflow ('nu').
                    Finally, we subtract 'nu' from the iteration count to create a continuous, smooth slope instead of harsh steps
                */

                double log_zn = log(zr * zr + zi * zi) / 2.0;
                double nu = log(log_zn / log(2.0)) / log(2.0);
                double iter_smooth = iter + 1.0 - nu;
                
                // Normalizing the smooth iteration into a percentage (0.0 to 1.0) for coloring
                double t = iter_smooth / 369.0; // We divide by 369 to stretch our color palette across the new iteration limit
                
                // Clamping: prevent overflow to ensure our brightest points don't reset to black
                if (t > 1.0) t = 1.0; 

                // Thermal Palette mapping using non-linear curves
                unsigned char red   = (unsigned char)(255.0 * sqrt(t));     // Red spikes aggressively to build a deep fiery base
                unsigned char green = (unsigned char)(255.0 * pow(t, 2.5)); // Green rises slower to create oranges and yellows later
                unsigned char blue  = (unsigned char)(255.0 * pow(t, 5.0)); // Blue wakes up very late to provide the white incandescence at the edge

                pixels[index] = red;
                pixels[index + 1] = green;
                pixels[index + 2] = blue;
            }
        }
    }
    
    // Exporting the mathematical calculation into a real PNG image
    int result = stbi_write_png("julia_fractal.png", width, height, channels, pixels.data(), width * channels);
    
    // stbi_write_png returns a non-zero value if the compilation and writing was successful
    if (result != 0) {
        cout << "Imagen generada con éxito." << endl;
    }

    return 0;
}