
#pragma once

#include "objects/GameObject.h"

class KrustyKrabExterior : public GameObject {
private:
    double width;
    double depth;
    double wallHeight;
    double radius;
    double sideThickness;
    double doorWidth;
    const int POINTS = 10;

    unsigned int woodTexture;
    unsigned int flagTexture;
    unsigned int posterTexture;
    unsigned int shellTexture;

    std::vector<Vector3> outerSidePoints;
    std::vector<Vector3> innerSidePoints;

    void calculateSidePoints();

    void renderSidewalls();
    void renderMainBody();
    void renderFrontGlass();
    void renderBackGlass();
    void renderDoors();
    void renderWoodenFrame();
    void renderFlags();
    void renderPosters();
    void renderShellSign();

public:
    KrustyKrabExterior(
        double width = 24.0,
        double depth = 12.0,
        double wallHeight = 8.0
    );

    void update(double deltaTime) override;
    void loadTextures();

protected:
    void renderModel() override;
};