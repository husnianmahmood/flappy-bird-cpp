#pragma once
#include <vector>
#include "Rect.h"




class Collidable {
    public:
        virtual ~Collidable() = default;
        virtual std::vector<Rect> get_bounds() const = 0;

};