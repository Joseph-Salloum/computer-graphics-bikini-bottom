
#include "utils/GLTexture.h"
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <vector>
#include <string>

// Helper: upload image pixels to OpenGL
static void CreateOpenGLTexture(
    GLuint textureID,
    int width,
    int height,
    GLenum format,
    const unsigned char* pixels
)
{
    glBindTexture(GL_TEXTURE_2D, textureID);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MIN_FILTER,
        GL_LINEAR_MIPMAP_NEAREST
    );

    glTexParameteri(
        GL_TEXTURE_2D,
        GL_TEXTURE_MAG_FILTER,
        GL_LINEAR
    );

    gluBuild2DMipmaps(
        GL_TEXTURE_2D,
        format,
        width,
        height,
        format,
        GL_UNSIGNED_BYTE,
        pixels
    );
}

// Constructor
GLTexture::GLTexture()
{
    texturename = nullptr;

    texture[0] = 0;

    width = 0;
    height = 0;
}

// Destructor
GLTexture::~GLTexture()
{
    if (texture[0] != 0)
    {
        glDeleteTextures(1, &texture[0]);
    }

    delete[] texturename;
}

// Load a BMP or TGA based on its extension
void GLTexture::Load(char* name)
{
    if (name == nullptr)
        return;

    delete[] texturename;

    texturename = new char[strlen(name) + 1];
    strcpy(texturename, name);

    std::string extension = name;

    size_t dot = extension.find_last_of('.');

    if (dot == std::string::npos)
        return;

    extension = extension.substr(dot);

    for (char& c : extension)
        c = static_cast<char>(
            std::tolower(static_cast<unsigned char>(c))
        );

    if (extension == ".bmp")
        LoadBMP(name);

    else if (extension == ".tga")
        LoadTGA(name);
}

// Load a texture from a file
void GLTexture::LoadBMP(char* name)
{
    FILE* file = fopen(name, "rb");

    if (!file)
    {
        printf("Could not open BMP: %s\n", name);
        return;
    }

    unsigned char fileHeader[14];
    unsigned char infoHeader[40];

    if (fread(fileHeader, 1, 14, file) != 14 ||
        fread(infoHeader, 1, 40, file) != 40)
    {
        printf("Invalid BMP header: %s\n", name);
        fclose(file);
        return;
    }

    // Check BMP signature: "BM"
    if (fileHeader[0] != 'B' || fileHeader[1] != 'M')
    {
        printf("Not a BMP file: %s\n", name);
        fclose(file);
        return;
    }

    // Read image information
    unsigned int pixelOffset =
        fileHeader[10] |
        (fileHeader[11] << 8) |
        (fileHeader[12] << 16) |
        (fileHeader[13] << 24);

    int imageWidth =
        infoHeader[4] |
        (infoHeader[5] << 8) |
        (infoHeader[6] << 16) |
        (infoHeader[7] << 24);

    int imageHeight =
        infoHeader[8] |
        (infoHeader[9] << 8) |
        (infoHeader[10] << 16) |
        (infoHeader[11] << 24);

    unsigned short bitsPerPixel =
        infoHeader[14] |
        (infoHeader[15] << 8);

    unsigned int compression =
        infoHeader[16] |
        (infoHeader[17] << 8) |
        (infoHeader[18] << 16) |
        (infoHeader[19] << 24);

    if (imageWidth <= 0 ||
        imageHeight == 0 ||
        bitsPerPixel != 24 && bitsPerPixel != 32 ||
        compression != 0)
    {
        printf("Unsupported BMP format: %s\n", name);
        fclose(file);
        return;
    }

    bool topDown = imageHeight < 0;

    imageHeight = abs(imageHeight);

    int bytesPerPixel = bitsPerPixel / 8;

    // BMP rows are padded to a multiple of 4 bytes
    int rowSize =
        ((imageWidth * bytesPerPixel + 3) / 4) * 4;

    std::vector<unsigned char> pixels(
        imageWidth * imageHeight * bytesPerPixel
    );

    std::vector<unsigned char> row(rowSize);

    fseek(file, pixelOffset, SEEK_SET);

    for (int y = 0; y < imageHeight; y++)
    {
        if (fread(row.data(), 1, rowSize, file) !=
            static_cast<size_t>(rowSize))
        {
            printf("Could not read BMP pixels: %s\n", name);
            fclose(file);
            return;
        }

        int destinationY =
            topDown ? imageHeight - 1 - y : y;

        for (int x = 0; x < imageWidth; x++)
        {
            int sourceIndex = x * bytesPerPixel;

            int destinationIndex =
                (destinationY * imageWidth + x) *
                bytesPerPixel;

            // BMP stores pixels as BGR or BGRA.
            // OpenGL expects RGB or RGBA.
            pixels[destinationIndex] =
                row[sourceIndex + 2];

            pixels[destinationIndex + 1] =
                row[sourceIndex + 1];

            pixels[destinationIndex + 2] =
                row[sourceIndex];

            if (bytesPerPixel == 4)
            {
                pixels[destinationIndex + 3] =
                    row[sourceIndex + 3];
            }
        }
    }

    fclose(file);

    width = imageWidth;
    height = imageHeight;

    GLenum format =
        bytesPerPixel == 4 ? GL_RGBA : GL_RGB;

    if (texture[0] != 0)
        glDeleteTextures(1, &texture[0]);

    glGenTextures(1, &texture[0]);

    CreateOpenGLTexture(
        texture[0],
        width,
        height,
        format,
        pixels.data()
    );

    printf("Loaded BMP: %s (%d x %d)\n",
           name, width, height);
}

