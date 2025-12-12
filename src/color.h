#pragma once
#include <ostream>
#include <cmath>
#include "vec3.h"
#include <algorithm>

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

    r = std::clamp(r, 0.0, 0.999);
    g = std::clamp(g, 0.0, 0.999);
    b = std::clamp(b, 0.0, 0.999);

    int ir = static_cast<int>(256*r);
    int ig = static_cast<int>(256*g);
    int ib = static_cast<int>(256*b);

    out << ir << ' ' << ig << ' ' << ib << '\n';
}
