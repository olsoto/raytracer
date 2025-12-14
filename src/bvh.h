#pragma once
#include <algorithm>
#include <cstdlib>
#include <memory>
#include <vector>
#include "hittable.h"
#include "hittable_list.h"
#include "aabb.h"
#include <iostream>

class bvh_node : public hittable{
public:
    bvh_node(){}

    //build BVH from hittable_list
    bvh_node(const hittable_list& list)
        : bvh_node(list.objects, 0, (int)list.objects.size()) {}

    //build BVH from a vector range
    bvh_node(const std::vector<std::shared_ptr<hittable>>& src_objects, int start, int end){
        auto objects = src_objects;
        build(objects, start, end);
    }

    bool hit(const ray& r, double t_min, double t_max, hit_record& rec) const override{
        if (!box.hit(r, t_min, t_max)) return false;

        bool hit_left = left->hit(r, t_min, t_max, rec);
        bool hit_right = right->hit(r, t_min, hit_left ? rec.t : t_max, rec);

        return hit_left || hit_right;

    }


    bool bounding_box(aabb& output_box) const override{
        output_box = box;
        return true;
    }

private:
    std::shared_ptr<hittable> left;
    std::shared_ptr<hittable> right;
    aabb box;

    void build(std::vector<std::shared_ptr<hittable>>& objects, int start, int end){
        int axis = std::rand()%3;
        auto comparator = (axis == 0) ? box_x_compare : (axis == 1) ? box_y_compare : box_z_compare;
        int object_span = end - start;

        if (object_span == 1){
            left = right = objects[start];
        }else if (object_span == 2){
            if (comparator(objects[start], objects[start+1])){
                left = objects[start];
                right = objects[start+1];
            }else{
                left = objects[start+1];
                right = objects[start];
            }
        }else{
            std::sort(objects.begin() + start, objects.begin()+end, comparator);

            int mid = start + object_span/2;
            left  = std::shared_ptr<hittable>(new bvh_node(objects, start, mid, true));
            right = std::shared_ptr<hittable>(new bvh_node(objects, mid, end, true));
        }

        aabb box_left, box_right;
        if (!left->bounding_box(box_left) || !right->bounding_box(box_right)) {
            //some primitive forgot to implement bounding_box()
            std::cerr << "bvh error: no bounding box in bvh_node constructor\n";
        }

        box = surrounding_box(box_left, box_right);
    }


    bvh_node(std::vector<std::shared_ptr<hittable>>& objects, int start, int end, bool){
        build(objects, start, end);
    }

    static bool box_compare(const std::shared_ptr<hittable>& a, const std::shared_ptr<hittable>& b, int axis){
        aabb box_a, box_b;
        if (!a->bounding_box(box_a) || !b->bounding_box(box_b)){
            //an object missing bounding_box()
            std::cerr << "bvh error: no bounding box in box_compare\n";
        }

        return box_a.min()[axis]<box_b.min()[axis];
    }

    static bool box_x_compare(const std::shared_ptr<hittable>& a, const std::shared_ptr<hittable>& b){
        return box_compare(a, b, 0);
    }

    static bool box_y_compare(const std::shared_ptr<hittable>& a, const std::shared_ptr<hittable>& b){
        return box_compare(a, b, 1);
    }

    static bool box_z_compare(const std::shared_ptr<hittable>& a, const std::shared_ptr<hittable>& b){
        return box_compare(a, b, 2);
    }

};
