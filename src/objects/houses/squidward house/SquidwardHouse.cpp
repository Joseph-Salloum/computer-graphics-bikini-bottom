#include "../../../../include/objects/houses/squidward house/SquidwardHouse.h"

void SquidwardHouse::loadTextures() {
    houseTexture = LoadTexture("assets/textures/lot marble.jpg");
}

SquidwardHouse::SquidwardHouse(double upperRadius, double lowerRadius, double height)
    : upperRadius(upperRadius),
      lowerRadius(lowerRadius),
      height(height){

    if (upperRadius <= 0 || lowerRadius <= 0 || height <= 0)
        throw std::invalid_argument("Invalid Squidward house dimensions");

    calculateSidePoints();

    double doorZ = lowerRadius + 0.1;
    double windowY = height * 1.9/ 3.0 - 1.5;
    double windowZ = getRadiusAtHeight(windowY)-0.7;

    door.setPosition(0, 0, doorZ);

    leftWindow.setRotation(0, -10, 0);
    leftWindow.setPosition(-2.2, windowY, windowZ);

    rightWindow.setRotation(0, 10, 0);
    rightWindow.setPosition(2.2, windowY, windowZ);
}

void SquidwardHouse::update(double deltaTime) {
}

double SquidwardHouse::getRadiusAtHeight(double y) const {
    double t = y / height;
    return lowerRadius + t * (upperRadius - lowerRadius);
}

void SquidwardHouse::calculateSidePoints() {
    constexpr double PI = M_PI;

    const double frontStart = PI / 6.0;
    const double frontAngle = 2.0 * PI / 3.0;
    const double backAngle = 4.0 * PI / 3.0;

    lowerCircle.clear();
    upperCircle.clear();

    lowerCircle.reserve(TOTAL_POINTS);
    upperCircle.reserve(TOTAL_POINTS);

    // Front points: 120 degrees.
    for (int i = 0; i < FRONT_POINTS; i++) {
        double angle = frontStart + frontAngle * i / FRONT_POINTS;

        lowerCircle.push_back({
            lowerRadius * std::cos(angle),
            0,
            lowerRadius * std::sin(angle)
        });

        upperCircle.push_back({
            upperRadius * std::cos(angle),
            height,
            upperRadius * std::sin(angle)
        });
    }

    // Back points: remaining 240 degrees.
    for (int i = 0; i < BACK_POINTS; i++) {
        double angle = frontStart + frontAngle +
                       backAngle * i / BACK_POINTS;

        lowerCircle.push_back({
            lowerRadius * std::cos(angle),
            0,
            lowerRadius * std::sin(angle)
        });

        upperCircle.push_back({
            upperRadius * std::cos(angle),
            height,
            upperRadius * std::sin(angle)
        });
    }
}

void SquidwardHouse::renderModel() {
    renderBody();
    renderEars();
    renderEyebrow();
    renderNose();

    door.render();
    leftWindow.render();
    rightWindow.render();
}

