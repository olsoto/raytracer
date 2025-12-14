#include <iostream>
#include <fstream>
#include <cstdlib>
#include <limits>
#include <thread>
#include <vector>
#include <atomic>
#include <mutex>
#include <chrono>

#include "vec3.h"
#include "ray.h"
#include "color.h"
#include "camera.h"
#include "hittable_list.h"
#include "sphere.h"
#include "material.h"
#include "triangle.h"
#include "texture.h"
#include "image_texture.h"
#include "bvh.h"
#include "obj_loader.h"
#include "moving_sphere.h"
#include "quad.h"
#include "noise_texture.h"
#include "constant_medium.h"
#include "transform.h"
#include "cubemap_texture.h"

// cube maps easy, in class notes
// parallel rendering easy
// dont do Gpu stuff


vec3 ray_color(const ray& r, const hittable& world, const cube_map& env, int depth){
    if (depth<=0) {
        return vec3(0,0,0); //no more bounces
    }

    hit_record rec;
    if (world.hit(r, 0.001, std::numeric_limits<double>::infinity(), rec)){
        vec3 emitted = rec.mat->emitted();

        vec3 attenuation;
        ray scattered;
        if (rec.mat->scatter(r, rec, attenuation, scattered)) {
            return emitted + attenuation * ray_color(scattered, world, env, depth - 1);
        } else {
            return emitted; // hit a light... no scattering
        }
    }

    // if (world.hit(r, 0.001, std::numeric_limits<double>::infinity(), rec)){
    //     return vec3(rec.u, rec.v, 0.0);
    // } // test gradient

    //sky bg
    // vec3 unit_dir = unit_vector(r.direction());
    // double t = 0.5*(unit_dir.y() + 1.0);
    // return (1.0 - t)*vec3(1.0,1.0,1.0) + t*vec3(0.5,0.7,1.0);
    // return vec3(0,0,0); //turning off sky to test light with dark sky

    //cube map env
    return env.sample(r.direction());
}


