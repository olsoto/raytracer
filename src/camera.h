#pragma once
#include "vec3.h"
#include "ray.h"
#include <cmath>
#include "common.h"

class camera{
public:
    camera(
        vec3 lookfrom,
        vec3 lookat,
        vec3 vup,
        double vfov,
        double aspect_ratio,
        double defocus_angle = 0.0, //degrees, 0 is pinhole
        double focus_dist = 1.0, //distance to focus plane
        double time0 = 0.0, //shutter open
        double time1 = 1.0 //shutter closed
    ){
        shutter_open = time0;
        shutter_close = time1;
        double theta = degrees_to_radians(vfov);
        double h = std::tan(theta/2);
        double viewport_height = 2.0*h*focus_dist;
        double viewport_width = aspect_ratio*viewport_height;

        w = unit_vector(lookfrom-lookat);
        u = unit_vector(cross(vup, w));
        v = cross(w, u);

        origin = lookfrom;
        horizontal = viewport_width * u;
        vertical   = viewport_height * v;
        lower_left_corner = origin - horizontal/2 - vertical/2 - focus_dist*w;

        // lens defocus setup
        double defocus_radius = focus_dist*std::tan(degrees_to_radians(defocus_angle/2));
        defocus_disk_u = u*defocus_radius;
        defocus_disk_v = v*defocus_radius;
        use_defocus = (defocus_angle>0);
    }

    ray get_ray(double s, double t) const{
        vec3 pixel = lower_left_corner + s*horizontal + t*vertical;
        vec3 offset(0,0,0);
        if (use_defocus){
            vec3 p = random_in_unit_disk();
            offset = p.x()*defocus_disk_u + p.y()*defocus_disk_v;
        }

        vec3 ray_origin = origin+offset;
        vec3 ray_dir = pixel-ray_origin;
        double time = random_double(shutter_open, shutter_close);
        return ray(ray_origin, ray_dir, time);
    }

private:
    vec3 origin;
    vec3 lower_left_corner;
    vec3 horizontal;
    vec3 vertical;
    vec3 u, v, w;
    bool use_defocus;
    vec3 defocus_disk_u;
    vec3 defocus_disk_v;
    double shutter_open;
    double shutter_close;
};