void SquidwardHouse::renderBody() {
    constexpr double PI = M_PI;
    constexpr int LOWER_SECTIONS = 25;

    const double frontStart = PI / 6.0;
    const double frontAngle = 2.0 * PI / 3.0;
    const double backAngle = 4.0 * PI / 3.0;
    const double eyebrowY = height * 1.9/ 3.0;

    // Returns the surface point at a given angle and height.
    auto getPoint = [&](double angle, double y) -> Vector3 {
        double radius = getRadiusAtHeight(y);

        return {
            radius * std::cos(angle),
            y,
            radius * std::sin(angle)
        };
    };

    // Converts an angle into a continuous texture U coordinate.
    // U = 0 at the beginning of the front.
    // U = 1 at the same position after one complete revolution.
    auto getU = [&](double angle) -> float {
        return static_cast<float>((angle - frontStart) / (2.0 * PI));
    };

    // BACK: 12 large vertical quads.
    for (int i = 0; i < BACK_POINTS; i++) {
        int index = FRONT_POINTS + i;
        int next = (index + 1) % TOTAL_POINTS;

        double angle1 = frontStart + frontAngle +
                        backAngle * i / BACK_POINTS;

        double angle2 = frontStart + frontAngle +
                        backAngle * (i + 1) / BACK_POINTS;

        std::vector<Vector3> face = {
            lowerCircle[index],
            upperCircle[index],
            upperCircle[next],
            lowerCircle[next]
        };

        std::vector<std::pair<float, float>> textureCoords = {
            {getU(angle1), 0.0f},
            {getU(angle1), 1.0f},
            {getU(angle2), 1.0f},
            {getU(angle2), 0.0f}
        };

        Helper::fillFace(face, textureCoords, houseTexture);
    }

    // FRONT: 30 smaller angular segments.
    for (int i = 0; i < FRONT_POINTS; i++) {
        double angle1 = frontStart + frontAngle * i / FRONT_POINTS;
        double angle2 = frontStart + frontAngle * (i + 1) / FRONT_POINTS;

        float u1 = getU(angle1);
        float u2 = getU(angle2);

        // Upper front section: one complete quad.
        std::vector<Vector3> upperFace = {
            getPoint(angle1, eyebrowY),
            upperCircle[i + 1],
            upperCircle[i],
            getPoint(angle2, eyebrowY)
        };

        std::vector<std::pair<float, float>> upperUV = {
            {u1, static_cast<float>(eyebrowY / height)},
            {u2, 1.0f},
            {u1, 1.0f},
            {u2, static_cast<float>(eyebrowY / height)}
        };

        // Use consistent vertex order and matching UV order.
        upperFace = {
            getPoint(angle1, eyebrowY),
            getPoint(angle1, height),
            getPoint(angle2, height),
            getPoint(angle2, eyebrowY)
        };

        upperUV = {
            {u1, static_cast<float>(eyebrowY / height)},
            {u1, 1.0f},
            {u2, 1.0f},
            {u2, static_cast<float>(eyebrowY / height)}
        };

        Helper::fillFace(upperFace, upperUV, houseTexture);

        // Lower front section: subdivided for door/window openings.
        for (int j = 0; j < LOWER_SECTIONS; j++) {
            double y1 = eyebrowY * j / LOWER_SECTIONS;
            double y2 = eyebrowY * (j + 1) / LOWER_SECTIONS;

            std::vector<Vector3> face = {
                getPoint(angle1, y1),
                getPoint(angle1, y2),
                getPoint(angle2, y2),
                getPoint(angle2, y1)
            };

            // Skip wall sections that overlap an opening.
            if (door.isInside(face) ||
                leftWindow.isInside(face) ||
                rightWindow.isInside(face)) {
                continue;
            }

            std::vector<std::pair<float, float>> textureCoords = {
                {u1, static_cast<float>(y1 / height)},
                {u1, static_cast<float>(y2 / height)},
                {u2, static_cast<float>(y2 / height)},
                {u2, static_cast<float>(y1 / height)}
            };

            Helper::fillFace(face, textureCoords, houseTexture);
        }
    }

    // TOP CAP.
    std::vector<Vector3> topFace;
    std::vector<std::pair<float, float>> topUV;

    topFace.reserve(TOTAL_POINTS);
    topUV.reserve(TOTAL_POINTS);

    // Reverse the order so the top face normal points upward.
    for (int i = TOTAL_POINTS - 1; i >= 0; i--) {
        const Vector3& p = upperCircle[i];

        topFace.push_back(p);
        topUV.push_back({
            static_cast<float>(0.5 + p.x / (2.0 * upperRadius)),
            static_cast<float>(0.5 + p.z / (2.0 * upperRadius))
        });
    }

    Helper::fillFace(topFace, topUV, houseTexture);

    // BOTTOM CAP.
    std::vector<Vector3> bottomFace;
    std::vector<std::pair<float, float>> bottomUV;

    bottomFace.reserve(TOTAL_POINTS);
    bottomUV.reserve(TOTAL_POINTS);

    for (int i = 0; i < TOTAL_POINTS; i++) {
        const Vector3& p = lowerCircle[i];

        bottomFace.push_back(p);
        bottomUV.push_back({
            static_cast<float>(0.5 + p.x / (2.0 * lowerRadius)),
            static_cast<float>(0.5 + p.z / (2.0 * lowerRadius))
        });
    }

    Helper::fillFace(bottomFace, bottomUV, houseTexture);
}

