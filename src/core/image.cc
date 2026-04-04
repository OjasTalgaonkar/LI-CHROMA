#include <vector>
#include <string>
#include <cstdint>


#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "..\..\include\core\stb_image_write.h"

class Image{
    private:
        int height , width;
        std::vector<uint8_t> pixels;

    public:
        Image(int w, int h) : width(w), height(h) {
            pixels.resize(width * height * 4);
            Clear(0, 0, 0, 255); // Start with a black image
        }

        void Clear(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
            for (int i = 0; i < width * height; ++i) {
                SetPixel(i % width, i / width, r, g, b, a);
            }
        }

        void SetPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
            if (x < 0 || x >= width || y < 0 || y >= height) return;

            
            int index = (y * width + x) * 4;
            
            pixels[index]     = r;
            pixels[index + 1] = g;
            pixels[index + 2] = b;
            pixels[index + 3] = a;
        }

        void SavePNG(const std::string& filename) {
            stbi_write_png(filename.c_str(), width, height, 4, pixels.data(), width * 4);
        }


        //incase I need sdl later
        int GetWidth() const { return width; }
        int GetHeight() const { return height; }
        const uint8_t* GetData() const { return pixels.data(); }
};


int main() {
    Image myImage(800, 600);

    // Draw a simple red gradient
    for(int y = 0; y < 600; y++) {
        for(int x = 0; x < 800; x++) {
            myImage.SetPixel(x, y, (x % 255), 100, 150);
        }
    }

    myImage.SavePNG("output.png");
    // Preview(myImage); // Uncomment if you have SDL2 set up
    
    return 0;
}
    
    
