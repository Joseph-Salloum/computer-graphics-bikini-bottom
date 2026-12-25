
#include "../../include/utils/Texture.h"

#include <GL/gl.h>
#include <GL/glu.h>

#define STB_IMAGE_IMPLEMENTATION
#include "../../include/utils/StbImage.h"

#include <iostream>

unsigned int LoadTexture(const std::string& filename)
{
    int width, height, channels;

    // Load image pixels
    unsigned char* data = stbi_load(
        filename.c_str(),
        &width,
        &height,
        &channels,
        4
    );

    if (!data)
    {
        std::cerr << "Failed to load texture: "
                  << filename << std::endl;

        return 0;
    }

    // Generate a real OpenGL texture ID
    GLuint textureID;
    glGenTextures(1, &textureID);

    // Make this texture active
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Texture wrapping
    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_S,
        GL_REPEAT
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_WRAP_T,
        GL_REPEAT
    );

    // Texture filtering
    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR_MIPMAP_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    // Send pixels to OpenGL
    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGBA,
        width,
        height,
        0,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        data
    );

    // Generate smaller versions of the texture
    gluBuild2DMipmaps(
        GL_TEXTURE_2D,
        GL_RGBA,
        width,
        height,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        data
    );

    // Release image memory
    stbi_image_free(data);

    std::cout << "Texture loaded: "
              << filename
              << " | ID: " << textureID
              << std::endl;

    return textureID;
}
