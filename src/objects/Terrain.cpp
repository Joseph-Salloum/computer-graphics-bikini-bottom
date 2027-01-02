#include "objects/Terrain.h"

Terrain::Terrain(double width, double length, double cellSize, const std::vector<Cell>& cells)
    : width(width), length(length), cellSize(cellSize),
      columns(std::max(1, static_cast<int>(std::lround(width / cellSize)))),
      rows(std::max(1, static_cast<int>(std::lround(length / cellSize)))),
      displayList(0)
{
    calculatePoints(cells);
    addTag("ground");
}

void Terrain::renderModel()
{
    if (displayList == 0)
    {
        displayList = glGenLists(1);
        glNewList(displayList, GL_COMPILE);
        renderGround();
        glEndList();
    }

    GLboolean oldTexture = glIsEnabled(GL_TEXTURE_2D);
    glDisable(GL_TEXTURE_2D);

    glCallList(displayList);

    if (oldTexture)
        glEnable(GL_TEXTURE_2D);

    glColor3f(1.0f, 1.0f, 1.0f);
}

void Terrain::renderGround()
{
    for (int row = 0; row < rows; row++)
    {
        glBegin(GL_TRIANGLE_STRIP);

        for (int column = 0; column <= columns; column++)
        {
            renderVertex(column, row);
            renderVertex(column, row + 1);
        }

        glEnd();
    }
}

void Terrain::renderVertex(int column, int row)
{
    double slopeX = (heightAt(column + 1, row) - heightAt(column - 1, row)) / (2.0 * cellSize);
    double slopeZ = (heightAt(column, row + 1) - heightAt(column, row - 1)) / (2.0 * cellSize);
    double size = std::hypot(slopeX, 1.0, slopeZ);
    float shade = static_cast<float>(
        (LIGHT[1] - slopeX * LIGHT[0] - slopeZ * LIGHT[2]) / (size * LIGHT[1]));

    glColor3f(COLOR[0] * shade, COLOR[1] * shade, COLOR[2] * shade);
    glNormal3d(-slopeX / size, 1.0 / size, -slopeZ / size);
    glVertex3d(-width / 2.0 + column * cellSize,
               heightAt(column, row),
               -length / 2.0 + row * cellSize);
}

void Terrain::calculatePoints(const std::vector<Cell>& cells)
{
    heights.assign((columns + 1) * (rows + 1), 0.0);
    pinned.assign(heights.size(), false);

    for (int column = 0; column <= columns; column++)
    {
        pin(column, 0, 0.0);
        pin(column, rows, 0.0);
    }

    for (int row = 0; row <= rows; row++)
    {
        pin(0, row, 0.0);
        pin(columns, row, 0.0);
    }

    pinCells(cells);
    smoothHeights();
}

void Terrain::pinCells(const std::vector<Cell>& cells)
{
    for (const Cell& cell : cells)
    {
        if (cell.column < 0 || cell.column >= columns || cell.row < 0 || cell.row >= rows)
            continue;

        double height = -std::clamp(cell.depth, 0.0, MAX_DEPTH);

        for (int column = cell.column; column <= cell.column + 1; column++)
            for (int row = cell.row; row <= cell.row + 1; row++)
                pin(column, row, height);
    }
}

void Terrain::smoothHeights()
{
    double largestChange = TOLERANCE;

    for (int i = 0; i < MAX_ITERATIONS && largestChange >= TOLERANCE; i++)
    {
        largestChange = 0.0;

        for (int row = 1; row < rows; row++)
        {
            for (int column = 1; column < columns; column++)
            {
                int current = index(column, row);

                if (pinned[current])
                    continue;

                double average = (heights[current - 1] + heights[current + 1]
                                  + heights[current - columns - 1] + heights[current + columns + 1]) / 4.0;
                double change = RELAXATION * (average - heights[current]);

                heights[current] += change;
                largestChange = std::max(largestChange, std::abs(change));
            }
        }
    }
}

void Terrain::pin(int column, int row, double height)
{
    heights[index(column, row)] = height;
    pinned[index(column, row)] = true;
}

int Terrain::index(int column, int row) const
{
    return row * (columns + 1) + column;
}

double Terrain::heightAt(int column, int row) const
{
    return heights[index(std::clamp(column, 0, columns), std::clamp(row, 0, rows))];
}

double Terrain::getHeight(double x, double z) const
{
    double gridX = std::clamp((x + width / 2.0) / cellSize, 0.0, static_cast<double>(columns));
    double gridZ = std::clamp((z + length / 2.0) / cellSize, 0.0, static_cast<double>(rows));
    int column = static_cast<int>(gridX);
    int row = static_cast<int>(gridZ);
    double tx = gridX - column;
    double tz = gridZ - row;

    double back = heightAt(column, row) * (1.0 - tx) + heightAt(column + 1, row) * tx;
    double front = heightAt(column, row + 1) * (1.0 - tx) + heightAt(column + 1, row + 1) * tx;

    return back * (1.0 - tz) + front * tz;
}