#pragma once
#include <memory>
#include <limits>
#include <cmath>
#include "hittable.h"
#include "material.h"
#include "texture.h"
#include "common.h"


class constant_medium : public hittable{
public:
    constant_medium(std::shared_ptr<hittable> b, double d, std::shared_ptr<texture> a)
        : boundary(b),
          neg_inv_density(-1.0/d),
          phase_function(std::make_shared<isotropic>(a)){}

    constant_medium(std::shared_ptr<hittable> b, double d, const vec3& c)
        : boundary(b),
          neg_inv_density(-1.0/d),
          phase_function(std::make_shared<isotropic>(c)){}

    bool hit(const ray& r, double t_min, double t_max, hit_record& rec) const override{
         hit_record rec1, rec2;

        if (!boundary->hit(r, -std::numeric_limits<double>::infinity(),
                              std::numeric_limits<double>::infinity(), rec1))
            return false;

        if (!boundary->hit(r, rec1.t + 0.0001,
                              std::numeric_limits<double>::infinity(), rec2))
            return false;

        if (rec1.t<t_min) rec1.t = t_min;
        if (rec2.t>t_max) rec2.t = t_max;

        if (rec1.t>=rec2.t)
            return false;

        if (rec1.t < 0)
            rec1.t = 0;

         const auto ray_length = r.direction().length();
        const auto distance_inside_boundary = (rec2.t-rec1.t) * ray_length;

        // this just guards against log(0)
        auto rnd = random_double();
        if (rnd<1e-12) rnd = 1e-12;

        const auto hit_distance = neg_inv_density*std::log(rnd);

        if (hit_distance>distance_inside_boundary)
            return false;

        rec.t = rec1.t + hit_distance/ray_length;
        rec.p = r.at(rec.t);

        // this isnt a surface just arbitrary
        rec.normal = vec3(1,0,0);
        rec.front_face = true;
        rec.mat = phase_function;
        rec.u = 0.0;
        rec.v = 0.0;
        return true;

    }

    bool bounding_box(aabb& output_box) const override{
         return boundary->bounding_box(output_box);
    }

    
private:
    std::shared_ptr<hittable> boundary;
    double neg_inv_density;
    std::shared_ptr<material> phase_function;
};