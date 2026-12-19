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
    //Window
    window.setFramerateLimit(1/dt);

    //Text
    if (!roboto.openFromFile("Fonts/Roboto-Regular.ttf"))
    {
        std::cerr << "Failed to load font\n";
        return 1;
    }

    standard_text.setCharacterSize(TEXT_SIZE);
    heading_text.setCharacterSize(HEADING_SIZE);
    heading_text.setFillColor(UI_BLUE);
    seperator.setFillColor(UI_GREY);
    pm_seperator.setFillColor(UI_GREY);
    tick_numbers_text.setCharacterSize(20);

    //Axis positions
    x_axis.setPosition({origin_x - 5.f, 1080.f - origin_y});
    y_axis.setPosition({origin_x - 5.f, 1085.f - origin_y});

    //Arrow colors
    v_arrow[0].color = v_arrow[1].color = Color::Cyan;
    a_arrow[0].color = a_arrow[1].color = Color::Magenta;

    //Start simulator
    while(window.isOpen())
    {
        menu();
    }
    
    return 0;
}

void menu()
{
    while (const std::optional event = window.pollEvent()) //Look for events
    {

        if (event->getIf<Event::Closed>())
        {
            window.close();
        }

        if (const auto* mousePressed = event->getIf<Event::MouseButtonPressed>())
        {
            if (mousePressed->button == Mouse::Button::Left)
            {
                rocket_sim();
            }
        }
    }

    //Draw menu
    draw_menu_UI();
}

void draw_menu_UI()
{
    window.clear(Color::Black);
    rounded_box(20.f, 20.f, 1880.f, 1040.f, 20.f, 2.f, Color::Black, UI_GREY);
    window.display();
}