#include "GameObject.h"
    

GameObject::GameObject(float x, float y, float width, float height)
    : x(x), y(y), width(width), height(height) {}

GameObject::~GameObject() {}

float GameObject:: get_x() const {
    return x;
}

float GameObject:: get_y() const {
    return y;
}

float GameObject:: get_width() const {
    return width;
}

float GameObject:: get_height() const {
    return height;
}

void GameObject:: set_position(float new_x, float new_y){

    x = new_x;
    y = new_y;
}