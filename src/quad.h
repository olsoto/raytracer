#pragma once
#include <memory>
#include <cmath>
#include "hittable.h"
#include "material.h"
#include "aabb.h"
#include "vec3.h"

class quad : public hittable{
public:
    quad(const vec3& Q, const vec3& u, const vec3& v, const std::shared_ptr<material>& mat)
        : Q(Q), u(u), v(v), mat(mat)
    {
        auto n = cross(u, v);
        normal = unit_vector(n);
        D = dot(normal, Q);
        w = n/dot(n, n);
        set_bounding_box();
    }

    bool hit(const ray& r, double t_min, double t_max, hit_record& rec) const override{
        auto denom = dot(normal, r.direction());

        //if ray parallel to plane then no hit
        if (std::fabs(denom) < 1e-8) return false;

        //ray plane intersection
        auto t = (D-dot(normal, r.origin()))/denom;
        if (t<t_min || t>t_max) return false;

        //planar coords calculated from the cached w
        vec3 intersection = r.at(t);
        vec3 planar = intersection-Q;
        auto alpha = dot(w, cross(planar, v));
        auto beta = dot(w, cross(u, planar));

        if (!is_interior(alpha, beta, rec)) return false;

        rec.t = t;
        rec.p = intersection;
        rec.mat = mat;
        rec.set_face_normal(r, normal);
        return true;

    }

    bool bounding_box(aabb& output_box) const override{
        output_box = bbox;
        return true;
    }



private:
    vec3 Q;
    vec3 u, v;
    vec3 w;
    std::shared_ptr<material> mat;
    aabb bbox;
     vec3 normal;
    double D;

    void set_bounding_box(){
        //bbox of 4 vertices
        aabb b1(Q, Q+u+v);
        aabb b2(Q+u, Q+v);
        bbox = surrounding_box(b1, b2);
    }

    bool is_interior(double a, double b, hit_record& rec) const{
        if (a<0.0 || a>1.0 || b<0.0 || b>1.0) return false;
        rec.u = a;
        rec.v = b;
        return true;

    }
};