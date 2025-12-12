#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include "texture.h"


class image_texture : public texture{
public:
    image_texture() : width(0), height(0) {}
    image_texture(const std::string& filename) { load_ppm(filename); }

    vec3 value(double u, double v, const vec3&) const override{
        if (width == 0 || height == 0) return vec3(0,1,1); // debug cyan

        u = std::clamp(u, 0.0, 1.0);
        v = 1.0 - std::clamp(v, 0.0, 1.0); // flip V, image coords

        int i = static_cast<int>(u * (width - 1));
        int j = static_cast<int>(v * (height - 1));

        int idx = 3 * (j * width + i);
        double r = data[idx + 0] / 255.0;
        double g = data[idx + 1] / 255.0;
        double b = data[idx + 2] / 255.0;

        return vec3(r,g,b);
    }

private:
    int width, height;
    std::vector<unsigned char> data; // will be RGBRGB and so on

    void load_ppm(const std::string& filename){
        std::ifstream in(filename);
        width = height = 0;
        data.clear();
        if (!in) return;

        std::string magic;
        in >> magic;
        if (magic!="P3") return;

        in >> width >> height;
        int maxv;
        in >> maxv;
        if (width <= 0 || height <= 0) { width = height = 0; return; }

        data.resize(width*height*3);
        for (int i = 0; i < width * height * 3; i++) {
            int x;
            if (!(in >> x)) { width = height = 0; data.clear(); return; }
            x = std::clamp(x, 0, 255);
            data[i] = static_cast<unsigned char>(x);
        }

    }
};