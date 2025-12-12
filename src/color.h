#pragma once
#include <ostream>
#include <cmath>
#include "vec3.h"

// clamp helper
inline double clamp(double x, double min_val, double max_val){
    if (x<min_val) return min_val;
    if (x>max_val) return max_val;
    return x;
}

// write color w/ gamma correction n multiple samples_per_pixel
inline void write_color(std::ostream& out, const vec3& pixel_color, int samples_per_pixel){
    double r = pixel_color.x();
    double g = pixel_color.y();
    double b = pixel_color.z();

    // average and gamma-correct (gamma=2)
    double scale = 1.0 / samples_per_pixel;
    r = std::sqrt(scale*r);
    g = std::sqrt(scale*g);
    b = std::sqrt(scale*b);

    r = clamp(r, 0.0, 0.999);
    g = clamp(g, 0.0, 0.999);
    b = clamp(b, 0.0, 0.999);

    int ir = static_cast<int>(256*r);
    int ig = static_cast<int>(256*g);
    int ib = static_cast<int>(256*b);

    out << ir << ' ' << ig << ' ' << ib << '\n';
}
