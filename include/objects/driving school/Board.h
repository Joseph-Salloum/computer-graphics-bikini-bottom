#pragma once

#include "objects/GameObject.h"

class Board : public GameObject
{
private:

    static constexpr float BOARD_COLOR[3] = {0.3f, 0.7f, 0.3f};
    static constexpr float FRAME_COLOR[3] = {0.5f, 0.4f, 0.2f};

    double width;
    double height;

    std::vector<Vector3> outerPoints;
    std::vector<Vector3> innerPoints;

    void renderFrame();
    void calculatePoints();

public:
    Board(double width = 4.0, double height = 3.0);
    void loadTextures();
    
    static constexpr double FRAME_WIDTH = 0.1;
    static constexpr double DEPTH = 0.2;
    static constexpr double HALF_DEPTH = DEPTH / 2.0;

protected:
    void renderModel() override;
};
