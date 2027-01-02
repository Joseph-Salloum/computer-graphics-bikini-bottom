#pragma once

#include "objects/GameObject.h"

class Terrain : public GameObject
{
public:
    struct Cell
    {
        int column;
        int row;
        double depth;
    };

    Terrain(double width, double length, double cellSize, const std::vector<Cell>& cells);

    double getHeight(double x, double z) const;

protected:
    void renderModel() override;

private:
    static constexpr double MAX_DEPTH = 3.0;
    static constexpr double RELAXATION = 1.9;
    static constexpr double TOLERANCE = 0.001;
    static constexpr int MAX_ITERATIONS = 2000;

    static constexpr float COLOR[3] = {0.88f, 0.80f, 0.62f};
    static constexpr double LIGHT[3] = {-0.4, 0.8, 0.45};

    double width;
    double length;
    double cellSize;
    int columns;
    int rows;
    GLuint displayList;

    std::vector<double> heights;
    std::vector<bool> pinned;

    void renderGround();
    void renderVertex(int column, int row);

    void calculatePoints(const std::vector<Cell>& cells);
    void pinCells(const std::vector<Cell>& cells);
    void smoothHeights();
    void pin(int column, int row, double height);
    int index(int column, int row) const;
    double heightAt(int column, int row) const;
};