// Load an uncompressed TGA file
void GLTexture::LoadTGA(char* name)
{
    FILE* file = fopen(name, "rb");

    if (!file)
    {
        printf("Could not open TGA: %s\n", name);
        return;
    }

    unsigned char header[18];

    if (fread(header, 1, 18, file) != 18)
    {
        printf("Invalid TGA header: %s\n", name);
        fclose(file);
        return;
    }

    int imageWidth =
        header[12] | (header[13] << 8);

    int imageHeight =
        header[14] | (header[15] << 8);

    int bitsPerPixel = header[16];

    // This loader supports uncompressed true-colour TGA only.
    if (header[1] != 0 ||
        header[2] != 2 ||
        imageWidth <= 0 ||
        imageHeight <= 0 ||
        (bitsPerPixel != 24 && bitsPerPixel != 32))
    {
        printf("Unsupported TGA format: %s\n", name);
        fclose(file);
        return;
    }

    int bytesPerPixel = bitsPerPixel / 8;

    int imageSize =
        imageWidth * imageHeight * bytesPerPixel;

    // Skip the optional image ID
    if (fseek(file, 18 + header[0], SEEK_SET) != 0)
    {
        fclose(file);
        return;
    }

    std::vector<unsigned char> pixels(imageSize);

    if (fread(pixels.data(), 1, imageSize, file) !=
        static_cast<size_t>(imageSize))
    {
        printf("Could not read TGA pixels: %s\n", name);
        fclose(file);
        return;
    }

    fclose(file);

    // TGA stores pixels as BGR or BGRA.
    for (int i = 0; i < imageSize; i += bytesPerPixel)
    {
        std::swap(pixels[i], pixels[i + 2]);
    }

    // TGA can store the image starting from the top.
    // Flip it so the pixel orientation is consistent.
    bool topOrigin = (header[17] & 0x20) != 0;

    if (topOrigin)
    {
        int rowSize = imageWidth * bytesPerPixel;

        for (int y = 0; y < imageHeight / 2; y++)
        {
            int oppositeY = imageHeight - 1 - y;

            for (int x = 0; x < rowSize; x++)
            {
                std::swap(
                    pixels[y * rowSize + x],
                    pixels[oppositeY * rowSize + x]
                );
            }
        }
    }

    width = imageWidth;
    height = imageHeight;

    GLenum format =
        bytesPerPixel == 4 ? GL_RGBA : GL_RGB;

    if (texture[0] != 0)
        glDeleteTextures(1, &texture[0]);

    glGenTextures(1, &texture[0]);

    CreateOpenGLTexture(
        texture[0],
        width,
        height,
        format,
        pixels.data()
    );

    printf("Loaded TGA: %s (%d x %d)\n",
           name, width, height);
}

// Activate the texture
void GLTexture::Use()
{
    glEnable(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, texture[0]);
}

// Create a solid-colour texture
void GLTexture::BuildColorTexture(
    unsigned char r,
    unsigned char g,
    unsigned char b
)
{
    unsigned char data[12];

    for (int i = 0; i < 12; i += 3)
    {
        data[i] = r;
        data[i + 1] = g;
        data[i + 2] = b;
    }

    if (texture[0] != 0)
        glDeleteTextures(1, &texture[0]);

    glGenTextures(1, &texture[0]);

    width = 2;
    height = 2;

    CreateOpenGLTexture(
        texture[0],
        width,
        height,
        GL_RGB,
        data
    );
}

// Windows resource loading is not supported on Linux.
// These functions remain to preserve the original class interface.

void GLTexture::LoadFromResource(char* name)
{
    (void)name;
    printf("Windows resources are not supported on Linux.\n");
}

void GLTexture::LoadBMPResource(char* name)
{
    (void)name;
}

void GLTexture::LoadTGAResource(char* name)
{
    (void)name;
}
