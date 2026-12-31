#pragma once

#include "objects/GameObject.h"

class HouseTv : public GameObject
{
public:
    HouseTv();

    void loadTextures();
    void update(double deltaTime) override;

protected:
    void renderModel() override;

private:
    // Main body
    static constexpr int BODY_POINTS = 12;
    static constexpr double BODY_WIDTH = 4.0;
    static constexpr double BODY_HEIGHT = 3.4;
    static constexpr double BODY_BOTTOM = 1.15;
    static constexpr double BODY_DEPTH = 1.8;
    static constexpr double BODY_FRONT_Z = BODY_DEPTH / 2.0;
    static constexpr double BODY_BACK_Z = -BODY_DEPTH / 2.0;

    // Screen
    static constexpr int SCREEN_POINTS = 12;
    static constexpr double SCREEN_WIDTH = 2.75;
    static constexpr double SCREEN_HEIGHT = 2.05;
    static constexpr double SCREEN_CENTER_Y = 2.85;
    static constexpr double SCREEN_CORNER_RADIUS = 0.35;
    static constexpr double SCREEN_FRAME_DEPTH = 0.12;

    // Stand
    static constexpr int STAND_POINTS = 4;
    static constexpr double STAND_DEPTH = 1.35;
    static constexpr double STAND_FRONT_Z = STAND_DEPTH / 2.0;
    static constexpr double STAND_BACK_Z = -STAND_DEPTH / 2.0;

    static constexpr double STAND_BOTTOM_Y = 0.12;
    static constexpr double STAND_TOP_Y = 0.85;
    static constexpr double STAND_BOTTOM_WIDTH = 3.5;
    static constexpr double STAND_TOP_WIDTH = 2.6;

    // Neck
    static constexpr double NECK_WIDTH = 1.5;
    static constexpr double NECK_DEPTH = 1.1;
    static constexpr double NECK_BOTTOM_Y = 0.75;
    static constexpr double NECK_TOP_Y = 1.45;

    // Antennas
    static constexpr double ANTENNA_BASE_Y = 4.55;
    static constexpr double ANTENNA_BASE_Z = 0.0;
    static constexpr double ANTENNA_LENGTH = 2.3;
    static constexpr double ANTENNA_WIDTH = 0.055;
    static constexpr double ANTENNA_DEPTH = 0.055;
    static constexpr double ANTENNA_ANGLE_LEFT = 125.0;
    static constexpr double ANTENNA_ANGLE_RIGHT = 55.0;

    // Side extensions
    static constexpr double SIDE_EXTENSION_WIDTH = 0.35;
    static constexpr double SIDE_EXTENSION_HEIGHT = 0.95;
    static constexpr double SIDE_EXTENSION_DEPTH = 0.65;
    static constexpr double SIDE_EXTENSION_Y = 3.0;

    // Front buttons
    static constexpr double BUTTON_WIDTH = 0.42;
    static constexpr double BUTTON_HEIGHT = 0.42;
    static constexpr double BUTTON_DEPTH = 0.12;
    static constexpr double BUTTON_Y = 1.55;

    // Colors
    static constexpr float BODY_R = 0.92f;
    static constexpr float BODY_G = 0.95f;
    static constexpr float BODY_B = 0.99f;

    static constexpr float FRAME_R = 0.70f;
    static constexpr float FRAME_G = 0.75f;
    static constexpr float FRAME_B = 0.62f;

    static constexpr float SCREEN_R = 0.55f;
    static constexpr float SCREEN_G = 0.55f;
    static constexpr float SCREEN_B = 0.59f;

    static constexpr float BUTTON_R = 0.98f;
    static constexpr float BUTTON_G = 0.90f;
    static constexpr float BUTTON_B = 0.94f;

    std::vector<Vector3> bodyPoints;
    std::vector<Vector3> standPoints;
    std::vector<Vector3> screenOuterPoints;
    std::vector<Vector3> screenInnerPoints;

    std::vector<std::pair<float, float>> screenTextureCoords;

    unsigned int tvTexture = 0;

    void calculateBodyPoints();
    void calculateStandPoints();

    void renderBody();
    void renderScreen();
    void renderStand();
    void renderNeck();
    void renderAntennas();
    void renderSideExtensions();
    void renderButtons();

    void drawBox(const Vector3& min, const Vector3& max, float r, float g, float b);
    void drawRod(const Vector3& start, const Vector3& end);
};