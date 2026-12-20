#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>

#include <string>
#include <sstream>
#include <vector>

using namespace sf;

int globals();

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

//Constants
constexpr float GRAVITY = -9.81f, PI = 3.14159265f,

                X_AXIS_LENGTH = 1000.f, Y_AXIS_LENGTH = 950.f,

                TEXT_SIZE = 31.f, HEADING_SIZE = 35.f,

                X_TEXT = 1200.f,
                X_STATUS_NUMBERS = 1830.f,

                GAP_STATUS = 50.f,
                GAP_CONTROL = 60.f,
                GAP_OPTIONS = 60.f,

                Y_STATUS = 100.f,
                Y_CONTROLS = Y_STATUS + GAP_STATUS * 4 + TEXT_SIZE + 52.f,
                Y_OPTIONS = Y_CONTROLS + GAP_CONTROL * 5 + TEXT_SIZE + 60.f,
                Y_BOTTOM_BUTTONS = Y_OPTIONS + GAP_OPTIONS + TEXT_SIZE + 70.f;

const Color UI_GREY(120, 120, 120),
            UI_BLUE(105, 145, 215),
            PLUS_MINUS_GREY(20, 20, 20);

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

//Path points for graph and vertex points for arrows
extern VertexArray path;
extern Vertex v_arrow[2], a_arrow[2];

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

    /*Variables*/

//Flight information
extern float dt, t, thrust_time,       //Time
      x, y,                            //Position
      vx, vy, v,                       //Velocity
      vx_estimate, vy_estimate,        //Velocity estimates for drag
      v_estimate,
      ax, ay, a,                       //Acceleration
      force, mass_rocket, mass_fuel,   //Rocket
      m0, m1, fuel_per_second,
      launch_angle;                    //Angle

//Constants used in calculations for after thrust time ends
extern float v_thrust_time_x, v_thrust_time_y,
      p_thrust_time_x, p_thrust_time_y;

//Drag
extern float a_drag_x, a_drag_y,
      v_drag_x, v_drag_y,
      p_drag_x, p_drag_y,
      rho, Cd, r, area;

//Variables for calculate_bounds function
extern float height_max, distance_max,
          velocity_scale_y, velocity_scale_x,
          time_peak, time_ground;

//Scale and graph
extern float origin_x, origin_y,
      pixels_per_meter,
      arrow_length_v, arrow_length_a,
      num_ticks_x, num_ticks_y;

extern bool in_air, end_thrust, drag_on, currently_typing;
extern int control_typing_state;

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

//Other

extern std::vector<int> scales;
extern int num_scales;
extern Clock cursor_clock;

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

    /*Screen*/

//Window
extern RenderWindow window;

//Text
extern Font roboto;
extern Text standard_text;
extern Text heading_text;
extern Text tick_numbers_text;
extern std::string current_control_text;
extern std::string previous_control_text;
extern std::stringstream stf, srm, sfm, stt, sla;

//Graph
extern RectangleShape ticks;
extern RectangleShape x_axis;
extern RectangleShape y_axis;

//Rounded boxes function
extern RectangleShape box;
extern CircleShape corner;

//Other lines
extern RectangleShape seperator;
extern RectangleShape pm_seperator;
extern RectangleShape pm;
extern RectangleShape text_cursor;
extern RectangleShape drag_checkmark;

//Bounds used for calculating where text should go
extern FloatRect bounds;
extern float y_for_control_boxes, height_for_control_boxes;

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/
