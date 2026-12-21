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

void find_path();
void find_ijk_axes();

static float r_earth = 100.f, origin_x = 960.f, origin_y = 540.f,                 // Constants

             p = 200.f, e = 0.7f,                                                 // Ellipse properties
             r[501], theta[501],
             i = 0.f, big_omega = 0.f, small_omega = 0.f,

             d1, d2, d3, phi,                                                     // Position
             pi[501], pj[501], pk[501],
             alpha = 0.f, beta = 0.f,
             rx, ry, gamma,
             px[501], py[501], pz[501],
             
             path_color_x = 221.f, path_color_y = 161.f, path_color_z = 94.f,     // Path color

             t = 0.f, r_apo;                                                      // Other

static int num_points;

CircleShape earth(r_earth);
static VertexArray path(PrimitiveType::LineStrip);


/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

void orbital_sim()
{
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

        //Find path
        find_path();

        //Clear and draw window
        earth.setOrigin({r_earth, r_earth});
        earth.setPosition({origin_x, origin_y});
        earth.setFillColor(Color(74, 127, 165, 150));
        
        window.clear(Color::Black);
        window.draw(earth);
        window.draw(path);
        window.display();

    }
}

void find_path()
{
    //Clear old path
    path.clear();

    //Test
        //small_omega = PI / 4.f;
        big_omega = PI / 2.f;
        i = PI /2.f;
        //alpha = 0.f;
        //beta = 0.f;
        //gamma = 0.f;

    //Find position of new ellipse and make path for screen
        for (int k = 0; k < 501; k++)
        {
            //Find r
            r[k] = p / (1.f + e * cos(theta[k]));

            //In between variables for r, theta, i, small_omega, big_omega --> i, j, k
            d1 = r[k] * sin(small_omega + theta[k]);
            d2 = r[k] * cos(small_omega + theta[k]);
            phi = atan(d1 * cos(i) / d2);
            d3 = d1 * cos(i) / sin(phi);

            //Position in i, j, k
            pi[k] = d3 * sin(big_omega + phi);
            pj[k] = d1 * sin(i);
            pk[k] = d3 * cos(big_omega + phi);

            //Position in x, y, z

                //Spin about x-axis
            rx = sqrt(pj[k] * pj[k] + pk[k] * pk[k]);
            gamma = abs(pj[k]) / pj[k] * acos(pk[k] / rx);
            px[k] = pi[k];
            py[k] = rx * sin(alpha + gamma);
            pz[k] = rx * cos(alpha + gamma);

                //Spin about y-axis
            ry = sqrt(px[k] * px[k] + pz[k] * pz[k]);
            gamma = abs(px[k]) / px[k] * acos(pz[k] / ry);
            px[k] = ry * sin (beta + gamma);
            py[k] = py[k];
            pz[k] = ry * cos(beta + gamma);

            //Center at origin
            px[k] += origin_x;
            py[k] += origin_y;

            //Add new point
            if ((sqrt((px[k] - origin_x) * (px[k] - origin_x) + (py[k] - origin_y) * (py[k] - origin_y)) < r_earth)
                && (pz[k] < 0.f)) //if behind earth
            {
                path.append(Vertex{{px[k], py[k]}, Color(0, 0, 0, 0)}); //Make point inside earth transparent
            }
            else
            {
                path.append(Vertex{{px[k], py[k]}, Color(path_color_x, path_color_y, path_color_z, 155.f + 100.f * pz[k] / (p / (1.f - e)))});
            }
        }

    //Test
        //i += 2.f * PI / 300.f;
        //big_omega += 2.f * PI / 300.f;
        //small_omega += 2.f * PI / 300.f;
        if (t <= 5.f)
        alpha += 2.f * PI / 900.f;
        else
        beta -= 2.f * PI / 900.f;
        //gamma += 2.f * PI / 900.f;
        t += dt;
        if (t > 10.f)
        t = 0.f;
}