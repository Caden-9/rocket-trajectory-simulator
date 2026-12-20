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

static float theta = 0.f, phi = 0.f, px, py, flip = 1.f,
      r, r_earth = 100.f, p = 200.f, e = 0.7f, origin_x = 960.f, origin_y = 540.f, transform_x, transform_y;
bool half_way = false;
CircleShape earth(r_earth);
Color path_color;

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
        
        //Clear window and path array and position earth
        window.clear(Color::Black);
        earth.setOrigin({r_earth, r_earth});
        earth.setPosition({origin_x, origin_y});
        earth.setFillColor(Color(37, 64, 82));
        path.clear();
        half_way = false;
        transform_x = cos(phi);

        //If crossed over planet, draw the other half of the ellipse first to switch the side that is hidden behind the planet
        if (phi >= 2.f * PI)
            phi = 0.f;
        if (0.5f < phi / (2.f * PI) < 1.f)
            flip = 1.f;
        else
            flip = -1.f;

        path_color = Color(219 - flip * 2, 134 - flip * 26, 91 - flip * 3);

        for (theta = 0.f; theta <= 2.f * PI; theta += 2.f * PI / 500.f) //for full rotation (2pi)
        {
            //Calculate position of next point on ellipse
            r = p / (1.f + e * cos(theta + PI + flip * PI / 2.f));
            px = origin_x + r * cos(theta + PI + flip * PI / 2.f) * transform_x;
            py = origin_y - r * sin(theta + PI + flip * PI / 2.f);
            path.append(Vertex{{px, py}, path_color});

            //Draw first half of path, then planet over top, then start new path for second half
            if ((theta > PI) && (half_way == false))
            {
                path_color = Color(219 + flip * 2, 134 + flip * 26, 91 + flip * 3);
                half_way = true;
                window.draw(path);
                window.draw(earth);
                path.clear();
                path.append(Vertex{{px, py}, path_color}); //remember final point of first half of path
            }
        }

        //Close ellipse path
        theta = 0.f;
        px = origin_x + r * cos(theta + PI + flip * PI / 2.f) * transform_x;
        py = origin_y - r * sin(theta + PI + flip * PI / 2.f);
        path.append(Vertex{{px, py}, Color(path_color)});

        //Draw second half of path and display
        window.draw(path);
        window.display();

        //Rotate about vertical axis a little more
        phi += 2.f * PI / 500.f;
    }
}