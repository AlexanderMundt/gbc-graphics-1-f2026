#pragma once
#include <glad/glad.h>
#include <vector>

struct Texture
{
	GLuint id;
};

Texture LoadTexture(const char* path);
void UnloadTexture(Texture* texture);

void BindTexture(Texture texture, int unit);
void UnbindTexture(Texture texture, int unit);

// Uncomment to build your own images on the CPU:
//struct Color
//{
//    unsigned char r;
//    unsigned char g;
//    unsigned char b;
//    unsigned char a;
//};
//
//struct Image
//{
//    std::vector<Color> pixels;
//    int width;
//    int height;
//};

// Bonus TODO -- Add gradient generation capabilities
//inline Image GenImageTest()
//{
//    Image img{};
//    img.width = 512;
//    img.height = 512;
//
//    img.pixels.resize(img.width * img.height);
//    for (int x = 0; x < img.width; x++)
//    {
//        for (int y = 0; y < img.height; y++)
//        {
//            Color red = { 255, 0, 0, 255 };
//            Color blue = { 0, 0, 255, 255 };
//            Color color = y >= img.height / 2 ? red : blue;
//            img.pixels[y * img.width + x] = color;
//        }
//    }
//
//    return img;
//}

//Image test_image = GenImageTest();
//stbi_write_png("./assets/textures/test.png", test_image.width, test_image.height, 4, test_image.pixels.data(), 0);
//stbi__vertical_flip(test_image.pixels.data(), test_image.width, test_image.height, sizeof(Color));
// ^ hack to flip our generated image ([0, 0] in image memory is top-left, but [0, 0] in OpenGL texture-space is bottom-left)
