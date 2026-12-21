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

static float d3_previous, r_apo, d1, d2, d3, alpha, px[501], py[501], pz[501], i = 0.f, big_omega = 0.f, small_omega = 0.f, theta[501], theta2 = 0.f, phi = 0.f, px2, py2, flip = 1.f,
      r[501], r2, r_earth = 50.f, p = 200.f, e = 0.7f, origin_x = 960.f, origin_y = 540.f, transform_x, transform_y;
bool half_way = false;
CircleShape earth(r_earth);
Color path_color;
static VertexArray path(PrimitiveType::LineStrip);


/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

void orbital_sim()
{
    while (!window.isOpen())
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

        for (theta2 = 0.f; theta2 <= 2.f * PI; theta2 += 2.f * PI / 500.f) //for full rotation (2pi)
        {
            //Calculate position of next point on ellipse
            r2 = p / (1.f + e * cos(theta2 + PI + flip * PI / 2.f));
            px2 = origin_x + r2 * cos(theta2 + PI + flip * PI / 2.f) * transform_x;
            py2 = origin_y - r2 * sin(theta2 + PI + flip * PI / 2.f);
            path.append(Vertex{{px2, py2}, path_color});

            //Draw first half of path, then planet over top, then start new path for second half
            if ((theta2 > PI) && (half_way == false))
            {
                path_color = Color(219 + flip * 2, 134 + flip * 26, 91 + flip * 3);
                half_way = true;
                window.draw(path);
                window.draw(earth);
                path.clear();
                path.append(Vertex{{px2, py2}, path_color}); //remember final point of first half of path
            }
        }

        //Close ellipse path
        theta2 = 0.f;
        px2 = origin_x + r2 * cos(theta2 + PI + flip * PI / 2.f) * transform_x;
        py2 = origin_y - r2 * sin(theta2 + PI + flip * PI / 2.f);
        path.append(Vertex{{px2, py2}, Color(path_color)});

        //Draw second half of path and display
        window.draw(path);
        window.display();

        //Rotate about vertical axis a little more
        phi += 2.f * PI / 500.f;
    }

    //Create array for theta, 500 points from 0 to 2 pi with last point as 0
    for (int i = 1; i < 501; i++)
        theta[i] = i * 2.f * PI / 500.f;
    theta[0] = 2.f * PI; //make first value 2 pi which is effectively the same but avoids some errors and makes same as last point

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

        //Define apopapsis
        r_apo = p / (1.f - e);

        //small_omega = PI / 4.f;
        //big_omega = PI / 4.f;
        i = PI / -4.f;

        //Clear window and reset path
        window.clear(Color::Black);
        path.clear();

        //Find position of new ellipse and make path for screen
        for (int k = 0; k < 501; k++)
        {
            //Calculate r
            r[k] = p / (1.f + e * cos(theta[k]));

            //Calculate in between variables
            d1 = r[k] * sin(small_omega + theta[k]);
            d2 = r[k] * cos(small_omega + theta[k]);
            alpha = atan(d1 * cos(i) / d2);
            d3 = d1 * cos(i) / sin(alpha);
            px[k] = origin_x + d3 * sin(big_omega + alpha);
            py[k] = origin_y + d1 * sin(i);
            pz[k] = d3 * cos(big_omega + alpha);
            path.append(Vertex{{px[k], py[k]}, Color(0, 255, 255, 127.5f + 127.5f * pz[k] / r_apo)});
        }

        //i += 2.f * PI / 300.f;
        big_omega += 2.f * PI / 300.f;
        //small_omega += 2.f * PI / 300.f;

        window.draw(path);
        window.display();

    }
}