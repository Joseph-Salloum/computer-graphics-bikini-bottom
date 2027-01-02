#include "../../../../include/objects/krusty krab/custom elements/GlassDoor.h"

GlassDoor::GlassDoor(double width, double height, int side)
    : width(width),
      height(height),
      side(side)
{
    addTag("door");
}

void GlassDoor::update(double deltaTime)
{// pivot is y = 0
}

void GlassDoor::renderModel()
{
    GLboolean textureWasEnabled = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);
    glPushMatrix();
    if(side < 0){
        glRotated(180,0,1,0);
    }

    renderDoor();
    renderHandle();

    glPopMatrix();
    if (textureWasEnabled)
        glEnable(GL_TEXTURE_2D);
}

void GlassDoor::renderDoor()
{
    GLboolean oldBlend = glIsEnabled(GL_BLEND);
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    GLboolean oldDepthMask;

    glGetBooleanv(GL_DEPTH_WRITEMASK, &oldDepthMask);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

    glColor4f(0.45f, 0.85f, 0.95f, 0.45f);

    Helper::fillFace({{0.0, 0.0, 0},
                      {-width+0.03, 0.0, 0},
                      {-width+0.03, height, 0},
                      {0.0, height, 0}});

    glDepthMask(oldDepthMask);

    if (!oldBlend)
        glDisable(GL_BLEND);

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);    
}

void GlassDoor::renderHandle()
{
    double z = 0;
    if(side < 0)
        z=-0.1;
    else
        z=0.1;
    glEnable(GL_COLOR);
    glColor3f(1,0.8,0.4);
    Helper::fillFace({{-width+0.4, height/2 + 0.5, z},
                      {-width+0.7, height/2 + 0.55, z},
                      {-width+0.7, height/2 - 0.5, z},
                      {-width+0.4, height/2 - 0.5, z}
    });
}
