#include "../../../../include/objects/krusty krab/custom elements/Shell.h"

Shell::Shell(){
    calculatePoints();
}

void Shell::update(double deltaTime)
{
}

void Shell::loadTextures()
{
    shellTexture = LoadTexture("assets/textures/houses/lot marble.jpg");
}

void Shell::passTextures(unsigned int texture)
{
    shellTexture = texture;
}

void Shell::renderModel()
{
    glPushMatrix();
    glTranslated(-5.75,0,0);
    renderFrontFace();
    renderDepth();
    glPopMatrix();
}

void Shell::renderFrontFace()
{
    Helper::fillFace(outerPoints, textureCoords, shellTexture);
}

void Shell::renderDepth()
{
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, shellTexture);
    glTexCoord2f(textureCoords[2].first, textureCoords[2].second);
    
    for (int i = 1; i <= 8; i++)
    {
        Helper::fillFace({
            outerPoints[i],
            outerPoints[i + 1],
            upperBackPoint
        });
    }

    // Lower contour depth
    for (int i = 9; i <= 11; i++)
    {
        int next = (i + 1) % outerPoints.size();

        Helper::fillFace({
            outerPoints[i%outerPoints.size()],
            outerPoints[next],
            lowerBackPoint
        });
    }

    //in between
    Helper::fillFace({
        outerPoints[1],
        lowerBackPoint,
        upperBackPoint
    });
    Helper::fillFace({
        outerPoints[9],
        lowerBackPoint,
        upperBackPoint
    });
    glPopAttrib();

}

void Shell::calculatePoints()
{
    for (const Vector3& point : outerPoints)
    {
        textureCoords.push_back({
            static_cast<float>(point.x / xExtend),
            static_cast<float>(1.0 - point.y / yExtend)
        });
    }
}