#pragma once
#include <memory>
#include <algorithm>
#include <cmath>
#include "vec3.h"
#include "image_texture.h"


//cube faces are +X, -X, +Y, -Y, +Z, -Z
class cube_map{
public:
    cube_map() = default;
    cube_map(const std::string& posx,
             const std::string& negx,
             const std::string& posy,
             const std::string& negy,
             const std::string& posz,
             const std::string& negz)
    {
        faces[0] = std::make_shared<image_texture>(posx);
        faces[1] = std::make_shared<image_texture>(negx);
        faces[2] = std::make_shared<image_texture>(posy);
        faces[3] = std::make_shared<image_texture>(negy);
        faces[4] = std::make_shared<image_texture>(posz);
        faces[5] = std::make_shared<image_texture>(negz);
    }


    //sample by dir
    vec3 sample(const vec3& dir) const{
        vec3 d = unit_vector(dir);
        double ax = std::fabs(d.x());
        double ay = std::fabs(d.y());
        double az = std::fabs(d.z());
        int face = 0;
        double u = 0.0, v = 0.0;

        //choose major axis
        if (ax>=ay && ax>=az){
            if (d.x()>0){
                face = 0; //+X
                u = (-d.z() / ax + 1.0) * 0.5;
                v = (d.y() / ax + 1.0) * 0.5;
            }else{
                face = 1; //-X
                u = (d.z() / ax + 1.0) * 0.5;
                v = (d.y() / ax + 1.0) * 0.5;
            }
        }else if(ay>=ax && ay>=az){
            if (d.y()>0){
                face = 2; //+Y
                u = (d.x() / ay + 1.0) * 0.5;
                v = (-d.z() / ay + 1.0) * 0.5;
            }else{
                 face = 3; //-Y
                u = (d.x() / ay + 1.0) * 0.5;
                v = (d.z() / ay + 1.0) * 0.5;
            }
        }else{
            if (d.z()>0){
                face = 4; //+Z
                u = (d.x() / az + 1.0) * 0.5;
                v = (d.y() / az + 1.0) * 0.5;
            }else{
                face = 5; //-Z
                u = (-d.x() / az + 1.0) * 0.5;
                v = (d.y() / az + 1.0) * 0.5;
            }

        }

        //clamp j in case
        u = std::clamp(u, 0.0, 1.0);
        v = std::clamp(v, 0.0, 1.0);

        if  (!faces[face]) return vec3(0.0, 0.0, 0.0);
        return faces[face]->value(u, v, vec3(0,0,0));
    }


private:
    std::shared_ptr<image_texture> faces[6];
};