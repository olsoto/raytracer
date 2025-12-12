#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <memory>
#include <iostream>
#include "vec3.h"
#include "vec2.h"
#include "triangle.h"
#include "hittable_list.h"
#include "material.h"

struct obj_mesh{
    hittable_list tris;
};

inline int obj_fix_index(int idx, int n){
    if (idx>0) return idx-1;
    if (idx<0) return n+idx;
    return -1;
}

inline bool load_obj_into_list(
    const std::string& filename,
    hittable_list& out,
    const std::shared_ptr<material>& default_mat
){
    std::ifstream in(filename);
    if (!in){
        std::cerr << "obj load failed: " << filename << "\n";
        return false;
    }

    std::vector<vec3> positions;
    std::vector<vec2> texcoords;

    std::string line;
    while (std::getline(in, line)){
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        std::string tag;
        ss >> tag;

        if (tag=="v"){
            double x,y,z;
            ss >> x >> y >> z;
            positions.emplace_back(x,y,z);
        }
        else if (tag=="vt"){
            double u,v;
            ss >> u >> v;
            texcoords.emplace_back(u,v);
        }
        else if (tag == "f"){
            // read all face vertices into arrays then fan triangulate
            struct face_idx { int vi; int ti; };
            std::vector<face_idx> face;

            std::string vert;
            while (ss >> vert) {
                // formats are v, v/vt, v//vn, v/vt/vn
                int v_i = 0, t_i = 0;
                int slash1 = (int)vert.find('/');
                int slash2 = (slash1 == -1) ? -1 : (int)vert.find('/', slash1+1);

                if (slash1 == -1){
                    v_i = std::stoi(vert);
                    t_i = 0;
                }else{
                    v_i = std::stoi(vert.substr(0, slash1));
                    if(slash2 == slash1+1){
                        // v//vn (no vt)
                        t_i = 0;
                    }else{
                        // v/vt or v/vt/vn
                        std::string tpart = (slash2 == -1)
                            ? vert.substr(slash1+1)
                            : vert.substr(slash1+1, slash2 - (slash1+1));
                        t_i = tpart.empty() ? 0 : std::stoi(tpart);
                    }
                }

                face.push_back({v_i, t_i});

            }

            if (face.size()<3) continue;

            // fan triangulation (0, i, i+1)
            for (size_t i = 1; i + 1 < face.size(); i++){
                auto a = face[0];
                auto b = face[i];
                auto c = face[i+1];

                int ia = obj_fix_index(a.vi, (int)positions.size());
                int ib = obj_fix_index(b.vi, (int)positions.size());
                int ic = obj_fix_index(c.vi, (int)positions.size());
                if (ia < 0 || ib < 0 || ic < 0) continue;

                bool has_uv = (a.ti != 0 && b.ti != 0 && c.ti != 0 && !texcoords.empty());
                if (has_uv){
                    int ta = obj_fix_index(a.ti, (int)texcoords.size());
                    int tb = obj_fix_index(b.ti, (int)texcoords.size());
                    int tc = obj_fix_index(c.ti, (int)texcoords.size());
                    if (ta < 0 || tb < 0 || tc < 0) has_uv = false;

                    if (has_uv){
                        out.add(std::make_shared<triangle>(
                            positions[ia], positions[ib], positions[ic],
                            texcoords[ta], texcoords[tb], texcoords[tc],
                            default_mat
                        ));
                        continue;

                    }
                }
                // no uvs
                out.add(std::make_shared<triangle>(
                    positions[ia], positions[ib], positions[ic],
                    default_mat
                ));


            }
        }
    }

    return true;
}