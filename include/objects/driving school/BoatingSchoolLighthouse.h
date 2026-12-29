#pragma once
#include "objects/GameObject.h"

// Red-and-white lighthouse behind the schoolhouse.
class BoatingSchoolLighthouse : public GameObject {
private:
    static constexpr int SEGMENTS = 20;
    static constexpr double RADIUS_BOTTOM = 3.2;
    static constexpr double RADIUS_TOP = 2.2;
    static constexpr double RED_HEIGHT = 9;
    static constexpr double WHITE_HEIGHT = 7;
    static constexpr double LAMP_HEIGHT = 3;

    std::vector<Vector3> bottomRing_;
    std::vector<Vector3> redTopRing_;
    std::vector<Vector3> whiteTopRing_;
    std::vector<Vector3> lampRing_;
    std::vector<Vector3> roofRing_;

    void calculatePoints();
    void renderTower();
    void renderLampRoom();
    void renderRoof();
    void drawBox(const Vector3& mn, const Vector3& mx, float r, float g, float b);

public:
    BoatingSchoolLighthouse();
    void loadTextures();

protected:
    void renderModel() override;
};
