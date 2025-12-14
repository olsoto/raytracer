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
    std::vector<vec3> normals;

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
        else if (tag=="vn"){
            double x,y,z;
            ss >> x >> y >> z;
            normals.emplace_back(x,y,z);
        }
        else if (tag == "f"){
            // read all face vertices into arrays then fan triangulate
            struct face_idx { int vi; int ti; int ni; };
            std::vector<face_idx> face;

            std::string vert;
            while (ss >> vert) {
                // formats are v, v/vt, v//vn, v/vt/vn
                int v_i = 0, t_i = 0, n_i = 0;
                int slash1 = (int)vert.find('/');
                int slash2 = (slash1 == -1) ? -1 : (int)vert.find('/', slash1+1);

                if (slash1 == -1){
                    v_i = std::stoi(vert);
                    t_i = 0;
                    n_i = 0;
                }else{
                    v_i = std::stoi(vert.substr(0, slash1));

                    std::string tpart;
                    if (slash2 == -1){
                        // v/vt
                        tpart = vert.substr(slash1+1);
                    } else {
                        // v/vt/vn OR v//vn
                        tpart = vert.substr(slash1+1, slash2 - (slash1+1));
                    }
                    t_i = tpart.empty() ? 0 : std::stoi(tpart);

                    if (slash2 != -1){
                        std::string npart = vert.substr(slash2+1);
                        n_i = npart.empty() ? 0 : std::stoi(npart);
                    } else {
                        n_i = 0;
                    }
                }

                face.push_back({v_i, t_i, n_i});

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

                int ta = (a.ti!=0) ? obj_fix_index(a.ti, (int)texcoords.size()) : -1;
                int tb = (b.ti!=0) ? obj_fix_index(b.ti, (int)texcoords.size()) : -1;
                int tc = (c.ti!=0) ? obj_fix_index(c.ti, (int)texcoords.size()) : -1;

                int na = (a.ni!=0) ? obj_fix_index(a.ni, (int)normals.size()) : -1;
                int nb = (b.ni!=0) ? obj_fix_index(b.ni, (int)normals.size()) : -1;
                int nc = (c.ni!=0) ? obj_fix_index(c.ni, (int)normals.size()) : -1;

                bool has_uv = (ta>=0 && tb>=0 && tc>=0);
                bool has_vn = (na>=0 && nb>=0 && nc>=0);

                if (has_uv && has_vn){
                    out.add(std::make_shared<triangle>(
                        positions[ia], positions[ib], positions[ic],
                        texcoords[ta], texcoords[tb], texcoords[tc],
                        normals[na], normals[nb], normals[nc],
                        default_mat
                    ));

                    continue;
                }

                if (has_uv){
                     out.add(std::make_shared<triangle>(
                        positions[ia], positions[ib], positions[ic],
                        texcoords[ta], texcoords[tb], texcoords[tc],
                        default_mat
                    ));
                    continue;
                }

                if (has_vn){
                    out.add(std::make_shared<triangle>(
                        positions[ia], positions[ib], positions[ic],
                        normals[na], normals[nb], normals[nc],
                        default_mat
                    ));
                    continue;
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