void SquidwardHouse::renderEars() {
    double earX = upperRadius + 2.0;
    double earHeight = height / 3.0;

    Cuboid leftEar(
        2,
        earHeight,
        2,
        {-earX, height / 2.0, 0}
    );

    Cuboid rightEar(
        2,
        earHeight,
        2,
        {earX, height / 2.0, 0}
    );

    leftEar.draw(houseTexture);
    rightEar.draw(houseTexture);
}

void SquidwardHouse::renderEyebrow() {
    double eyebrowY = height * 1.9/ 3.0;
    double eyebrowZ = getRadiusAtHeight(eyebrowY);

    Cuboid eyebrow(
        upperRadius * 1.4,
        1.1,
        0.2,
        {0, eyebrowY + 0.3, eyebrowZ}
    );

    eyebrow.draw(houseTexture);
}

void SquidwardHouse::renderNose() {
    double eyebrowY = height * 1.9/ 3.0;

    double bottomWidth = 4.0;
    double topWidth = 1.0;
    double noseHeight = 8.5;
    double noseDepth = 1.0;

    double bottomY = eyebrowY - noseHeight;
    double topY = eyebrowY - 0.1;

    double noseZ = getRadiusAtHeight(bottomY);

    double frontZ = noseZ + noseDepth / 2.0;
    double backZ = noseZ - noseDepth / 2.0;

    double bottomHalf = bottomWidth / 2.0;
    double topHalf = topWidth / 2.0;

    Vector3 frontBottomLeft  = {-bottomHalf, bottomY, frontZ};
    Vector3 frontBottomRight = { bottomHalf, bottomY, frontZ};
    Vector3 frontTopLeft     = {-topHalf, topY, frontZ};
    Vector3 frontTopRight    = { topHalf, topY, frontZ};

    Vector3 backBottomLeft   = {-bottomHalf, bottomY, backZ};
    Vector3 backBottomRight  = { bottomHalf, bottomY, backZ};
    Vector3 backTopLeft      = {-topHalf, topY, backZ};
    Vector3 backTopRight     = { topHalf, topY, backZ};

    std::vector<std::pair<float, float>> uv = {
        {0.0f, 0.0f},
        {1.0f, 0.0f},
        {1.0f, 1.0f},
        {0.0f, 1.0f}
    };

    std::vector<Vector3> frontFace = {
        frontBottomLeft,
        frontBottomRight,
        frontTopRight,
        frontTopLeft
    };

    std::vector<Vector3> backFace = {
        backBottomRight,
        backBottomLeft,
        backTopLeft,
        backTopRight
    };

    std::vector<Vector3> leftFace = {
        backBottomLeft,
        frontBottomLeft,
        frontTopLeft,
        backTopLeft
    };

    std::vector<Vector3> rightFace = {
        frontBottomRight,
        backBottomRight,
        backTopRight,
        frontTopRight
    };

    std::vector<Vector3> bottomFace = {
        backBottomLeft,
        backBottomRight,
        frontBottomRight,
        frontBottomLeft
    };

    std::vector<Vector3> topFace = {
        frontTopLeft,
        frontTopRight,
        backTopRight,
        backTopLeft
    };

    Helper::fillFace(frontFace, uv, houseTexture);
    Helper::fillFace(backFace, uv, houseTexture);
    Helper::fillFace(leftFace, uv, houseTexture);
    Helper::fillFace(rightFace, uv, houseTexture);
    Helper::fillFace(bottomFace, uv, houseTexture);
    Helper::fillFace(topFace, uv, houseTexture);
}
