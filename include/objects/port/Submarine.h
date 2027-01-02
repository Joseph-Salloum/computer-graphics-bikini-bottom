#pragma once
#include "objects/GameObject.h"

class Submarine : public GameObject
{
private:
    struct Surface
    {
        std::vector<std::vector<Vector3>> rings;
        std::vector<float> uCoords;
        std::vector<float> vCoords;
    };

    static constexpr int SEGMENTS = 24;

    static constexpr int HULL_COUNT = 11;
    static constexpr double HULL_PROFILE[HULL_COUNT][2] = {
        {-0.50, 0.00}, {-0.48, 0.18}, {-0.38, 0.45}, {-0.24, 0.78}, {-0.08, 0.97}, {0.12, 1.00},
        {0.30, 0.98}, {0.40, 0.86}, {0.46, 0.64}, {0.49, 0.38}, {0.50, 0.00}
    };

    static constexpr int TOWER_COUNT = 4;
    static constexpr double TOWER_PROFILE[TOWER_COUNT][2] = {
        {0.80, 1.00}, {1.60, 0.92}, {1.75, 0.70}, {1.80, 0.00}
    };
    static constexpr double TOWER_X = 0.05;
    static constexpr double TOWER_HALF_LENGTH = 0.12;
    static constexpr double TOWER_HALF_DEPTH = 0.45;

    static constexpr double MAST_RADIUS = 0.07;
    static constexpr double MAST_BOTTOM = 1.70;
    static constexpr double MAST_TOP = 2.35;
    static constexpr double HEAD_RADIUS = 0.11;
    static constexpr double HEAD_LENGTH = 0.35;

    static constexpr int PORTHOLE_COUNT = 3;
    static constexpr double PORTHOLE_XS[PORTHOLE_COUNT] = {-0.15, 0.07, 0.29};
    static constexpr double PORTHOLE_RADIUS = 0.26;
    static constexpr double GLASS_RADIUS = 0.18;
    static constexpr double SHINE_RADIUS = 0.05;
    static constexpr double SHINE_OFFSET = 0.07;
    static constexpr double PORTHOLE_INNER = 0.90;
    static constexpr double PORTHOLE_OUTER = 1.03;
    static constexpr double LAYER_GAP = 0.01;

    static constexpr double FIN_BACK_X = -0.46;
    static constexpr double FIN_FRONT_X = -0.30;
    static constexpr double FIN_TIP_X = -0.37;
    static constexpr double FIN_ROOT = 0.10;
    static constexpr double FIN_SHOULDER = 0.40;
    static constexpr double FIN_TOP = 0.95;

    static constexpr int BLADE_COUNT = 3;
    static constexpr double BLADE_CENTER = 0.33;
    static constexpr double BLADE_HALF_LENGTH = 0.25;
    static constexpr double BLADE_HALF_WIDTH = 0.11;
    static constexpr double HUB_RADIUS = 0.12;
    static constexpr double HUB_BACK = 0.16;
    static constexpr double HUB_FRONT = 0.10;
    static constexpr double PROPELLER_OFFSET = 0.08;
    static constexpr double SPIN_SPEED = 360.0;

    static constexpr float FRAME_COLOR[3] = {1.00f, 0.52f, 0.45f};
    static constexpr float GLASS_COLOR[3] = {0.70f, 0.92f, 1.00f};
    static constexpr float SHINE_COLOR[3] = {1.00f, 1.00f, 1.00f};

    double width;
    double radius;
    double propellerAngle;
    unsigned int texture;
    bool wfins; 
    bool wportholes;
    bool wpropellers;
    Surface hull;
    Surface tower;
    Surface mast;
    Surface head;
    Surface hub;

    std::vector<std::vector<Vector3>> finFaces;
    std::vector<std::vector<Vector3>> bladeFaces;
    std::vector<std::vector<Vector3>> frameFaces;
    std::vector<std::vector<Vector3>> glassFaces;
    std::vector<std::vector<Vector3>> shineFaces;

    void renderSurface(const Surface& surface);
    void renderFins();
    void renderPortholes();
    void renderPropeller();
    void renderFaces(const std::vector<std::vector<Vector3>>& faces, const float* color);

    void calculatePoints();
    void calculateHull();
    void calculateTower();
    void calculatePeriscope();
    void calculateFins();
    void calculatePortholes();
    void calculatePropeller();

    std::vector<Vector3> createRingX(double x, double y, double ringRadius) const;
    std::vector<Vector3> createRingY(double x, double y, double radiusX, double radiusZ) const;
    std::vector<Vector3> createDisc(double x, double y, double z, double discRadius) const;
    void calculateTextureCoords(Surface& surface) const;
    double hullRadiusAt(double x) const;

public:
    Submarine(double width, double radius, bool wfins, bool wportholes, bool wpropellers);

    void update(double deltaTime) override;
    void loadTextures();
    void passTextures(unsigned int t);

protected:
    void renderModel() override;
};