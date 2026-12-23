#pragma once
#include <variant>

struct BezPath{
    float x[3], y[3], t;
};
struct CircPath {
    float r, g; //distance from center and atraction velocity
    float v; //angular velocity
    float c_x,c_y; //center
    float off_p_ins; //offset per instance
};

using MovePath= std::variant<BezPath, CircPath>;
