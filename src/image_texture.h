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
        std::ifstream in(filename, std::ios::binary);
        width = height = 0;
        data.clear();
        if (!in) return;

        auto next_token = [&](std::string& tok) -> bool{
            while (in >> tok){
                if (!tok.empty() && tok[0] == '#'){
                    // skip rest of comment line
                    std::string dummy;
                    std::getline(in, dummy);
                    continue;
                }
                return true;
            }
            return false;
        };

        std::string magic;
        if (!next_token(magic)) return;
        if (magic != "P3") return;

        std::string wstr, hstr, maxstr;
        if (!next_token(wstr)) return;
        if (!next_token(hstr)) return;
        if (!next_token(maxstr)) return;

        width  = std::stoi(wstr);
        height = std::stoi(hstr);
        int maxv = std::stoi(maxstr);

        if (width<=0 || height<=0) { width = height = 0; return; }
        if (maxv<=0){ width = height = 0; return; }

        data.resize(width*height*3);

        for (int i=0; i<width*height*3; i++){
            std::string xstr;
            if (!next_token(xstr)) { width = height = 0; data.clear(); return; }
            int x = std::stoi(xstr);

            if (maxv!=255){
                x = static_cast<int>((static_cast<double>(x)*255.0) / maxv + 0.5);
            }

            x = std::clamp(x, 0, 255);
            data[i] = static_cast<unsigned char>(x);
        }
    }
};