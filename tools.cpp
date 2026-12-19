#include "globals.h"

#include <iostream>
#include <cmath>
#include <sstream>
#include <iomanip>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
using namespace sf;

//Useful functions
void rounded_box(float x_box, float y_box, float b_width, float b_height, float r_box, float thickness, const Color& middle, const Color& border)
{
        //Outline
    //Boxes
    box.setOutlineThickness(thickness);
    box.setOutlineColor(border);

    box.setSize({b_width - 2.f * r_box, b_height});
    box.setPosition({x_box + r_box, y_box});
    window.draw(box);

    box.setSize({b_width, b_height - 2.f * r_box});
    box.setPosition({x_box, y_box + r_box});
    window.draw(box);    
    
    //Corners
    corner.setOutlineThickness(thickness);
    corner.setOutlineColor(border);
    corner.setRadius(r_box);

    corner.setPosition({x_box, y_box});
    window.draw(corner);
    corner.setPosition({x_box + b_width - 2.f * r_box, y_box});
    window.draw(corner);
    corner.setPosition({x_box, y_box + b_height - 2.f * r_box});
    window.draw(corner);
    corner.setPosition({x_box + b_width - 2.f * r_box, y_box + b_height - 2.f * r_box});
    window.draw(corner);

        //Middle
    //Boxes
    box.setOutlineColor(Color::Transparent);
    box.setFillColor(middle);

    box.setSize({b_width - 2.f * r_box, b_height});
    box.setPosition({x_box + r_box, y_box});
    window.draw(box);

    box.setSize({b_width, b_height - 2.f * r_box});
    box.setPosition({x_box, y_box + r_box});
    window.draw(box);    

    //Corners
    corner.setOutlineColor(Color::Transparent);
    corner.setRadius(r_box);
    corner.setFillColor(middle);

    corner.setPosition({x_box, y_box});
    window.draw(corner);
    corner.setPosition({x_box + b_width - 2.f * r_box, y_box});
    window.draw(corner);
    corner.setPosition({x_box, y_box + b_height - 2.f * r_box});
    window.draw(corner);
    corner.setPosition({x_box + b_width - 2.f * r_box, y_box + b_height - 2.f * r_box});
    window.draw(corner);
}