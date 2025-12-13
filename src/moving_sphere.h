#pragma once
#include <memory>
#include <cmath>
#include "hittable.h"
#include "aabb.h"
#include "material.h"
#include "common.h"
#include "sphere.h"

class moving_sphere : public hittable{
public:
    moving_sphere(){}
    moving_sphere(
        const vec3& center0,
        const vec3& center1,
        double time0,
        double time1,
        double radius,
        std::shared_ptr<material> m
    )
        : c0(center0), c1(center1),
          t0(time0), t1(time1),
          r(radius), mat(m)
    {}

    vec3 center(double time) const{
        if (t1 == t0) return c0;
        return c0 + ((time-t0) / (t1-t0)) * (c1-c0);
    }

    bool hit(const ray& ray_in, double t_min, double t_max, hit_record& rec) const override{
        vec3 cen = center(ray_in.time());
        vec3 oc = ray_in.origin()-cen;
        double a = ray_in.direction().length_squared();
        double half_b = dot(oc, ray_in.direction());
        double c = oc.length_squared() - r*r;

        double discriminant = half_b*half_b - a*c;
        if (discriminant<0) return false;
        double sqrtd = std::sqrt(discriminant);

        double root = (-half_b - sqrtd)/a;
        if (root < t_min || root > t_max){
            root = (-half_b + sqrtd)/a;
            if (root<t_min || root>t_max) return false;
        }

        rec.t = root;
        rec.p = ray_in.at(rec.t);
        vec3 outward_normal = (rec.p-cen)/r;
        rec.set_face_normal(ray_in, outward_normal);

        get_sphere_uv(outward_normal, rec.u, rec.v);
        rec.mat = mat;
        return true;
    }

    bool bounding_box(aabb& output_box) const override{
        aabb box0(center(t0)-vec3(r,r,r), center(t0)+vec3(r,r,r));
        aabb box1(center(t1)-vec3(r,r,r), center(t1)+vec3(r,r,r));
        output_box = surrounding_box(box0, box1);
        return true;
    }


public:
    vec3 c0, c1;
    double t0, t1;
    double r;
    std::shared_ptr<material> mat;
};