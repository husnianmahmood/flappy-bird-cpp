#pragma once

struct Rect {
    float x;
    float y;
    float width;
    float height;
}; 


bool is_colliding(const Rect& rect1, const Rect& rect2); // ye function check karega ki do rectangles collide kar rahe hain ya nahi