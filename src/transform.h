#pragma once
#include <memory>
#include "hittable.h"
#include "common.h"
#include "aabb.h"
#include "ray.h"
#include "vec3.h"
#include <cmath>
#include <limits>


class translate : public hittable{
public:
    translate(const std::shared_ptr<hittable>& p, const vec3& displacement)
        : ptr(p), offset(displacement){}

    bool hit(const ray& r, double t_min, double t_max, hit_record& rec) const override{
        //move into obj space
         ray moved_r(r.origin() - offset, r.direction(), r.time());

        if (!ptr->hit(moved_r, t_min, t_max, rec))
            return false;


        rec.p += offset;

        //use moved ray for the front face logic
        rec.set_face_normal(moved_r, rec.normal);
        return true;
    }

    bool bounding_box(aabb& output_box) const override{
        aabb box;
        if (!ptr->bounding_box(box))
            return false;

        output_box = aabb(box.min()+offset, box.max()+offset);
        return true;

    }


private:
    std::shared_ptr<hittable> ptr;
    vec3 offset;
};

class rotate_y : public hittable{
public:
    rotate_y(const std::shared_ptr<hittable>& p, double angle_degrees)
        : ptr(p)
    {
         double radians = degrees_to_radians(angle_degrees);
        sin_theta = std::sin(radians);
        cos_theta = std::cos(radians);
        has_box = ptr->bounding_box(bbox);

        // bvh would breaks
        if (!has_box) return;

        vec3 minp(std::numeric_limits<double>::infinity(),
                   std::numeric_limits<double>::infinity(),
                   std::numeric_limits<double>::infinity());

        vec3 maxp(-std::numeric_limits<double>::infinity(),
                  -std::numeric_limits<double>::infinity(),
                  -std::numeric_limits<double>::infinity());

        //rotate all corners of bbox
        for (int i=0; i<2; i++){
            for (int j=0; j<2; j++){
                for (int k=0; k<2; k++){
                    double x = i ? bbox.max().x() : bbox.min().x();
                    double y = j ? bbox.max().y() : bbox.min().y();
                    double z = k ? bbox.max().z() : bbox.min().z();

                    //forward rotation
                    double newx =  cos_theta*x + sin_theta*z;
                    double newz = -sin_theta*x + cos_theta*z;

                    vec3 tester(newx, y, newz);

                    minp = vec3(std::fmin(minp.x(), tester.x()),
                                std::fmin(minp.y(), tester.y()),
                                std::fmin(minp.z(), tester.z()));

                    maxp = vec3(std::fmax(maxp.x(), tester.x()),
                                std::fmax(maxp.y(), tester.y()),
                                std::fmax(maxp.z(), tester.z()));


                }
            }
        }

        bbox = aabb(minp, maxp);
    }


    bool hit(const ray& r, double t_min, double t_max, hit_record& rec) const override{
        vec3 origin = r.origin();
        vec3 direction = r.direction();

        // xprime = cos*x - sin*z, zprime = sin*x + cos*z
        double ox = cos_theta*origin.x() - sin_theta*origin.z();
        double oz = sin_theta*origin.x() + cos_theta*origin.z();
        double dx = cos_theta*direction.x() - sin_theta*direction.z();
        double dz = sin_theta*direction.x() + cos_theta*direction.z();

        ray rotated_r(vec3(ox, origin.y(), oz), vec3(dx, direction.y(), dz), r.time());

        if  (!ptr->hit(rotated_r, t_min, t_max, rec))
            return false;

        vec3 p = rec.p;
        vec3 n = rec.normal;

        double px =  cos_theta*p.x() + sin_theta*p.z();
        double pz = -sin_theta*p.x() + cos_theta*p.z();
        double nx =  cos_theta*n.x() + sin_theta*n.z();
        double nz = -sin_theta*n.x() + cos_theta*n.z();

        rec.p = vec3(px, p.y(), pz);
        vec3 outward_normal(nx, n.y(), nz);

        //original ray r gonna be correct front_face
        rec.set_face_normal(r, outward_normal);
        return true;
    }


    bool bounding_box(aabb& output_box) const override{
        if (!has_box) return false;
        output_box = bbox;
        return true;
    }

private:
    std::shared_ptr<hittable> ptr;
    double sin_theta = 0.0;
    double cos_theta = 1.0;
    bool has_box = false;
    aabb bbox;
};