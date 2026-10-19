#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <string>
#include <iostream>
#include <fstream>
#include <map>

#include <ctime>

#include <unistd.h>

#include "Scene.h"

float max(float num1, float num2) {
	if (num1 > num2)
		return num1;
	else
		return num2;
}
float min(float num1, float num2) {
	if (num1 < num2)
		return num1;
	else
		return num2;
}

// --- CONFIGURATION ---

void getBallValues(BallColor ball_color, float* ball_radius, float* ball_speed_factor, float* ball_mass, float* ball_health) {
	switch (ball_color) {
		case RED: 
			*ball_radius = 50.f;	
			*ball_speed_factor = 0.7f;	
			break;
		case PINK: 
			*ball_radius = 55.f;	
			*ball_speed_factor = 1.7f;	
			break;
		case BLUE: 
			*ball_radius = 35.f;	
			*ball_speed_factor = 1.f;	
			break;
		case GREEN: 
			*ball_radius = 75.f;	
			*ball_speed_factor = 0.3f;	
			break;
		case YELLOW: 
			*ball_radius = 30.f;	
			*ball_speed_factor = 1.3f;	
			break;
		case DARK_GREEN: 
			*ball_radius = 135.f;	
			*ball_speed_factor = 0.1f;	
			break;
		case ORANGE: 
			*ball_radius = 110.f;	
			*ball_speed_factor = 0.6f;	
			break;
	}

	*(ball_mass) = *(ball_radius)*(*ball_radius)/100;
	uint8_t s = 0;
	
	while (true) {
		float val = min(*ball_mass - (30.f * s), 30);
		if (val < 0) {
			break;
		}
		std::cout << "Ball" << std::endl;
		std::cout << val << std::endl;
		std::cout << *ball_health << std::endl;
		*ball_health += val * (14 - s*2.f);
		s++;
	}
}

/* Normal Amounts:
 * RED: 5
 * PINK: 3 
 * BLUE: 10 
 * GREEN: 2
 * YELLOW: 12
 * DARK_GREEN: 1
 * ORANGE: 1
*/

BallColor ball_2_color = GREEN; // TOP
uint8_t ball_2_count = 2;

BallColor ball_1_color = PINK; // BOTTOM
uint8_t ball_1_count = 3;

const MatchType MATCH_TYPE = SOCCER;
float GOAL_WIDTH = 300.f;

// --- END OF CONFIGURATION ---

const uint16_t WIDTH = 108 * 10;
const uint16_t HEIGHT = 192 * 10;
const uint16_t BORDER_THICKNESS = 8;

const uint16_t PADDING = 95;

bool HEALTH = false;

const float d_t = 1.f/60.f;

const float first_delay_time = 0.f;
bool first_delay = true;

const float second_delay_time = 0.f;
bool second_delay = true;


std::map<BallColor, sf::Color> ball_colors = {
	{RED, sf::Color(255, 0, 0)},
	{GREEN, sf::Color(0, 255, 0)},
	{BLUE, sf::Color(0, 0, 255)},
	{PURPLE, sf::Color(255, 0, 255)},
	{ORANGE, sf::Color(255, 125, 0)},
	{YELLOW, sf::Color(255, 255, 0)},
	{WHITE, sf::Color(255, 255, 255)},
	{PINK, sf::Color(255, 100, 235)},
	{DARK_GREEN, sf::Color(0, 75, 0)},
};


// This sound comes from https://freesound.org/people/Vogyik/sounds/874623/. 
sf::SoundBuffer crash_sound_buffer("media/crash.wav");

sf::Sound crash_sound(crash_sound_buffer);

sf::Font courier("media/Courier.ttf");

sf::Texture soccer_ball_texture("media/soccerball.png");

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
	
const uint16_t total_border = BORDER_THICKNESS + PADDING;

float ball_1_radius = 0;
float ball_2_radius = 0;

float ball_1_speed_factor = 0;
float ball_2_speed_factor = 0;

float ball_1_mass = 0;
float ball_2_mass = 0;

float ball_1_health = 0;
float ball_2_health = 0;


