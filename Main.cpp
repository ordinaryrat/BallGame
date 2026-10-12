#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <string>
#include <iostream>
#include <fstream>
#include <map>

#include <ctime>

#include "Scene.h"

sf::Font font("media/Courier.ttf");

const uint16_t WIDTH = 108 * 5;
const uint16_t HEIGHT = 192 * 5;
const uint16_t BORDER_THICKNESS = 1;

std::map<BallColor, sf::Color> ball_colors = {
	{RED, sf::Color(255, 0, 0)},
	{GREEN, sf::Color(0, 255, 0)},
	{BLUE, sf::Color(0, 0, 255)},
	{PURPLE, sf::Color(255, 0, 255)},
	{ORANGE, sf::Color(255, 125, 0)},
	{YELLOW, sf::Color(255, 255, 0)},
	{WHITE, sf::Color(255, 255, 255)},
};

sf::SoundBuffer crash_sound_buffer("media/select.wav");

sf::Sound crash_sound(crash_sound_buffer);

sf::Clock delta_clock;

float d_t = 1.f/60.f;

int main(int argc, char** argv) {
	sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Game");

	float current_time_progress = 0.f;

	sf::CircleShape ball(5.f);
	
	sf::RectangleShape border({WIDTH - BORDER_THICKNESS*2, HEIGHT - BORDER_THICKNESS*2});
	border.setFillColor(sf::Color(0, 0, 0, 0));
	border.setOutlineColor({255, 255, 255});
	border.setOutlineThickness(BORDER_THICKNESS);
	border.setPosition({BORDER_THICKNESS, BORDER_THICKNESS});

	Scene* scene = new Scene(WIDTH, HEIGHT, BORDER_THICKNESS, &crash_sound);

	for (uint16_t i = 0; i < 4; i++) {
		for (uint16_t t = 0; t < 20; t++) {
			BallColor ball_color = RED;
			if (i % 2 == 0)
				ball_color = BLUE;
			scene->balls.push_back(new Ball(i * 100 + t, 
				90.f * (i + 1), 
				90.f * (t + 1), 150.f, -150.0f, 15.f, 0.5f, ball_color));
		}
	} 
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
			if (!this_ball->display)
				continue;
			ball.setPosition({this_ball->x, HEIGHT - this_ball->y});
			ball.setRadius(this_ball->radius);
			if (this_ball->color == BLUE)
				ball.setFillColor({(uint8_t)(25 * (10 - this_ball->health)), 0, 255});	
			if (this_ball->color == RED)
				ball.setFillColor({255, 0, (uint8_t)(25 * (10 - this_ball->health))});	
			window.draw(ball);
		}
		sf::Time dt = delta_clock.restart();
		
		current_time_progress += dt.asSeconds();
		if (current_time_progress > d_t) {
			scene->advanceScene(current_time_progress);
			current_time_progress = 0.f;
		}

		window.display();
	}

	return 0;
}

// Check why object stays stuck on the wall
