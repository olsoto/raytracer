#pragma once
#include <vector>
#include <memory>
#include "hittable.h"

class hittable_list : public hittable{
public:

    std::vector<std::shared_ptr<hittable>> objects;

    hittable_list() {}
    hittable_list(std::shared_ptr<hittable> object) { add(object); }

    void clear() { objects.clear(); }
    void add(std::shared_ptr<hittable> object) { objects.push_back(object); }

    bool hit(const ray& r, double t_min, double t_max, hit_record& rec) const override{
        hit_record temp;
        bool hit_anything = false; 
        double closest = t_max;

        for (const auto& obj : objects){
            if (obj->hit(r, t_min, closest, temp)){
                hit_anything = true;
                closest = temp.t;
                rec = temp;
                
            }
        }
        return hit_anything;
    }
};
