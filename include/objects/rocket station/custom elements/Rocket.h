#pragma once
#include "objects/GameObject.h"

class Rocket : public GameObject
{
private:
    struct Surface
    {
        std::vector<std::vector<Vector3>> rings;
        std::vector<float> uCoords;
        std::vector<float> vCoords;
    };

    static constexpr int SEGMENTS = 20;

    static constexpr int HULL_COUNT = 9;
    static constexpr double HULL_PROFILE[HULL_COUNT][2] = {
        {0.08, 0.00}, {0.08, 0.55}, {0.20, 0.85}, {0.38, 1.00}, {0.55, 0.98},
        {0.70, 0.84}, {0.82, 0.60}, {0.92, 0.32}, {1.00, 0.00}
    };

    static constexpr double PORTHOLE_Y = 0.58;
    static constexpr double PORTHOLE_RADIUS = 0.40;
    static constexpr double GLASS_RADIUS = 0.29;
    static constexpr double SHINE_RADIUS = 0.08;
    static constexpr double SHINE_OFFSET = 0.11;
    static constexpr double PORTHOLE_INNER = 0.85;
    static constexpr double PORTHOLE_OUTER = 1.05;
    static constexpr double LAYER_GAP = 0.01;

    static constexpr double FIN_ROOT = 0.50;
    static constexpr double FIN_SHOULDER = 0.80;
    static constexpr double FIN_TIP = 1.60;
    static constexpr double FIN_ROOT_Y = 0.10;
    static constexpr double FIN_TIP_Y = 0.14;
    static constexpr double FIN_TOP = 0.35;

    static constexpr float FRAME_COLOR[3] = {1.00f, 0.52f, 0.45f};
    static constexpr float GLASS_COLOR[3] = {0.70f, 0.92f, 1.00f};
    static constexpr float SHINE_COLOR[3] = {1.00f, 1.00f, 1.00f};

    double height;
    double radius;
    unsigned int texture;

    Surface hull;

    std::vector<std::vector<Vector3>> finFaces;
    std::vector<std::vector<Vector3>> frameFaces;
    std::vector<std::vector<Vector3>> glassFaces;
    std::vector<std::vector<Vector3>> shineFaces;

    void renderSurface(const Surface& surface);
    void renderFins();
    void renderPortholes();
    void renderFaces(const std::vector<std::vector<Vector3>>& faces, const float* color);

    void calculatePoints();
    void calculateHull();
    void calculateFins();
    void calculatePortholes();

    std::vector<Vector3> createRingY(double x, double y, double radiusX, double radiusZ) const;
    std::vector<Vector3> createDisc(double x, double y, double z, double discRadius) const;
    void calculateTextureCoords(Surface& surface) const;
    double hullRadiusAt(double y) const;

public:
    Rocket(double height, double radius);

    void loadTextures();

protected:
    void renderModel() override;
};