void resetScene(Scene* scene) {
	scene->balls = {};

	for (uint8_t i = 0; i < ball_1_count; i++) {
		scene->balls.push_back(new Ball(i + 1, 
		(i + 1.0) * (WIDTH - total_border*2.f)/(ball_1_count + 1.0) - ball_1_radius + total_border, 
		ball_1_radius * 2.f + total_border + 100.f, 
		(i - (ball_1_count - 1)/2.0) * 200.0/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor, 1000/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor, ball_1_radius, ball_1_mass, ball_1_color, ball_1_health));
	}

	for (uint8_t i = 0; i < ball_2_count; i++) {
		scene->balls.push_back(new Ball(i + 100, 
		(i + 1.0) * (WIDTH - total_border*2.f)/(ball_2_count + 1.0) - ball_2_radius + total_border, 
		HEIGHT - total_border - 100.f, 
		(i - (ball_2_count - 1)/2.0) * 200.0/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor, -1000/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor, ball_2_radius, ball_2_mass, ball_2_color, ball_2_health));
	}
			
	switch (MATCH_TYPE) {
		case (DUEL): {
			HEALTH = true;
			break;
		}
		case (SOCCER): {
			if (scene->last_winner == 0) {
				scene->balls.push_back(new Ball(200, 
				WIDTH/2.f - 50.f, 
				HEIGHT/2.f - 50.f, 
				0.0, 0.0, 50.f, 25.f, SOCCER_BALL, 1));
			} else if (scene->last_winner == 1) {
				uint8_t i = (scene->top_score - 1) % ball_1_count;
				scene->balls.push_back(new Ball(200, 
				(i + 1.0) * (WIDTH - total_border*2.f)/(ball_1_count + 1.0) - 50.f + total_border, 
				ball_1_radius * 2.f + total_border + 100.f + ball_1_radius*2.f + 40.f, 
				0.0, 0.0, 50.f, 25.f, SOCCER_BALL, 1));
			} else if (scene->last_winner == 2) {
				uint8_t i = (scene->bottom_score - 1) % ball_2_count;
				scene->balls.push_back(new Ball(200, 
				(i + 1.0) * (WIDTH - total_border*2.f)/(ball_2_count + 1.0) - 50.f + total_border, 
				HEIGHT - total_border - 100.f - ball_2_radius*2.f - 40.f, 
				0.0, 0.0, 50.f, 25.f, SOCCER_BALL, 1));
			}
			break;
		}
		case (BAR): {
			break;
		}
	}
}

