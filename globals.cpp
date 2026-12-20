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

float dt = 1.f/60.f;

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
    
    return 0;
}