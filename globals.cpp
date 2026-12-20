#include "globals.h"

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace sf;

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

//Path points for graph and vertex points for arrows
VertexArray path(PrimitiveType::LineStrip);
Vertex v_arrow[2], a_arrow[2];

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

    /*Variables*/

//Flight information
float dt = 1.f/60.f, t = 0.f, thrust_time = 1.5f,      //Time
      x = 0.f, y = 0.f,                                //Position
      vx = 0.f, vy = 0.f, v = 0.f,                     //Velocity
      vx_estimate = 0.f, vy_estimate = 0.f,            //Velocity estimates for drag
      v_estimate = 0.f,
      ax, ay, a,                                       //Acceleration
      force = 400, mass_rocket = 10, mass_fuel = 10,   //Rocket
      m0, m1, fuel_per_second,
      launch_angle = 80 * PI / 180;                    //Angle

//Constants used in calculations for after thrust time ends
float v_thrust_time_x, v_thrust_time_y,
      p_thrust_time_x, p_thrust_time_y;

//Drag
float a_drag_x, a_drag_y,
      v_drag_x, v_drag_y,
      p_drag_x, p_drag_y,
      rho = 1.225f, Cd = 0.4f, r = 0.05f, area;

//Variables for calculate_bounds function
float height_max, distance_max,
          velocity_scale_y, velocity_scale_x,
          time_peak, time_ground;

//Scale and graph
float origin_x = 110.f, origin_y = 86.f,
      pixels_per_meter,
      arrow_length_v, arrow_length_a,
      num_ticks_x, num_ticks_y;

bool in_air, end_thrust, drag_on = true, currently_typing = false;
int control_typing_state;

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

//Other

std::vector<int> scales = {1, 2, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95,
                           100, 150, 200, 250, 300, 350, 400, 450, 500, 550, 600, 650, 700, 750, 800, 850, 900, 950,
                           1000, 1500, 2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6500, 7000, 7500, 8000, 8500, 9000, 9500,
                           10000};
int num_scales;
Clock cursor_clock;

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

    /*Screen*/

//Window
RenderWindow window(VideoMode({1920, 1080}), "RTS", Style::Titlebar | Style::Close);

//Text
Font roboto;
Text standard_text(roboto);
Text heading_text(roboto);
Text tick_numbers_text(roboto);
std::string current_control_text;
std::string previous_control_text;
std::stringstream stf, srm, sfm, stt, sla;

//Graph
RectangleShape ticks({});
RectangleShape x_axis({X_AXIS_LENGTH + 5.f, 5.f});
RectangleShape y_axis({5.f, -Y_AXIS_LENGTH - 5.f});

//Rounded boxes function
RectangleShape box({});
CircleShape corner({});

//Other lines
RectangleShape seperator({740.f, 2.f});
RectangleShape pm_seperator({});
RectangleShape pm({});
RectangleShape text_cursor({});
RectangleShape drag_checkmark({});

//Bounds used for calculating where text should go
FloatRect bounds;
float y_for_control_boxes, height_for_control_boxes;

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

//Set other values
int globals()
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

    return 0;
}