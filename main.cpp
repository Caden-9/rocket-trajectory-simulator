/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
#include "globals.h"
#include "tools.h"

#include "rocket.h"
#include "orbital.h"

#include <iostream>
#include <cmath>
#include <sstream>
#include <iomanip>

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
using namespace sf;

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

    /*Functions*/

void menu();
void draw_menu_UI();

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

int main()
{
    //Run startup
    globals();
    
    //Run simulator
    while(window.isOpen())
    {
        menu();
    }
    
    return 0;
}

void menu()
{
    //Draw menu
    draw_menu_UI();

    //Check events
    while (const std::optional event = window.pollEvent()) //Look for events
    {

        if (event->getIf<Event::Closed>()) //Close
        {
            window.close();
        }

        if (const auto* mouseClick = event->getIf<Event::MouseButtonPressed>()) //Mouse
        {
            if (mouseClick->button == Mouse::Button::Left)
            {
                if (mouseClick->position.x < 960.f)
                {
                    rocket_sim();
                }
                else
                {
                    orbital_sim();
                }
            }
        }
    }
}

void draw_menu_UI()
{
    window.clear(Color::Black);
    rounded_box(20.f, 20.f, 1880.f, 1040.f, 20.f, 2.f, Color::Black, UI_GREY);
    RectangleShape menu_middle({2.f, 1040.f});
    menu_middle.setPosition({959.f, 20.f});
    menu_middle.setFillColor(UI_GREY);
    window.draw(menu_middle);
    window.display();
}