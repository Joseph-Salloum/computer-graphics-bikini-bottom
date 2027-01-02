#pragma once
#include "objects/GameObject.h"

// Parked student boat-cars beside the schoolhouse (red + blue).
class BoatingSchoolCars : public GameObject {
private:
    static constexpr double WHEEL_R = 0.5;
    static constexpr int WHEEL_SEGMENTS = 14;

    std::vector<Vector3> hullPoints_;
    std::vector<Vector3> wheelRing_;

    double wheelAngle_ = 0.0;
    bool driving_ = false;

    void calculatePoints();
    void renderOneCar(double offsetX, float r, float g, float b);
    void renderHull(double offsetX, float r, float g, float b);
    void renderCabin(double offsetX);
    void renderWheels(double offsetX);
    void renderWheel(double x, double z);
    void drawBox(const Vector3& mn, const Vector3& mx, float r, float g, float b);

public:
    BoatingSchoolCars();
    void update(double deltaTime) override;
    void loadTextures();
    void setDriving(bool driving) { driving_ = driving; }

protected:
    void renderModel() override;
};
