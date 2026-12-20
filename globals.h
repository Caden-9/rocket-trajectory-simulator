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

                TEXT_SIZE = 31.f, HEADING_SIZE = 35.f;

const Color UI_GREY(120, 120, 120),
            UI_BLUE(105, 145, 215),
            PLUS_MINUS_GREY(20, 20, 20);

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

//Path points for graph and vertex points for arrows
extern VertexArray path;
extern Vertex v_arrow[2], a_arrow[2];

/*--------------------------------------------------------------------------------------------------------------------------------------------------------------------*/

    /*Variables*/

extern float dt;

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
