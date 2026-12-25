#pragma once
#include "Gfx.h"

class Color
{
public:
    const float r,g,b;
    
    Color();
    
    Color(float r,float g, float b);
    
    Color(int r,int g, int b);

    Color darker();

};