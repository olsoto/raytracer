#pragma once
#include <memory>
#include "vec3.h"


class texture{
public:
    virtual ~texture() = default;
    virtual vec3 value(double u, double v, const vec3& p) const = 0;

};


class solid_color : public texture{
public:
    vec3 color_value;
    solid_color(){}
    solid_color(const vec3& c) : color_value(c){}

    vec3 value(double, double, const vec3&) const override{
        return color_value;
    }

};

class checker_texture : public texture{
public:
    std::shared_ptr<texture> even;
    std::shared_ptr<texture> odd;
    double scale;

    checker_texture() : scale(10.0) {}
    checker_texture(std::shared_ptr<texture> e, std::shared_ptr<texture> o, double s=10.0)
        : even(e), odd(o), scale(s) {}

    vec3 value(double u, double v, const vec3& p) const override{
        auto sines = sin(scale*p.x()) * sin(scale*p.z());
        return (sines < 0) ? odd->value(u,v,p) : even->value(u,v,p);
    }
};