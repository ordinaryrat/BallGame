#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <string>
#include <iostream>
#include <fstream>
#include <map>

#include <ctime>

#include "Scene.h"

sf::Font font("media/Courier.ttf");

const uint16_t WIDTH = 192 * 10;
const uint16_t HEIGHT = 108 * 10;
const uint16_t BORDER_THICKNESS = 3;

std::map<BallColor, sf::Color> ball_colors = {
	{RED, sf::Color(255, 0, 0)},
	{GREEN, sf::Color(0, 255, 0)},
	{BLUE, sf::Color(0, 0, 255)},
	{PURPLE, sf::Color(255, 0, 255)},
	{ORANGE, sf::Color(255, 125, 0)},
	{YELLOW, sf::Color(255, 255, 0)},
	{WHITE, sf::Color(255, 255, 255)},
	{PINK, sf::Color(255, 100, 235)},
	{DARK_GREEN, sf::Color(0, 155, 0)},
};


// This sound comes from https://freesound.org/people/Vogyik/sounds/874623/. 
sf::SoundBuffer crash_sound_buffer("media/crash.wav");

sf::Sound crash_sound(crash_sound_buffer);

sf::Font courier("media/Courier.ttf");

sf::Clock delta_clock;

float d_t = 1.f/60.f;

float first_wait_time = 3.f;
bool first_wait = true;

std::vector<uint8_t>* generateGradient(uint16_t width, uint16_t height, sf::Color color_1, sf::Color color_2) {
	std::vector<uint8_t>* output = new std::vector<uint8_t>(width * height * 4);
	for (uint16_t y = 0; y < height; y++) {
		for (uint16_t x = 0; x < width; x++) {
			uint32_t pixel = (x + y * width) * 4;
			float percentile = ((float)y/(float)height);
			(*output)[pixel + 0] = (uint8_t)((percentile * color_2.r + (1.f - percentile) * color_1.r));
			(*output)[pixel + 1] = (uint8_t)((percentile * color_2.g + (1.f - percentile) * color_1.g));
			(*output)[pixel + 2] = (uint8_t)((percentile * color_2.b + (1.f - percentile) * color_1.b));
			(*output)[pixel + 3] = (uint8_t)((percentile * color_2.a + (1.f - percentile) * color_1.a));
		}
	}

	return output;
}

std::string formatNumber(float number, uint8_t decimal_places = 3) {
	uint16_t power = 1;
	for (uint8_t i = 0; i < decimal_places; i++) {
		power *= 10;
	}
	number = std::round(number * power)/power;
	
	std::string output_string;

	if (number >= 1e9)
		output_string = std::to_string(number / 1e9) + " G";
	else if (number >= 1e6)
		output_string = std::to_string(number / 1e6) + " M";
	else if (number >= 1e3)
		output_string = std::to_string(number / 1e3) + " K";
	else if (number >= 1)
		output_string = std::to_string(number / 1e3) + " ";
	else if (number >= 1e-3)
		output_string = std::to_string(number / 1e-3) + " m";
	else 
		output_string = std::to_string(number / 1e-6) + " mu";
	
	uint8_t decimal_at = 0;
	for (uint8_t i = 0; i < output_string.size(); i++) {
		if (output_string[i] == '.') {
			decimal_at = i;
			break;
		}
	}

	while (output_string.size() > (uint8_t)(decimal_at + decimal_places + 1)) {
		output_string.erase(output_string.begin() + decimal_at + decimal_places + 1);
	}
	
	return output_string;
}

int rand(int low, int high) {
	return ((std::rand() + 1) % (high - low)) + low;
}

