#pragma once

#include "objects/shared/Door.h"
#include "objects/shared/WindowFrame.h"
#include "objects/GameObject.h"

class Wall : public GameObject
{
private:
    static constexpr float EDGE_SHADE = 0.75f;

    double width;
    double height;
    double depth;
    std::vector<Door> doors;
    std::vector<WindowFrame> windows;
    int xDivide;
    int yDivide;
    Color color;

    std::vector<std::vector<Vector3>> mainFaces;
    std::vector<std::vector<Vector3>> edgeFaces;

    void renderFaces(const std::vector<std::vector<Vector3>>& faces, float shade);
    bool isOpening(std::vector<Vector3> points);
    void calculatePoints();

public:
    Wall(double width, double height, double depth,
         const std::vector<Door>& doors, const std::vector<WindowFrame>& windows,
         int xDivide, int yDivide, const Color& color);

protected:
    void renderModel() override;
};