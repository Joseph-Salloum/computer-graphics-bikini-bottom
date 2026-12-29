#pragma once

#include "objects/GameObject.h"

class RectWindow : public GameObject
{
private:
    static constexpr float FRAME_COLOR[3] = {0.55f, 0.55f, 0.75f};

    static constexpr double DEFAULT_WIDTH = 3.0;
    static constexpr double DEFAULT_HEIGHT = 2.5;
    static constexpr double FRAME_WIDTH = 0.3;
    static constexpr double DEPTH = 0.4;
    static constexpr double HALF_DEPTH = DEPTH / 2.0;
    static constexpr int CORNERS = 4;

    double width;
    double height;
    bool glass;

    std::vector<Vector3> outerPoints;
    std::vector<Vector3> innerPoints;

    void renderFrame();
    void renderGlass();
    void calculatePoints();

public:
    RectWindow(double width = DEFAULT_WIDTH, double height = DEFAULT_HEIGHT, bool glass = false);

    bool isInside(const std::vector<Vector3>& points) const;

protected:
    void renderModel() override;
};