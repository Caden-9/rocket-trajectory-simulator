/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

#include "globals.h"
#include "tools.h"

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
float theta = 0.f, phi = 0.f, squish, px, py, flip = 1.f;
bool half_way = false;

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

void orbital_sim()
{
    while (window.isOpen())
    {
        //Check events
        while(const std::optional event = window.pollEvent())
        {
            //Close with button or escape
            if (event->is<Event::Closed>()  || 
               (event->is<Event::KeyPressed>() && event->getIf<Event::KeyPressed>()->code == Keyboard::Key::Escape))
            {
                window.close();
            }
        }
        
        window.clear(Color::Black);
        CircleShape earth(200.f);
        earth.setOrigin({200.f, 200.f});
        earth.setPosition({960.f, 540.f});
        earth.setFillColor(Color(0x4A7FA5FF));
        squish = cos(phi);
            
        if (phi >= 2.f * PI)
            phi = 0.f;
        if (0.5f < phi / (2.f * PI) < 1.f)
            flip = 1.f;
        else
            flip = -1.f;

        for (theta = 0.f; theta < 2.f * PI; theta += 2.f * PI / 500.f)
        {
            px = 960.f + 300.f * cos(theta + PI + PI / 2.f * flip) * squish;
            py = 540.f + 300.f * sin(theta + PI + PI / 2.f * flip);
            path.append(Vertex{{px, py}, Color::White});
            theta += 2.f * PI / 500.f;

            if ((theta > PI) && (half_way == false))
            {
                half_way = true;
                window.draw(path);
                window.draw(earth);
                path.clear();
                path.append(Vertex{{px, py}, Color::White});
            }
        }

        path.append(Vertex{{960.f, 540.f - 300.f * flip}, Color::White});
        window.draw(path);
        window.display();

        path.clear();
        phi += 2.f * PI / 300.f;    
        half_way = false;    
    }
}