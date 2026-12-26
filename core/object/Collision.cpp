#include "Collision.h"
#include "Rect.h"

#include <vector>

bool check_collision(const Collidable& obj1, const Collidable& obj2)
{
    auto bounds1 = obj1.get_bounds();
    auto bounds2 = obj2.get_bounds();

    for (const auto& rect1 : bounds1)
    {
        for (const auto& rect2 : bounds2)
        {
            if (is_colliding(rect1, rect2))
            {
                return true;
            }
        }
    }

    return false;
}