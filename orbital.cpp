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
void position_path();

void draw_screen();

const int NUM_POINTS = 500;

static float r_earth = 50.f, origin_x = 960.f, origin_y = 540.f,                  // Constants

             p = 200.f, e = 0.7f,                                                 // Ellipse properties
             r, theta[NUM_POINTS + 1],
             i = 0.f, big_omega = 0.f, small_omega = 0.f,

             d1, d2, d3, phi,                                                     // Position
             px, py, pz,
             px_old[NUM_POINTS + 1], py_old[NUM_POINTS + 1], pz_old[NUM_POINTS + 1],
             
             path_color_x = 221.f, path_color_y = 161.f, path_color_z = 94.f,     // Path color

             t = 0.f, r_apo, axis_length = 100.f, urx, ury, theta_rotation;       // Other

static int mouse_x_old, mouse_y_old, dx_mouse = 0, dy_mouse = 0;

CircleShape earth(r_earth);
static VertexArray path(PrimitiveType::LineStrip), ijk_axes(PrimitiveType::LineStrip);
static Vector2i mouse_position;
bool new_path = true;


/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

void orbital_sim()
{
    //Create array for theta, 500 points from 0 to 2 pi with last point as 0
    for (int i = 1; i < (NUM_POINTS); i++)
        theta[i] = i * 2.f * PI / (NUM_POINTS + 1.f);
    theta[0] = theta[NUM_POINTS] = 2.f * PI; //make first value 2 pi which is effectively the same but avoids some errors and makes same as last point

    //Define earth
    earth.setOrigin({r_earth, r_earth});
    earth.setPosition({origin_x, origin_y});
    earth.setFillColor(Color(74, 127, 165, 150));

    //Set old mouse position to current to avoid large change in mouse position on startup
    mouse_position = Mouse::getPosition(window);
    mouse_x_old = mouse_position.x;
    mouse_y_old = mouse_position.y;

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
        if (new_path)//new path
        {
            find_path();
        }
        position_path();
        draw_screen();        
    }
}

void find_path()
{
    //Test
        //small_omega = PI / 4.f;
        big_omega = PI / 2.f;
        i = PI / 2.f;
        //alpha = 0.f;
        //beta = 0.f;
        //gamma = 0.f;

    //Find position of new ellipse and make path for screen
        for (int k = 0; k < (NUM_POINTS + 1); k++)
        {
            //Find r
            r = p / (1.f + e * cos(theta[k]));

            //In between variables for r, theta, i, small_omega, big_omega --> i, j, k
            d1 = r * sin(small_omega + theta[k]);
            d2 = r * cos(small_omega + theta[k]);
            phi = atan(d1 * cos(i) / d2);
            d3 = d1 * cos(i) / sin(phi);

            //Position before rotation
            px_old[k] = d3 * sin(big_omega + phi);
            py_old[k] = d1 * sin(i);
            pz_old[k] = d3 * cos(big_omega + phi);

            //Rotate to current orientation
            

            //Don't run again
            new_path = false;
        }

    //Test
        //i += 2.f * PI / 300.f;
        //big_omega += 2.f * PI / 300.f;
        //small_omega += 2.f * PI / 300.f;
        // if (t <= 5.f)
        // alpha += 2.f * PI / 900.f;
        // else
        // beta -= 2.f * PI / 900.f;
        // //gamma += 2.f * PI / 900.f;
        // t += dt;
        // if (t > 10.f)
        // t = 0.f;
}

void position_path()
{
    //Get mouse position
        mouse_position = Mouse::getPosition(window);
    
    //Clear old path
    path.clear();

    //Find total change in position of mouse
        //If mouse pressed and moved from last frame, find dx, dy of mouse once
        if ((Mouse::isButtonPressed(Mouse::Button::Left)) &&
            (((mouse_position.x - mouse_x_old) != 0) || ((mouse_position.y - mouse_y_old) != 0)))
        {
            dx_mouse = mouse_position.x - mouse_x_old;
            dy_mouse = mouse_y_old - mouse_position.y;
        }

        //If arrow keys are pressed, change dx and dy of mouse once
        if (Keyboard::isKeyPressed(Keyboard::Key::Left))
            dx_mouse -= 2;
        if (Keyboard::isKeyPressed(Keyboard::Key::Right))
            dx_mouse += 2;
        if (Keyboard::isKeyPressed(Keyboard::Key::Up))
            dy_mouse -= 2;
        if (Keyboard::isKeyPressed(Keyboard::Key::Down))
            dy_mouse += 2;

        //Find rotation values
    if ((dx_mouse == 0) && (dy_mouse == 0))
    {
        urx = ury = theta_rotation = 0.f;
    }
    else
    {
        //Normalize rotation matrix's eigenvector values
        urx = dy_mouse / sqrt(dx_mouse * dx_mouse + dy_mouse * dy_mouse);
        ury = dx_mouse / sqrt(dx_mouse * dx_mouse + dy_mouse * dy_mouse);
        
        //Calculate amount rotated
        theta_rotation = sqrt(dx_mouse * dx_mouse + dy_mouse * dy_mouse) * 2.f * PI / 1000.f;
    }

    //Rotate each point
    for (int k = 0; k < (NUM_POINTS + 1); k++)
    {
        //Find new x, y, z after rotation
        px = px_old[k] * (cos(theta_rotation) + urx * urx * (1 - cos(theta_rotation))) + 
             py_old[k] * (urx * ury * (1 - cos(theta_rotation))) +
             pz_old[k] * (ury * sin(theta_rotation));
        py = px_old[k] * (urx * ury * (1 - cos(theta_rotation))) + 
             py_old[k] * (cos(theta_rotation) + ury * ury * (1 - cos(theta_rotation))) +
             pz_old[k] * (-urx * sin(theta_rotation));
        pz = px_old[k] * (-ury * sin(theta_rotation)) +
             py_old[k] * (urx * sin(theta_rotation)) +
             pz_old[k] * (cos(theta_rotation));
        
        //Save old x, y, z values
        px_old[k] = px;
        py_old[k] = py;
        pz_old[k] = pz;

            //Create Path
        //Center at origin
        px += origin_x;
        py += origin_y;

        //Add new point
        if ((sqrt((px - origin_x) * (px - origin_x) + (py - origin_y) * (py - origin_y)) < r_earth)
            && (pz < 0.f)) //if behind earth
        {
            path.append(Vertex{{px, py}, Color(0, 0, 0, 0)}); //Make point inside earth transparent
        }
        else
        {
            path.append(Vertex{{px, py}, Color(path_color_x, path_color_y, path_color_z, 127.5f + 127.5f * pz / (p / (1.f - e)))});
        }
    }

    //Save old mouse position and set dx, dy of mouse back to 0
    mouse_x_old = mouse_position.x;
    mouse_y_old = mouse_position.y;
    dx_mouse = 0;
    dy_mouse = 0;

}

void draw_screen()
{
    //Clear and draw window        
        window.clear(Color::Black);
        window.draw(earth);
        window.draw(path);
        window.display();
}

void find_ijk_axes()
{
    ijk_axes.clear();
    ijk_axes.append(Vertex{{origin_x, origin_y}, Color::White});

}