int main(){
    // image settings here
    const double aspect_ratio = 1.0; //16.0 / 9.0;
    const int image_width = 400;
    const int image_height = static_cast<int>(image_width / aspect_ratio);
    const int samples_per_pixel = 100;
    // BLUR
    double shutter_open = 0.0;
    double shutter_close = 1.0;

    hittable_list world;
    set_random_seed(42);

    //cube map
    cube_map env(
        "../assets/cubemaps/posx.ppm",
        "../assets/cubemaps/negx.ppm",
        "../assets/cubemaps/posy.ppm",
        "../assets/cubemaps/negy.ppm",
        "../assets/cubemaps/posz.ppm",
        "../assets/cubemaps/negz.ppm"
    );

    // auto rocks_tex = std::make_shared<image_texture>("../assets/textures/rocks.ppm");
    auto earth_tex = std::make_shared<image_texture>("../assets/textures/earthmap_P3.ppm");
    auto earth_mat = std::make_shared<lambertian>(earth_tex);

    // //bunny model w smooth shading test
    // //ground
    // auto ground_mat = std::make_shared<lambertian>(vec3(0.8, 0.8, 0.8));
    // world.add(std::make_shared<sphere>(vec3(0,-100.5,-1), 100.0, ground_mat));

    // //bunny mesh w shiny metal
    // hittable_list bunny_mesh;
    // auto bunny_mat = std::make_shared<lambertian>(vec3(0.5, 0.5, 0.5));
    // bool ok_bunny = load_obj_into_list("../assets/models/bunny.obj", bunny_mesh, bunny_mat);
    // std::cerr << "[BUNNY OBJ] ok=" << ok_bunny << " tris=" << bunny_mesh.objects.size() << "\n";
    // // build bvh for bunny
    // auto bunny_bvh = std::make_shared<bvh_node>(bunny_mesh);
    // world.add(std::make_shared<translate>(
    //     std::make_shared<rotate_y>(bunny_bvh,  0.0),
    //     vec3(-2.0, 0.0, -1.0)
    // ));

    // world.add(std::make_shared<translate>(
    //     std::make_shared<rotate_y>(bunny_bvh,  45.0),
    //     vec3( 0.0, 0.0, -1.0)
    // ));

    // world.add(std::make_shared<translate>(
    //     std::make_shared<rotate_y>(bunny_bvh,  90.0),
    //     vec3( 2.0, 0.0, -1.0)
    // ));
    // // end of bunny mesh

    // //quad light
    // auto light = std::make_shared<diffuse_light>(vec3(25,25,25));
    // world.add(std::make_shared<quad>(
    //     vec3(-1.0, 1.5, 0.5), vec3(2.0,0,0), vec3(0,0,2.0), light
    // ));

    // // volumes scene
    // auto boundary = std::make_shared<sphere>(vec3(0, 1, 0), 1.0, earth_mat);

    // // world.add(std::make_shared<constant_medium>(boundary, 0.05, vec3(0.8,0.8,0.8)));
    // // world.add(std::make_shared<constant_medium>(boundary, 0.8, vec3(0.8,0.8,0.8)));
    // // world.add(std::make_shared<constant_medium>(boundary, 2.0, vec3(0.8,0.8,0.8)));
    // world.add(std::make_shared<constant_medium>(boundary, 0.8, vec3(1.0, 0.2, 0.2)));
    // //end volumes scene

    // //perlin scene
    // auto pertext = std::make_shared<noise_texture>(8.0);
    // auto perlin_mat = std::make_shared<lambertian>(pertext);

    // world.add(std::make_shared<sphere>(vec3(0,-1000,0), 1000, perlin_mat));
    // world.add(std::make_shared<sphere>(vec3(0,2,0), 2, perlin_mat));
    // // end perlin scene

    // //ground
    // auto ground_mat = std::make_shared<lambertian>(vec3(0.8, 0.8, 0.8));
    // world.add(std::make_shared<sphere>(vec3(0,-100.5,-1), 100.0, ground_mat));

    // //QUAD SCENE
    // auto left_red     = std::make_shared<lambertian>(vec3(1.0, 0.2, 0.2));
    // auto back_green   = std::make_shared<lambertian>(vec3(0.2, 1.0, 0.2));
    // auto right_blue   = std::make_shared<lambertian>(vec3(0.2, 0.2, 1.0));
    // auto upper_orange = std::make_shared<lambertian>(vec3(1.0, 0.5, 0.0));
    // auto lower_teal   = std::make_shared<lambertian>(vec3(0.2, 0.8, 0.8));

    // world.add(std::make_shared<quad>(vec3(-3,-2, 5), vec3(0, 0,-4), vec3(0, 4, 0), left_red));
    // world.add(std::make_shared<quad>(vec3(-2,-2, 0), vec3(4, 0, 0), vec3(0, 4, 0), back_green));
    // world.add(std::make_shared<quad>(vec3( 3,-2, 1), vec3(0, 0, 4), vec3(0, 4, 0), right_blue));
    // world.add(std::make_shared<quad>(vec3(-2, 3, 1), vec3(4, 0, 0), vec3(0, 0, 4), upper_orange));
    // world.add(std::make_shared<quad>(vec3(-2,-3, 5), vec3(4, 0, 0), vec3(0, 0,-4), lower_teal));
    // //END QUAD SCENE

    // auto rocks_tex = std::make_shared<image_texture>("../assets/textures/rocks.ppm");
    // auto earth_tex = std::make_shared<image_texture>("../assets/textures/earthmap_P3.ppm");
    // auto earth_mat = std::make_shared<lambertian>(earth_tex);


    // // mesh loaded triangle
    // hittable_list mesh;
    // auto mesh_tex = std::make_shared<image_texture>("../assets/textures/bricks.ppm");
    // auto mesh_mat = std::make_shared<lambertian>(mesh_tex);
    // bool ok = load_obj_into_list("../assets/models/textured_quad.obj", mesh, mesh_mat);
    // std::cerr << "[OBJ] ok=" << ok << " tris=" << mesh.objects.size() << "\n";
    // for (auto& t : mesh.objects) {
    //     world.add(t);
    // }

    // //sphere 
    // world.add(std::make_shared<sphere>(vec3(-0.9, 0, -1.2), 0.5, earth_mat));

    // auto checker = std::make_shared<checker_texture>(
    //     std::make_shared<solid_color>(vec3(0.2, 0.3, 0.1)),
    //     std::make_shared<solid_color>(vec3(0.9, 0.9, 0.9))
    // );
    // auto ground_mat = std::make_shared<lambertian>(checker);
    // world.add(std::make_shared<sphere>(vec3(0,-100.5,-1), 100.0, ground_mat));

    // // textured triangle
    // auto tri_mat = std::make_shared<lambertian>(rocks_tex);

    // world.add(std::make_shared<triangle>(
    //     vec3(0.7, -0.2, -1.0),
    //     vec3( 1.3, -0.2, -1.0),
    //     vec3( 1.0, 0.5, -1.0),
    //     vec2(0.0, 0.0),   //uv for v0
    //     vec2(1.0, 0.0),   //uv for v1
    //     vec2(0.5, 1.0),   //uv for v2
    //     tri_mat
    // ));

    // // moving sphere
    // auto moving_mat = std::make_shared<lambertian>(std::make_shared<solid_color>(vec3(0.8, 0.1, 0.1)));

    // world.add(std::make_shared<moving_sphere>(
    //     vec3(-0.5, 1.0, -4.0), //start
    //     vec3(0.5, 1.0, -4.0), //end
    //     shutter_open, shutter_close,
    //     1.0,
    //     moving_mat
    // ));


    // triangle
    // auto tri_mat = std::make_shared<lambertian>(vec3(0.8, 0.1, 0.1));
    // world.add(std::make_shared<triangle>(
    //     vec3(-1.0, 0.0, -1.2),
    //     vec3( 1.0, 0.0, -1.2),
    //     vec3( 0.0, 1.0, -1.2),
    //     tri_mat
    // ));

    // // ground
    // auto ground_mat = std::make_shared<lambertian>(vec3(0.8, 0.8, 0.0));
    // world.add(std::make_shared<sphere>(vec3(0,-100.5,-1), 100.0, ground_mat));

    // // center diffuse
    // auto center_mat = std::make_shared<lambertian>(vec3(0.1, 0.2, 0.5));
    // world.add(std::make_shared<sphere>(vec3(0,0,-1), 0.5, center_mat));

    // // left glass
    // auto glass_mat = std::make_shared<dielectric>(1.5);
    // world.add(std::make_shared<sphere>(vec3(-1,0,-1), 0.5, glass_mat));
    // world.add(std::make_shared<sphere>(vec3(-1,0,-1), -0.45, glass_mat)); //makes hollow

    // // right metal
    // auto metal_mat = std::make_shared<metal>(vec3(0.8, 0.6, 0.2), 0.0);
    // world.add(std::make_shared<sphere>(vec3(1,0,-1), 0.5, metal_mat));

    // // emissive sun behind camera
    // auto light_mat = std::make_shared<diffuse_light>(vec3(4.0, 4.0, 4.0));
    // world.add(std::make_shared<sphere>(vec3(0,5,-3), 1.0, light_mat));

    // full emissive light (sun)
    // auto light_mat = std::make_shared<diffuse_light>(vec3(4.0, 4.0, 4.0));
    // world.add(std::make_shared<sphere>(vec3(0.0, 50.0, -50.0), 1.0, light_mat));


    // hittable_list light_mesh;
    // auto panel_light = std::make_shared<diffuse_light>(vec3(2.0, 2.0, 2.0));
    // bool ok2 = load_obj_into_list("../assets/models/light_panel.obj", light_mesh, panel_light);
    // std::cerr << "[LIGHT OBJ] ok=" << ok2 << " tris=" << light_mesh.objects.size() << "\n";
    // for (auto& t : light_mesh.objects) world.add(t);

    // //diffuse light quad
    // auto light = std::make_shared<diffuse_light>(vec3(8,8,8));
    // world.add(std::make_shared<quad>(
    //     vec3(-1, 2, 1), vec3(2,0,0), vec3(0,0,2), light
    // ));

    // bvh_node world_bvh(world);

    // old camera settings
    // vec3 lookfrom(0,0,0.5);
    // vec3 lookat(0,0,-1);
    // vec3 vup(0,1,0);
    // double vfov = 60.0;  // degrees
    // vec3 focus_point(0, 2, -8);
    // double focus_dist = (lookfrom-focus_point).length();
    // double defocus_angle = 0;
    
    // quads cam settings
    // vec3 lookfrom(0,0,9);
    // vec3 lookat(0,0,0);
    // vec3 vup(0,1,0);
    // double vfov = 80.0;

    // // perlin cam settings
    // vec3 lookfrom(13,2,3);
    // vec3 lookat(0,0,0);
    // vec3 vup(0,1,0);
    // double vfov = 20.0;

    // //bunny smooth test cam
    // vec3 lookfrom(0.0, 0.6, 6.0);
    // vec3 lookat(0.0, 0.6, 0.0);
    // vec3 vup(0,1,0);
    // double vfov = 25.0;

    //bunny transform test cam
    vec3 lookfrom(0.0, 0.8, 8.0);
    vec3 lookat(0.0, 0.6, 0.0);
    vec3 vup(0,1,0);
    double vfov = 45.0;

    double defocus_angle = 0.0;
    double focus_dist = (lookfrom - lookat).length();
    camera cam(lookfrom, lookat, vup, vfov, aspect_ratio, defocus_angle, focus_dist, shutter_open, shutter_close);
    // camera cam(lookfrom, lookat, vup, vfov, aspect_ratio);

    // open output file 
    std::ofstream out("image.ppm");
    if (!out){
        std::cerr << "Failed to open image.ppm for writing\n";
        return 1;
    }

    out << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    const int max_depth = 10;

    std::vector<vec3> framebuffer(image_width * image_height);

    //scheduler
    std::atomic<int> next_row{0};

    unsigned int thread_count = std::thread::hardware_concurrency();
    if (thread_count==0) thread_count = 4; //fallback
    // std::cerr << "using " << thread_count << " threads\n";

    auto worker = [&](unsigned int tid){
        // static std::mutex m; // used to test parallel threading
        // {
        //     std::lock_guard<std::mutex> lock(m);
        //     std::cerr << "Worker started: tid=" << tid << "\n";
        // }
        while (true){
            int row = next_row.fetch_add(1);
            if (row >= image_height) break;

            int j = image_height-1-row;

            for (int i = 0; i < image_width; ++i){
                vec3 pixel_color(0,0,0);
                for (int s=0; s<samples_per_pixel; ++s){
                    double u = (i+random_double()) / (image_width-1);
                    double v = (j+random_double()) / (image_height-1);
                    ray r = cam.get_ray(u, v);
                    pixel_color += ray_color(r, world, env, max_depth);
                }
                framebuffer[row*image_width + i] = pixel_color;
            }
        }
    };

    // auto t0 = std::chrono::high_resolution_clock::now();

    //launch threads
    std::vector<std::thread> threads;
    threads.reserve(thread_count);
    for (unsigned int t=0; t<thread_count; ++t) {
        threads.emplace_back(worker, t);
    }
    for (auto& th : threads) th.join();

    // auto t1 = std::chrono::high_resolution_clock::now();
    // std::chrono::duration<double> dt = t1-t0;
    // std::cerr << "render time (threads): " << dt.count() << " seconds\n";

    for (int row=0; row<image_height; ++row){
        for (int i=0; i<image_width; ++i){
            write_color(out, framebuffer[row*image_width + i], samples_per_pixel);
        }
    }



    return 0;
}