int main(int argc, char** argv) {
	sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Game");

	float current_time_progress = 0.f;

	sf::CircleShape ball(5.f);
	
	sf::RectangleShape border({WIDTH - BORDER_THICKNESS*2, HEIGHT - BORDER_THICKNESS*2});
	border.setFillColor(sf::Color(0, 0, 0, 0));
	border.setOutlineColor({255, 255, 255});
	border.setOutlineThickness(BORDER_THICKNESS);
	border.setPosition({BORDER_THICKNESS, BORDER_THICKNESS});
	
	sf::Text total_energy_text(courier, "0", 20);

	std::vector<uint8_t>* red_gradient = (generateGradient(WIDTH - BORDER_THICKNESS * 2, 150, {255, 0, 0, 200}, {0, 0, 0, 0}));
	
	sf::Texture red_controlled_area_text({WIDTH - BORDER_THICKNESS * 2, 150});
	red_controlled_area_text.update(red_gradient->data());
	
	//sf::Sprite red_controlled_area(red_controlled_area_text);
	
	std::vector<uint8_t>* blue_gradient = (generateGradient(WIDTH - BORDER_THICKNESS * 2, 150, {0, 0, 0, 0}, {0, 0, 255, 200}));
	
	sf::Texture blue_controlled_area_text({WIDTH - BORDER_THICKNESS * 2, 150});
	blue_controlled_area_text.update(blue_gradient->data());

	//sf::Sprite blue_controlled_area(blue_controlled_area_text);

	Scene* scene = new Scene(WIDTH, HEIGHT, BORDER_THICKNESS, &crash_sound);
	
	std::srand(std::time({}));
	for (uint8_t x = 0; x < 12; x++) {
		for (uint8_t y = 0; y < 10; y++) {
			int max_speed = 1000;
			scene->balls.push_back(new Ball(x + y * 12, 15.f + x * 40, 35.f + y * 40, rand(-max_speed, max_speed)/100.f, rand(-max_speed, max_speed)/100.f, 5.f, 25.f, WHITE));
		}
	}
	for (uint8_t x = 0; x < 8; x++) {
		for (uint8_t y = 0; y < 6; y++) {
			int max_speed = 800;
			scene->balls.push_back(new Ball(100 + x + y * 8, 600.f + x * 60, 50.f + y * 60, rand(-max_speed, max_speed)/100.f, rand(-max_speed, max_speed)/100.f, 10.f, 100.f, YELLOW));
		}
	}
	for (uint8_t x = 0; x < 6; x++) {
		for (uint8_t y = 0; y < 4; y++) {
			int max_speed = 600;
			scene->balls.push_back(new Ball(200 + x + y * 6, 1200.f + x * 90, 50.f + y * 90, rand(-max_speed, max_speed)/100.f, rand(-max_speed, max_speed)/100.f, 15.f, 225.f, RED));
		}
	}
	
	for (uint8_t x = 0; x < 4; x++) {
		for (uint8_t y = 0; y < 2; y++) {
			int max_speed = 400;
			scene->balls.push_back(new Ball(300 + x + y * 4, 1200.f + x * 120, 550.f + y * 120, rand(-max_speed, max_speed)/100.f, rand(-max_speed, max_speed)/100.f, 30.f, 900.f, BLUE));
		}
	}
	
	for (uint8_t x = 0; x < 2; x++) {
		for (uint8_t y = 0; y < 2; y++) {
			int max_speed = 200;
			scene->balls.push_back(new Ball(400 + x + y * 4, 600.f + x * 180, 550.f + y * 180, rand(-max_speed, max_speed)/100.f, rand(-max_speed, max_speed)/100.f, 50.f, 2500.f, PURPLE));
		}
	}
	
	int max_speed = 50;
	scene->balls.push_back(new Ball(500, 65.f, 650.f, rand(-max_speed, max_speed)/100.f, rand(-max_speed, max_speed)/100.f, 100.f, 10000.f, DARK_GREEN));
	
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
			/*if (this_ball->color == BLUE)
				ball.setFillColor({0, 0, (uint8_t)(105.5 + 50 * (this_ball->health))});	
			if (this_ball->color == RED)
				ball.setFillColor({(uint8_t)(105.5 + 50 * (this_ball->health)), 0, 0});	
			*/
			ball.setFillColor(ball_colors[this_ball->color]);
			window.draw(ball);
		}
		sf::Time dt = delta_clock.restart();
		
		current_time_progress += dt.asSeconds();
		if (first_wait) {
			if (current_time_progress > first_wait_time) {
				first_wait = false;
				current_time_progress = 0.f;
			}
		} else {
			if (current_time_progress > d_t) {
				scene->advanceScene(current_time_progress);
				current_time_progress = 0.f;
			}
		}
		
		total_energy_text.setPosition({10, HEIGHT - 30});
		total_energy_text.setString("Total Kinetic Energy (1 pixel = 1 mm): " + formatNumber(scene->total_energy) + "J");
		window.draw(total_energy_text);
		
		//red_controlled_area.setPosition({BORDER_THICKNESS, BORDER_THICKNESS});
		//window.draw(red_controlled_area);
		
		//blue_controlled_area.setPosition({BORDER_THICKNESS, HEIGHT - BORDER_THICKNESS - 150});
		//window.draw(blue_controlled_area);

		window.display();
	}

	return 0;
}
