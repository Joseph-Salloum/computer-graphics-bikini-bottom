
#pragma once

#include "objects/GameObject.h"
#include "custom elements/GlassDoor.h"
#include "custom elements/Shell.h"
#include "objects/shared/Chimney.h"
#include "KKInterior.h"

class KrustyKrabExterior : public GameObject
{
private:
    const double width = 24.0;
    const double depth = 12.0;
    const double wallHeight = 8.0;
    const double radius = 6;
    const double sideThickness = 0.6;
    const double doorWidth = 5;
    const double addedWood = 2;
    const double posterWidth = 2.7;
    const double posterHeight = 1.3;
    Vector3 signPos{-11, 20, 12};
    const int POINTS = 10;
    GlassDoor rightdoor{0, 0, 0}, leftdoor{0, 0, 0};
    Shell upperShell, lowerShell;
    Chimney chemney{0,0,1,1};
    KrustyKrabInterior interior;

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
    void renderFlags();
    void renderPosters();
    void renderShellSign();
    void renderSurrounding();

public:
    KrustyKrabExterior();

    void update(double deltaTime) override;
    void loadTextures();

protected:
    void renderModel() override;
};