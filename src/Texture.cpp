#include "Texture.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

Texture LoadTexture(const char* path)
{
    stbi_set_flip_vertically_on_load(1);
    int image_width, image_height, image_channels;
    stbi_uc* image_memory = stbi_load(path, &image_width, &image_height, &image_channels, 4);

    Texture texture{};
    glGenTextures(1, &texture.id);
    glBindTexture(GL_TEXTURE_2D, texture.id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, image_width, image_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image_memory);
    glBindTexture(GL_TEXTURE_2D, GL_NONE);

    stbi_image_free(image_memory);
	return texture;
}

void UnloadTexture(Texture* texture)
{
    glDeleteTextures(1, &texture->id);
    texture->id = GL_NONE;
}

void BindTexture(Texture texture, int unit)
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, texture.id);
}

void UnbindTexture(Texture texture, int unit)
{
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, GL_NONE);
}
