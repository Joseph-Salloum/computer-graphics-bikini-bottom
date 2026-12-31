#include "objects/interior/Interior.h"

Interior::Interior(Door& doorRef)
    : door(doorRef),
      roomHalfW(0.0),
      roomFrontZ(0.0),
      roomBackZ(0.0),
      roomBottomY(0.0),
      roomTopY(0.0)
{
    sofa.setPosition(1.0, 0.0, -3);
    // sofa.setRotation(0,-10,0);
    sofa.setScale(0.9,0.9,0.9);

    chair1.setPosition(-2, 0.0, -2.5);
    chair1.setRotation(0, 55, 0);
    // chair1.setScale(0.9, 0.9, 0.9);

    chair2.setPosition(2.5, 0.0, -1);
    chair2.setRotation(0, -90, 0);
    // chair2.setScale(0.9, 0.9, 0.9);

    tv.setPosition(-1.0, 0, 1);
    tv.setRotation(0, 150, 0);
    tv.setScale(0.25, 0.25, 0.25);

    wallFish.setPosition(-ROOM_WIDTH/2, ROOM_HEIGHT/2, 0);
    wallFish.setRotation(0,90,0);
    wallFish.setScale(0.6, 0.6, 0.6);

    calculateRoomPoints();
}

void Interior::loadTextures()
{
    sofa.loadTextures();
    chair1.loadTextures();
    chair2.loadTextures();
    tv.loadTextures();
    wallFish.loadTextures();
    wallTexture = LoadTexture("assets/textures/phwall.jpeg");
    ceilingTexture = LoadTexture("assets/textures/phceiling.jpeg");
}

void Interior::update(double deltaTime)
{
    (void)deltaTime;
}

void Interior::renderModel()
{
    renderRoom();

    sofa.render();
    chair1.render();
    chair2.render();
    tv.render();
    wallFish.render();
}

void Interior::calculateRoomPoints()
{
    roomHalfW = ROOM_WIDTH / 2.0;      
    roomFrontZ = -ROOM_DEPTH/2;
    roomBackZ = ROOM_DEPTH/2;                   
    roomBottomY = 0.0;
    roomTopY = ROOM_HEIGHT;            
}

void Interior::renderRoom()
{
    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);

    glEnable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);

    const std::vector<std::pair<float, float>> uv = {
        {0.0f, 0.0f},
        {1.0f, 0.0f},
        {1.0f, 1.0f},
        {0.0f, 1.0f}
    };

    // Left wall
    Helper::fillFace({
        {-roomHalfW, roomBottomY, roomFrontZ},
        {-roomHalfW, roomBottomY, roomBackZ},
        {-roomHalfW, roomTopY, roomBackZ},
        {-roomHalfW, roomTopY, roomFrontZ}
    }, uv, wallTexture);

    // Right wall
    Helper::fillFace({
        {roomHalfW, roomBottomY, roomBackZ},
        {roomHalfW, roomBottomY, roomFrontZ},
        {roomHalfW, roomTopY, roomFrontZ},
        {roomHalfW, roomTopY, roomBackZ}
    }, uv, wallTexture);

    // Front wall
    Helper::fillFace({
        {-roomHalfW, roomBottomY, roomFrontZ},
        {roomHalfW, roomBottomY, roomFrontZ},
        {roomHalfW, roomTopY, roomFrontZ},
        {-roomHalfW, roomTopY, roomFrontZ}
    }, uv, wallTexture);

    // Back wall with doorway
    const int xDiv = 16;
    const int yDiv = 12;

    for (int i = 0; i < xDiv; ++i)
    {
        double x0 = -roomHalfW + ROOM_WIDTH * i / xDiv;
        double x1 = -roomHalfW + ROOM_WIDTH * (i + 1) / xDiv;

        for (int j = 0; j < yDiv; ++j)
        {
            double y0 = roomBottomY + (roomTopY - roomBottomY) * j / yDiv;
            double y1 = roomBottomY + (roomTopY - roomBottomY) * (j + 1) / yDiv;

            std::vector<Vector3> face = {
                {x0, y0, roomBackZ},
                {x1, y0, roomBackZ},
                {x1, y1, roomBackZ},
                {x0, y1, roomBackZ}
            };

            if (!door.isInside(face))
            {
                std::vector<std::pair<float, float>> textureCoords = {
                    {
                        static_cast<float>((x0 + roomHalfW) / ROOM_WIDTH),
                        static_cast<float>((y0 - roomBottomY) / ROOM_HEIGHT)
                    },
                    {
                        static_cast<float>((x1 + roomHalfW) / ROOM_WIDTH),
                        static_cast<float>((y0 - roomBottomY) / ROOM_HEIGHT)
                    },
                    {
                        static_cast<float>((x1 + roomHalfW) / ROOM_WIDTH),
                        static_cast<float>((y1 - roomBottomY) / ROOM_HEIGHT)
                    },
                    {
                        static_cast<float>((x0 + roomHalfW) / ROOM_WIDTH),
                        static_cast<float>((y1 - roomBottomY) / ROOM_HEIGHT)
                    }
                };

                Helper::fillFace(face, textureCoords, wallTexture);
            }
        }
    }

    // Ceiling
    Helper::fillFace({
        {-roomHalfW, roomTopY, roomFrontZ},
        {roomHalfW, roomTopY, roomFrontZ},
        {roomHalfW, roomTopY, roomBackZ},
        {-roomHalfW, roomTopY, roomBackZ}
    }, uv, ceilingTexture);

    glColor3f(1.0f, 1.0f, 1.0f);

    if (!oldTexture)
        glDisable(GL_TEXTURE_2D);
}