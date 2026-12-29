#pragma once
#include "objects/GameObject.h"
class BoatingSchoolFence : public GameObject
{
private:
    static constexpr double FENCE_WIDTH = 60.0;
    static constexpr double FENCE_DEPTH = 60.0;
    static constexpr double FENCE_HEIGHT = 2.6;
    static constexpr double POST_HEIGHT = 8;
    static constexpr double SIGN_WIDTH = 5.0;
    static constexpr double SIGN_HEIGHT = 3.7;

    unsigned int signTexture_;
    std::vector<Vector3> signPoints_;
    std::vector<std::pair<float, float>> signTextureCoords_;
    Vector3 signCenter_;
    std::pair<float, float> signCenterUV_;
    std::vector<Vector3> fenceCorners_;

    void calculatePoints();
    void renderFencePanels();
    void renderPanel(const Vector3 &a, const Vector3 &b, const Vector3 &c, const Vector3 &d);
    void renderPosts();
    void renderSign();
    void renderAnchor(double x, double y, double z, double s);
    void drawBox(const Vector3 &mn, const Vector3 &mx, float r, float g, float b);

public:
    BoatingSchoolFence();
    void loadTextures();

protected:
    void renderModel() override;
};
