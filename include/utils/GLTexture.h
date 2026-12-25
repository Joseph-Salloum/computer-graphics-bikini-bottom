#ifndef GLTEXTURE_H
#define GLTEXTURE_H

#include <GL/gl.h>
#include <GL/glu.h>

class GLTexture
{
public:
    char *texturename;
    GLuint texture[1];

    int width;
    int height;

    void Use();

    void BuildColorTexture(
        unsigned char r,
        unsigned char g,
        unsigned char b
    );

    void LoadTGAResource(char *name);
    void LoadBMPResource(char *name);
    void LoadFromResource(char *name);

    void LoadTGA(char *name);
    void LoadBMP(char *name);
    void Load(char *name);

    GLTexture();
    virtual ~GLTexture();
};

#endif
