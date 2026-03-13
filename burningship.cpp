#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <vector>
#include <iostream>
#include <cmath>

/*
    Importing the necessary libraries for math operations, 
    handling dynamic arrays, and writing the final PNG image
*/

// Just to keep the code clean and avoid typing "std::" everywhere
using namespace std;

int main() {
    /*
        Setting up the image resolution. I chose 800x800 pixels 
        with 3 channels for standard RGB color depth
    */

    const int width = 800;
    const int height = 800;
    const int channels = 3;

    // A 1D vector to hold all pixel data. Since it's RGB, every 3 consecutive elements represent one pixel
    vector<unsigned char> pixels(width * height * channels); 

    // Defining the complex plane boundaries to frame the main "Burning Ship" structure perfectly
    const double min_x = -1.80, max_x = -1.70;
    const double min_y = -0.02, max_y = 0.08;
    
    // Using 10k iterations to capture sharp details and prevent premature escape
    const int max_iter = 10000;
    
    /*
        Looping through every pixel on the screen. 
        I invert the Y-axis mapping to align the screen's layout with the standard Cartesian plane
    */
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            
            // Unlike the Julia set, here the pixel coordinates represent the constant 'c'
            double cr = min_x + (max_x - min_x) * x / width;
            double ci = max_y - (max_y - min_y) * y / height;
            
            // Initializing the starting point of our sequence (Z_0 = 0)
            double zr = 0.0, zi = 0.0;
            
            // Iteration counter to track escape time
            int iter = 0;

            /* The escape condition. I'm using 256.0 instead of 4.0 to let the point travel 
                further away before breaking the loop. This extra distance is necessary for 
                the Continuous Potential smoothing formula to work properly later
            */

            while (zr * zr + zi * zi < 256.0 && iter < max_iter) {
                
                // --- THE BURNING SHIP TWIST ---
                // Here is the key difference: taking the absolute value of the components before squaring.
                // This non-analytic modification breaks the symmetry of the Mandelbrot set.
            
                double abs_zr = fabs(zr);
                double abs_zi = fabs(zi);

                // Storing the real part temporarily before updating Z
                double temp = abs_zr * abs_zr - abs_zi * abs_zi + cr;
                
                // Inverting the imaginary part to flip the ship upright (otherwise it renders upside down)
                zi = -2.0 * abs_zr * abs_zi + ci;
                zr = temp;
                
                iter++;
            }

            /*
                Calculating the exact index in our 1D pixel array for the current (x, y) coordinate
            */

            int index = (y * width + x) * channels;
            
            // If the point reached the max iterations, it belongs to the hull of the ship. Painting it black
            if (iter == max_iter) {
                pixels[index + 0] = 0;
                pixels[index + 1] = 0;
                pixels[index + 2] = 0;

            } else {
                /*
                    Applying the Continuous Potential Filter to avoid color banding.
                    I use double logarithms to find the exact fractional iteration where the point escaped
                */
                double log_zn = log(zr * zr + zi * zi) / 2.0;
                double nu = log(log_zn / log(2.0)) / log(2.0);
                double iter_smooth = iter + 1.0 - nu;
                
                // Normalizing the value to a 0.0 - 1.0 range. Dividing by 30.0 stretches the colors nicely for this zoom level
                double t = iter_smooth / 30.0; 
                
                // Clamping the value to 1.0 to avoid overflow and graphical glitches
                if (t > 1.0) t = 1.0; 

                // Applying a thermal color palette. Non-linear curves are used to simulate real fire lighting.
                unsigned char red   = (unsigned char)(255.0 * sqrt(t));     // Red rises quickly for the dark fiery base
                unsigned char green = (unsigned char)(255.0 * pow(t, 2.5)); // Green rises slower to create oranges and yellows
                unsigned char blue  = (unsigned char)(255.0 * pow(t, 5.0)); // Blue rises very late for the white-hot edges

                pixels[index] = red;
                pixels[index + 1] = green;
                pixels[index + 2] = blue;
            }
        }
    }
    
    // Finally, generating the actual PNG file using the stb_image library
    int result = stbi_write_png("burningship_fractal.png", width, height, channels, pixels.data(), width * channels);
    
    // Checking if the image was successfully saved
    if (result != 0) {
        cout << "Imagen del Burning Ship generada con éxito." << endl;
    }

    return 0;
}