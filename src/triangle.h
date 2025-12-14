#pragma once
#include <memory>
#include <cmath>
#include "hittable.h"
#include "material.h"
#include "aabb.h"
#include "vec2.h"



class triangle : public hittable{
public:
    vec3 v0, v1, v2;
    vec2 uv0, uv1, uv2;
    bool has_uv = false;
    vec3 n0, n1, n2;
    bool has_vn = false;

    std::shared_ptr<material> mat;

    triangle(const vec3& a, const vec3& b, const vec3& c, std::shared_ptr<material> m)
        : v0(a), v1(b), v2(c), mat(m) {}
    
    triangle(const vec3& a, const vec3& b, const vec3& c,
             const vec2& t0, const vec2& t1, const vec2& t2,
             std::shared_ptr<material> m)
        : v0(a), v1(b), v2(c), uv0(t0), uv1(t1), uv2(t2), has_uv(true), mat(m){}

    triangle(const vec3& a, const vec3& b, const vec3& c,
             const vec3& na, const vec3& nb, const vec3& nc,
             std::shared_ptr<material> m)
        : v0(a), v1(b), v2(c), n0(na), n1(nb), n2(nc), has_vn(true), mat(m){}

    triangle(const vec3& a, const vec3& b, const vec3& c,
             const vec2& t0, const vec2& t1, const vec2& t2,
             const vec3& na, const vec3& nb, const vec3& nc,
             std::shared_ptr<material> m)
        : v0(a), v1(b), v2(c), uv0(t0), uv1(t1), uv2(t2), has_uv(true),
          n0(na), n1(nb), n2(nc), has_vn(true), mat(m){}

    bool hit(const ray& r, double t_min, double t_max, hit_record& rec) const override{
        const double EPS = 1e-8;

        vec3 edge1 = v1 - v0;
        vec3 edge2 = v2 - v0;

        vec3 pvec = cross(r.direction(), edge2);
        double det = dot(edge1, pvec);

        if (std::fabs(det) < EPS) return false;

        double invDet = 1.0/det;
        vec3 tvec = r.origin() - v0;

        double u = dot(tvec, pvec)*invDet;
        if (u < 0.0 || u > 1.0) return false;

        vec3 qvec = cross(tvec, edge1);
        double v = dot(r.direction(), qvec) * invDet;
        if (v < 0.0 || u + v > 1.0) return false;

        double t = dot(edge2, qvec) * invDet;
        if (t < t_min || t > t_max) return false;

        rec.t = t;
        rec.p = r.at(t);

        // rec.u = u;
        // rec.v = v;
        double w = 1.0-u-v;

        vec3 face_normal = unit_vector(cross(edge1, edge2));
        vec3 outward_normal = face_normal;
        if (has_vn){
            outward_normal = unit_vector(w*n0 + u*n1 + v*n2);
            if (outward_normal.length_squared()<1e-20) outward_normal = face_normal;
        }
        rec.set_face_normal(r, outward_normal);

        if (has_uv){
            rec.u = w*uv0.x() + u*uv1.x() + v*uv2.x();
            rec.v = w*uv0.y() + u*uv1.y() + v*uv2.y();
        }else{
            // fallback barycentric
            rec.u = u;
            rec.v = v;
        }

        rec.mat = mat;

        return true;

    }

    bool bounding_box(aabb& output_box) const override {
        //minmax of vertices with padding so box isnt flat
        const double eps = 1e-4;

        vec3 small(
            std::min({v0.x(), v1.x(), v2.x()})-eps,
            std::min({v0.y(), v1.y(), v2.y()})-eps,
            std::min({v0.z(), v1.z(), v2.z()})-eps
        );

        vec3 big(
            std::max({v0.x(), v1.x(), v2.x()})+eps,
            std::max({v0.y(), v1.y(), v2.y()})+eps,
            std::max({v0.z(), v1.z(), v2.z()})+eps
        );

        output_box = aabb(small, big);
        return true;

    }
};