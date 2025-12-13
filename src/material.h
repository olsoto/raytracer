#pragma once
#include <memory>
#include "hittable.h"
#include "texture.h"
#include "common.h"



class material{
public:
    virtual ~material() = default;

    virtual bool scatter(
        const ray& r_in,
        const hit_record& rec,
        vec3& attenuation,
        ray& scattered
    ) const = 0;

    // this for emissive materials. default = black, no emission
    virtual vec3 emitted() const{
        return vec3(0,0,0);
    }

};

// random helpers (no longer needed bc of common.h)
// inline double random_double(){
//     return rand() / (RAND_MAX + 1.0);
// }

// inline double random_double(double min, double max){
//     return min + (max - min) * random_double();
// }

inline vec3 random_in_unit_sphere(){
    while (true){
        vec3 p(
            random_double(-1,1),
            random_double(-1,1),
            random_double(-1,1)
        );
        if (p.length_squared()>=1) continue;
        return p;
    }
}

inline vec3 random_unit_vector(){
    return unit_vector(random_in_unit_sphere());
}

inline vec3 reflect(const vec3& v, const vec3& n){
    return v - 2 * dot(v, n) * n;
}

inline vec3 refract(const vec3& uv, const vec3& n, double etai_over_etat){
    double cos_theta = fmin(dot(-uv, n), 1.0);
    vec3 r_out_perp = etai_over_etat * (uv + cos_theta * n);
    vec3 r_out_parallel = -std::sqrt(fabs(1.0 - r_out_perp.length_squared())) * n;
    return r_out_perp + r_out_parallel;
}

inline double schlick_reflectance(double cosine, double ref_idx){
    double r0 = (1 - ref_idx) / (1 + ref_idx);
    r0 = r0 * r0;
    return r0 + (1 - r0) * std::pow(1 - cosine, 5);
}

// lambertian diffuse
class lambertian : public material{
public:
    std::shared_ptr<texture> albedo;
    lambertian(const vec3& a) : albedo(std::make_shared<solid_color>(a)){}
    lambertian(std::shared_ptr<texture> a) : albedo(a){}

    bool scatter(
        const ray&,
        const hit_record& rec,
        vec3& attenuation,
        ray& scattered

    ) const override{
        vec3 scatter_dir = rec.normal + random_unit_vector();
        if (scatter_dir.length_squared()<1e-8)
            scatter_dir = rec.normal;

        scattered = ray(rec.p, scatter_dir);
        attenuation = albedo->value(rec.u, rec.v, rec.p);
        return true;
    }

};

// metal specular
class metal : public material{
public:
    vec3 albedo;
    double fuzz;

    metal(const vec3& a, double f) : albedo(a), fuzz(f < 1 ? f : 1) {}

    bool scatter(
        const ray& r_in,
        const hit_record& rec,
        vec3& attenuation,

        ray& scattered
    ) const override {
        vec3 reflected = reflect(unit_vector(r_in.direction()), rec.normal);
        scattered = ray(rec.p, reflected + fuzz * random_in_unit_sphere());
        attenuation = albedo;
        return (dot(scattered.direction(), rec.normal)>0);
    }

};

// dialectric, glass
class dielectric : public material{
public:
    double ir; // index  refraction

    dielectric(double index_of_refraction) : ir(index_of_refraction) {}

    bool scatter(
        const ray& r_in,
        const hit_record& rec,
        vec3& attenuation,
        ray& scattered
    ) const override {
        attenuation = vec3(1.0, 1.0, 1.0); // glass doesnt absorb
        double refraction_ratio = rec.front_face ? (1.0 / ir) : ir;

        vec3 unit_dir = unit_vector(r_in.direction());
        double cos_theta = fmin(dot(-unit_dir, rec.normal), 1.0);
        double sin_theta = std::sqrt(1.0 - cos_theta * cos_theta);

        bool cannot_refract = refraction_ratio * sin_theta > 1.0;
        vec3 direction;



        if (cannot_refract ||
            schlick_reflectance(cos_theta, refraction_ratio) > random_double()){
            direction = reflect(unit_dir, rec.normal);
        } else {
            direction = refract(unit_dir, rec.normal, refraction_ratio);
        }

        scattered = ray(rec.p, direction);
        return true;
    }
};

// emissive (diffuse area light or glowing object)
class diffuse_light : public material{
public:
    vec3 emit_color;

    diffuse_light(const vec3& c) : emit_color(c) {}

    bool scatter(
        const ray&,
        const hit_record&,
        vec3&,
        ray&
    ) const override {
        return false; // light doesnt scatter
    }

    vec3 emitted() const override {
        return emit_color;
    }


};

//isotropic material for volumes
class isotropic : public material{
public:
    isotropic(const vec3& c)
        : albedo(std::make_shared<solid_color>(c)){}

    isotropic(std::shared_ptr<texture> a)
        : albedo(a){}

    bool scatter(
        const ray& r_in,
        const hit_record& rec,
        vec3& attenuation,
        ray& scattered
    ) const override {
        scattered = ray(rec.p, random_in_unit_sphere(), r_in.time());
         attenuation = albedo->value(rec.u, rec.v, rec.p);
        return true;

    }


private:
    std::shared_ptr<texture> albedo;
};