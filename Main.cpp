#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <string>
#include <iostream>
#include <fstream>
#include <map>

#include <ctime>

#include "Scene.h"

sf::Font font("media/Courier.ttf");

const uint16_t WIDTH = 108;
const uint16_t HEIGHT = 192;
const uint16_t BORDER_THICKNESS = 1;

std::map<BallColor, sf::Color> ball_colors = {
	{RED, sf::Color(255, 0, 0)},
	{GREEN, sf::Color(0, 255, 0)},
	{BLUE, sf::Color(0, 0, 255)},
	{WHITE, sf::Color(255, 255, 255)},
};

sf::Clock delta_clock;

int main(int argc, char** argv) {
	sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Game");

	float current_time_progress = 0.f;

	sf::CircleShape ball(5.f);
	
	sf::RectangleShape border({WIDTH - BORDER_THICKNESS*2, HEIGHT - BORDER_THICKNESS*2});
	border.setFillColor(sf::Color(0, 0, 0, 0));
	border.setOutlineColor({255, 255, 255});
	border.setOutlineThickness(BORDER_THICKNESS);
	border.setPosition({BORDER_THICKNESS, BORDER_THICKNESS});

	Scene* scene = new Scene(WIDTH, HEIGHT, BORDER_THICKNESS);
	scene->balls.push_back(new Ball(15.f, 120.f, 1.f, -1.f, 15.f, 0.5f, BLUE));
	scene->balls.push_back(new Ball(15.f, 40.f, 1.f, -1.f, 15.f, 0.5f, RED));
	scene->balls.push_back(new Ball(70.f, 40.f, 1.f, -1.f, 15.f, 0.5f, GREEN));
	scene->balls.push_back(new Ball(70.f, 120.f, 1.f, -1.f, 15.f, 0.5f, WHITE));

	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
				return 0;
			}
		}

		window.clear();
      	
		window.draw(border);
	   	for (Ball* this_ball : scene->balls) {
			ball.setPosition({this_ball->x, HEIGHT - this_ball->y});
			ball.setRadius(this_ball->radius);
			ball.setFillColor(ball_colors[this_ball->color]);	
			window.draw(ball);
		}
		sf::Time dt = delta_clock.restart();
		
		current_time_progress += dt.asSeconds();
		if (current_time_progress > 1.f/60.f) {
			scene->advanceScene();
			current_time_progress = 0.f;
		}

		window.display();
	}

	return 0;
}
