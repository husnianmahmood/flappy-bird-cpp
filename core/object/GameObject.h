#pragma once //take ye file bas aik hi bar call ho aur iski definition sirf aik hi bar ho (class bar bar define na ho)

namespace sf { class RenderWindow; }

class GameObject {
    protected: //ye class sirf is class aur iske derived classes ke liye accessible ho 
        float x;
        float y;
        float width;
        float height;

    public:
        GameObject(float x, float y, float width, float height); // constructor jo x,y,width aur height ko initialize karega

        virtual ~GameObject(); // virtual destructor jo derived classes ke destructors ko call karega

        virtual void update(float delta_time) = 0; 
        // pure virtual function jo derived classes me implement karna hoga 
        // (iska kam speed aur position ko update karna hoga joh k time 
        // aur speed ke hisab se hoga aur position ko update karega tab tak jab tak game object active hai)
        virtual void draw(sf::RenderWindow& window) = 0; 
        // pure virtual function jo derived classes me implement karna hoga (iska kam game object ko draw karna hoga screen pe)

        float get_x() const;
        float get_y() const;
        float get_width() const;
        float get_height() const;
        void set_position(float new_x, float new_y);

};