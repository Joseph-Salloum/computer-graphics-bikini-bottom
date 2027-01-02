#pragma once

#include "objects/GameObject.h"
#include "custom elements/GlassDoor.h"
#include "custom elements/Shell.h"
#include "objects/shared/Chimney.h"
#include "KKInterior.h"

class KrustyKrabExterior : public GameObject
{
private:
    static constexpr double width = 24.0;
    static constexpr double depth = 12.0;
    static constexpr double wallHeight = 8.0;
    static constexpr double radius = 6.0;
    static constexpr double sideThickness = 0.6;
    static constexpr double sideWidth = 3.0 * sideThickness;
    static constexpr double innerHalfWidth = width / 2.0 - sideWidth;
    static constexpr double doorWidth = 5.0;
    static constexpr double addedWood = 2.0;
    static constexpr double doorTop = wallHeight - addedWood;
    static constexpr double frameWidth = 0.5;
    static constexpr double layerGap = 0.02;
    static constexpr int POINTS = 10;

    static constexpr double TEXTURE_SPAN = 35.0;

    static constexpr int flagCount = 5;
    static constexpr double flagWidth = 2.0;
    static constexpr double flagHeight = 1.2;
    static constexpr double flagStartX = -9.0;
    static constexpr double flagAngle = 13.0;
    static constexpr double flagSag = 240.0;

    static constexpr double posterWidth = 2.7;
    static constexpr double posterHeight = 1.3;
    static constexpr double posterY = 3.5;
    static constexpr double posterDrop = 1.9;
    static constexpr double posterOffset = 3.0;
    static constexpr double posterInset = 0.075;

    static constexpr double poleHalfWidth = 0.12;
    static constexpr double shellScale = 0.7;
    static constexpr Vector3 signPos{-11.0, 20.0, 12.0};

    static constexpr float poleColor[3] = {0.6f, 0.6f, 0.3f};
    static constexpr float glassColor[4] = {0.45f, 0.85f, 0.95f, 0.35f};

    GlassDoor rightdoor, leftdoor;
    Shell upperShell, lowerShell;
    Chimney chemney{0, 0, 1, 1};
    KrustyKrabInterior interior;

    unsigned int woodTexture = 0;
    unsigned int flagTextures[5] = {0};
    unsigned int posterTexture = 0;
    unsigned int posterTextures[2] = {0};
    unsigned int floorTexture = 0;

    std::vector<Vector3> sideOutline;
    std::vector<Vector3> roofPoints;
    std::vector<double> sideLengths;
    std::vector<double> roofLengths;

    void calculatePoints();
    static std::vector<double> calculateLengths(const std::vector<Vector3>& points);
    static std::pair<float, float> textureCoord(double u, double v);

    void renderSidewalls();
    void renderRoof();
    void renderFloor();
    void renderFrontFrame();
    void renderFlags();
    void renderPosters();
    void renderSignPole();
    void renderBackWall();
    void renderGlass();
    void renderWoodPanel(double left, double right, double bottom, double top, double z);
    void renderImage(double x, double y, double z, double w, double h, unsigned int texture);

public:
    KrustyKrabExterior();

    void update(double deltaTime) override;
    void loadTextures();

protected:
    void renderModel() override;
};