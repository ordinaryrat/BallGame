#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <string>
#include <iostream>
#include <fstream>
#include <map>

#include <ctime>

#include "Scene.h"

sf::Font font("media/Courier.ttf");

const uint16_t WIDTH = 108 * 10;
const uint16_t HEIGHT = 192 * 10;
const uint16_t BORDER_THICKNESS = 3;
const bool HEALTH = true;

const float d_t = 1.f/60.f;

const float first_wait_time = 2.f;
bool first_wait = true;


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
		output_string = std::to_string(number / 1e3) + " k";
	else if (number >= 1)
		output_string = std::to_string(number) + " ";
	else 
		output_string = std::to_string(number / 1e-3) + " m";
	
	uint8_t decimal_at = 0;
	for (uint8_t i = 0; i < output_string.size(); i++) {
		if (output_string[i] == '.') {
			decimal_at = i;
			break;
		}
	}

	while (output_string.size() > (uint8_t)(decimal_at + decimal_places + 1)) {
		if (output_string[decimal_at + decimal_places + 1] == ' ')
			break;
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
	
	sf::RectangleShape health_bar({10, 10});
	health_bar.setFillColor(sf::Color(0, 0, 0, 255));
	health_bar.setOutlineColor({255, 255, 255});
	health_bar.setOutlineThickness(3);
	
	sf::RectangleShape filled_in_health_bar({10, 10});
	
	sf::Text health_bar_amount(courier, "0", 18);
	health_bar_amount.setStyle(sf::Text::Bold);

	sf::Text total_energy_text(courier, "0", 20);

	std::vector<uint8_t>* red_gradient = (generateGradient(WIDTH - BORDER_THICKNESS * 2, 150, {255, 0, 0, 200}, {0, 0, 0, 0}));
	
	sf::Texture red_controlled_area_text({WIDTH - BORDER_THICKNESS * 2, 150});
	red_controlled_area_text.update(red_gradient->data());
	
	//sf::Sprite red_controlled_area(red_controlled_area_text);
	
	std::vector<uint8_t>* blue_gradient = (generateGradient(WIDTH - BORDER_THICKNESS * 2, 150, {0, 0, 0, 0}, {0, 0, 255, 200}));
	
	sf::Texture blue_controlled_area_text({WIDTH - BORDER_THICKNESS * 2, 150});
	blue_controlled_area_text.update(blue_gradient->data());

	//sf::Sprite blue_controlled_area(blue_controlled_area_text);

	Scene* scene = new Scene(WIDTH, HEIGHT, BORDER_THICKNESS, &crash_sound, true);
	
	std::srand(std::time({}));
	
	float radius = 100.f;
	float mass = radius*radius/100;
	uint8_t count = 2;
	float speed_factor = 1.f;
	for (uint8_t i = 0; i < count; i++) {
		scene->balls.push_back(new Ball(i, (i + 1.0) * (WIDTH)/(count + 1.0) - radius, radius * 2.f + 100.f, (i - (count - 1)/2.0) * 200.0/std::pow(mass, 0.3)  * speed_factor, 1000/std::pow(mass, 0.3) * speed_factor, radius, mass, DARK_GREEN, mass));
	}

	radius = 60.f;
	mass = radius*radius/100; 
	count = 6;
	speed_factor = 1.6f;
	for (uint8_t i = 0; i < count; i++) {
		scene->balls.push_back(new Ball(i + 100, (i + 1.0) * (WIDTH)/(count + 1.0) - radius, HEIGHT - BORDER_THICKNESS - 100.f, (i - (count - 1)/2.0) * 200.0/std::pow(mass, 0.3) * speed_factor, -1000/std::pow(mass, 0.3) * speed_factor, radius, mass, RED, mass));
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
			ball.setPosition({(float)this_ball->x, (float)(HEIGHT - this_ball->y)});
			ball.setRadius(this_ball->radius);
			/*if (this_ball->color == BLUE)
				ball.setFillColor({0, 0, (uint8_t)(105.5 + 50 * (this_ball->health))});	
			if (this_ball->color == RED)
				ball.setFillColor({(uint8_t)(105.5 + 50 * (this_ball->health)), 0, 0});	
			*/
			ball.setFillColor(ball_colors[this_ball->color]);
			window.draw(ball);

			if (HEALTH) {
				float health_bar_width = this_ball->radius*(1.5f);
				float health_bar_height = this_ball->radius*(0.3f);
				health_bar.setPosition({(float)this_ball->x + this_ball->radius - (health_bar_width*0.5f), (float)(HEIGHT - this_ball->y) + this_ball->radius - health_bar_height/2.f});	
				health_bar.setSize({health_bar_width, health_bar_height});
				window.draw(health_bar);
				
				health_bar_width *= ((float)this_ball->health/(float)this_ball->max_health);
				filled_in_health_bar.setPosition({(float)this_ball->x + this_ball->radius - (health_bar_width*0.5f), (float)(HEIGHT - this_ball->y) + this_ball->radius - health_bar_height/2.f});	
				filled_in_health_bar.setSize({health_bar_width, health_bar_height});
				filled_in_health_bar.setFillColor(ball_colors[this_ball->color]);
				window.draw(filled_in_health_bar);
				
				health_bar_amount.setCharacterSize(health_bar_height - 4);
				health_bar_amount.setString(formatNumber(this_ball->health, 1));
				sf::FloatRect temp_text_rect = health_bar_amount.getGlobalBounds();
				health_bar_amount.setPosition({(float)this_ball->x + this_ball->radius - (temp_text_rect.size.x*0.5f), (float)(HEIGHT - this_ball->y) + this_ball->radius - temp_text_rect.size.y});	
				
				//window.draw(health_bar_amount);
			}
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
		total_energy_text.setString("Total Kinetic Energy (1 pixel = 1 m): " + formatNumber(scene->total_energy, 1) + "J");
		window.draw(total_energy_text);
		
		//red_controlled_area.setPosition({BORDER_THICKNESS, BORDER_THICKNESS});
		//window.draw(red_controlled_area);
		
		//blue_controlled_area.setPosition({BORDER_THICKNESS, HEIGHT - BORDER_THICKNESS - 150});
		//window.draw(blue_controlled_area);

		window.display();
	}

	return 0;
}