int main(int argc, char** argv) {
	getBallValues(ball_1_color, &ball_1_radius, &ball_1_speed_factor, &ball_1_mass, &ball_1_health);
	getBallValues(ball_2_color, &ball_2_radius, &ball_2_speed_factor, &ball_2_mass, &ball_2_health);

	sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Game");

	float current_time_progress = 0.f;

	sf::CircleShape ball(5.f);
	
	sf::CircleShape soccer_ball(50.f);
	soccer_ball_texture.setSmooth(true);
	soccer_ball.setTexture(&soccer_ball_texture);
	sf::RectangleShape goal({GOAL_WIDTH * 2.f, BORDER_THICKNESS});

	sf::RectangleShape border({WIDTH - total_border*2, HEIGHT - total_border*2});
	border.setFillColor(sf::Color(0, 0, 0, 0));
	border.setOutlineColor({255, 255, 255});
	border.setOutlineThickness(BORDER_THICKNESS);
	border.setPosition({total_border, total_border});
	
	sf::RectangleShape health_bar({10, 10});
	health_bar.setFillColor(sf::Color(0, 0, 0, 255));
	health_bar.setOutlineColor({255, 255, 255});
	health_bar.setOutlineThickness(3);
	
	sf::RectangleShape filled_in_health_bar({10, 10});

	sf::RectangleShape line_part({14, 8});
	
	sf::Text health_bar_amount(courier, "0", 18);
	health_bar_amount.setStyle(sf::Text::Bold);

	sf::Text total_energy_text(courier, "0", 20);
	sf::Text timer_text(courier, "1", 80);

	std::vector<uint8_t>* red_gradient = (generateGradient(WIDTH - total_border * 2, 150, {255, 0, 0, 200}, {0, 0, 0, 0}));
	
	sf::Texture red_controlled_area_text({WIDTH - total_border * 2, 150});
	red_controlled_area_text.update(red_gradient->data());
	
	//sf::Sprite red_controlled_area(red_controlled_area_text);
	
	std::vector<uint8_t>* blue_gradient = (generateGradient(WIDTH - total_border * 2, 150, {0, 0, 0, 0}, {0, 0, 255, 200}));
	
	sf::Texture blue_controlled_area_text({WIDTH - total_border * 2, 150});
	blue_controlled_area_text.update(blue_gradient->data());

	//sf::Sprite blue_controlled_area(blue_controlled_area_text);

	Scene* scene = new Scene(WIDTH, HEIGHT, total_border, &crash_sound, HEALTH, MATCH_TYPE, GOAL_WIDTH);
	
	std::srand(std::time({}));
	
	resetScene(scene);

	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
				return 0;
			}
		}

		window.clear();
		
		/*if (this_ball->color == BLUE)
			ball.setFillColor({0, 0, (uint8_t)(105.5 + 50 * (this_ball->health))});	
		if (this_ball->color == RED)
			ball.setFillColor({(uint8_t)(105.5 + 50 * (this_ball->health)), 0, 0});	
		*/
      	
		window.draw(border);
		
		if (MATCH_TYPE == SOCCER) {
			line_part.setFillColor(ball_colors[ball_2_color]);
			goal.setFillColor(ball_colors[ball_2_color]);
			for (float x = total_border; x < WIDTH - total_border; x += 40.f) {
				line_part.setPosition({x, HEIGHT/2.f - 8.f - 4.f});
				window.draw(line_part);
			}
			goal.setPosition({WIDTH/2.f - GOAL_WIDTH, total_border - BORDER_THICKNESS});
			window.draw(goal);
			
			line_part.setFillColor(ball_colors[ball_1_color]);
			goal.setFillColor(ball_colors[ball_1_color]);
			for (float x = total_border; x < WIDTH - total_border; x += 40.f) {
				line_part.setPosition({x, HEIGHT/2.f + 8.f - 4.f});
				window.draw(line_part);
			}
			goal.setPosition({WIDTH/2.f - GOAL_WIDTH, HEIGHT - total_border});
			window.draw(goal);
		}

	   	for (Ball* this_ball : scene->balls) {
			if (!this_ball->display)
				continue;
			if (this_ball->color == SOCCER_BALL) {
				soccer_ball.setPosition({(float)this_ball->x, (float)(HEIGHT - this_ball->y)});
				window.draw(soccer_ball);
			} else {
				ball.setPosition({(float)this_ball->x, (float)(HEIGHT - this_ball->y)});
				ball.setRadius(this_ball->radius);
				ball.setFillColor(ball_colors[this_ball->color]);
				window.draw(ball);
			}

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
		if (first_delay) {
			if (current_time_progress > first_delay_time) {
				first_delay = false;
				current_time_progress = 0.f;
			}
		} else if (second_delay) {
			if (current_time_progress > second_delay_time) {
				second_delay = false;
				current_time_progress = 0.f;
			} else {
				//timer_text.setString(std::to_string(second_delay_time - current_time_progress));
				//sf::FloatRect temp_text_rect = timer_text.getGlobalBounds();
				//timer_text.setPosition({WIDTH/2.f - temp_text_rect.size.x/2.f, HEIGHT/2.f - temp_text_rect.size.y/2.f});
				//window.draw(timer_text);
			}
		} else {
			if (current_time_progress > d_t) {
				if (scene->advanceScene(current_time_progress)) {
					resetScene(scene);
				}
				current_time_progress = 0.f;
			}
		}
		
		total_energy_text.setPosition({10 + total_border, HEIGHT - (30 + total_border)});
		total_energy_text.setString("Total Kinetic Energy (1 pixel = 1 m): " + formatNumber(scene->total_energy, 1) + "J");
		window.draw(total_energy_text);
		
		//red_controlled_area.setPosition({total_border, total_border});
		//window.draw(red_controlled_area);
		
		//blue_controlled_area.setPosition({total_border, HEIGHT - total_border - 150});
		//window.draw(blue_controlled_area);

		window.display();
	}

	return 0;
}
