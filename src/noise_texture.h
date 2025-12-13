#pragma once
#include <cmath>
#include "texture.h"
#include "perlin.h"
#include "vec3.h"


class noise_texture : public texture{
public:
    noise_texture() : scale(1.0){}
    noise_texture(double sc) : scale(sc){}

    vec3 value(double u, double v, const vec3& p) const override{
        //raw noise
        //return vec3(1,1,1) * noise.noise(scale*p);

        //behaves nicer with gamma (mapped to 0,1)
        //noise can be negative
        //return vec3(1,1,1) * 0.5 * (1.0 + noise.noise(scale*p));

        //turbulence, camo
        //return vec3(1,1,1) * noise.turb(scale*p, 7);

        //marble
        return vec3(0.5, 0.5, 0.5)*(1 + std::sin(scale*p.z() + 10*noise.turb(p, 7)));

    }

private:
    perlin noise;
    double scale;
};