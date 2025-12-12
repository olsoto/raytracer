#pragma once
#include <memory>
#include "hittable.h"
#include "material.h"

inline void get_sphere_uv(const vec3& p, double& u, double& v){
    //p is point on unit sphere
    //u [0,1] around y axis, v [0,1] from -y to +y
    const double pi = 3.1415926535897932385;
    double theta = acos(-p.y());
    double phi = atan2(-p.z(), p.x()) + pi;
    //u = (atan2(-p.z(), p.x()) + pi)/(2*pi);
    //v = acos(-p.y())/pi;
    u = phi/(2*pi);
    v = theta/pi;
}

class sphere : public hittable{
public:
    vec3 center;
    double radius;
    std::shared_ptr<material> mat;

    sphere() {}
    sphere(const vec3& c, double r, std::shared_ptr<material> m)
        : center(c), radius(r), mat(m) {}

    bool hit(const ray& r, double t_min, double t_max, hit_record& rec) const override{
        vec3 oc = r.origin() - center;
        double a = r.direction().length_squared();
        double half_b = dot(oc, r.direction());
        double c = oc.length_squared() - radius*radius;

        double discriminant = half_b*half_b - a*c;
        if (discriminant < 0) return false;
        double sqrtd = std::sqrt(discriminant);

        double root = (-half_b - sqrtd)/a;
        if (root < t_min || root > t_max) {
            root = (-half_b + sqrtd) / a;
            if (root < t_min || root > t_max) return false;
        }

        rec.t = root;
        rec.p = r.at(rec.t);
        vec3 outward_normal = (rec.p-center) / radius;
        get_sphere_uv(outward_normal, rec.u, rec.v);
        rec.set_face_normal(r, outward_normal);
        rec.mat = mat;//attach the material
        return true;

    }

    bool bounding_box(aabb& output_box) const override{
        output_box = aabb(
            center-vec3(radius, radius, radius),
            center+vec3(radius, radius, radius)
        );
        return true;
    }
};
