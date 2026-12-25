#include "../../include/utils/Color.h"

Color::Color()
    :r(0.01), g(0.01), b(0.01){}
    
Color::Color(float r,float g, float b)
    :r(r), g(g), b(b){}
    
Color::Color(int r,int g, int b)
    :r(std::min(255,std::max(0,r)/255)), g(std::min(255,std::max(0,g)/255)), b(std::min(255,std::max(0,b)/255)){}
    
Color Color::darker(){
    return Color(r-0.1f,g-0.1,b-0.1);
}
