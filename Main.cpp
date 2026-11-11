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

const uint16_t WIDTH = 108 * 10;
const uint16_t HEIGHT = 192 * 10;
const uint16_t BORDER_THICKNESS = 8;

sf::RectangleShape border({700.f, 900.f});
sf::Vector2f border_top_left = {WIDTH/2.f - 350.f, 425.f};

const MatchType MATCH_TYPE = DRAW;

void getBallValues(BallColor ball_color, float* ball_radius, float* ball_speed_factor, float* ball_mass, float* ball_health) {
	switch (ball_color) {
		case RED: 
			// Normally 50 and 0.7
			*ball_radius = 60.f;	
			*ball_speed_factor = 1.5f;	
			break;
		case PINK: 
			// Normally 55 and 1.7
			*ball_radius = 60.f;	
			*ball_speed_factor = 1.9f;	
			break;
		case TEAL: 
			// Normally 55 and 1.7
			*ball_radius = 70.f;	
			*ball_speed_factor = 1.8f;	
			break;
		case PURPLE: 
			// Normally 55 and 1.7
			*ball_radius = 45.f;	
			*ball_speed_factor = 1.9;	
			break;
		case VIOLET: 
			// Normally 55 and 1.7
			*ball_radius = 45.f;	
			*ball_speed_factor = 2.25f;	
			break;
		case BLUE:
			// Normally 35 and 1
			*ball_radius = 50.f;	
			*ball_speed_factor = 1.6f;	
			break;
		case LIME: 
			// Normally 75 and 0.3
			*ball_radius = 60.f;	
			*ball_speed_factor = 1.4f;	
			break;
		case GREEN: 
			// Normally 75 and 0.3
			*ball_radius = 75.f;	
			*ball_speed_factor = 1.9f;	
			break;
		case YELLOW:
			// Normally 30 and 1.3
			*ball_radius = 45.f;	
			*ball_speed_factor = 1.5f;	
			break;
		case DARK_GREEN: 
			*ball_radius = 135.f;	
			*ball_speed_factor = 0.1f;	
			break;
		case ORANGE:
			// Normally 110, 0.6
			*ball_radius = 110.f;	
			*ball_speed_factor = 1.1f;	
			break;
	}

	*(ball_mass) = *(ball_radius)*(*ball_radius)/100;
	uint8_t s = 0;
	
	while (true) {
		float val = min(*ball_mass - (30.f * s), 30);
		if (val < 0) {
			break;
		}
		*ball_health += val * (30 - s*3.5f);
		s++;
	}

	if (MATCH_TYPE == POWERUP) {
		*ball_health *= 3;
	}
	if (MATCH_TYPE == DRAW) {
		*ball_speed_factor *= 0.5;
		*ball_health *= 1.5;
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

// BALLCOLORS
BallColor ball_2_color = PURPLE; // TOP
uint8_t ball_2_count = 3;

BallColor ball_1_color = YELLOW; // BOTTOM
uint8_t ball_1_count = 3;

bool initial_acceleration = true;
float ball_initial_speed = 0.15;

// DRAW
float draw_total_time = 15.f;

// --- END OF CONFIGURATION ---

sf::FloatRect border_rect;

const float d_t = 1.f/60.f;

sf::Clock delta_clock;

std::string formatNumber(float number, uint8_t decimal_places = 3, bool add_space = true) {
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
	else if (number >= 1e-1 || !add_space) {
		if (add_space) {
			output_string = std::to_string(number) + " ";
		} else {
			output_string = std::to_string(number);
		}
	} else 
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

float fastMax(float num1, float num2) {
	if (num1 >= num2) {
		return num1;
	}
	return num2;
}

float ball_1_radius = 0;
float ball_2_radius = 0;

float ball_1_speed_factor = 0;
float ball_2_speed_factor = 0;

float ball_1_mass = 0;
float ball_2_mass = 0;

float ball_1_health = 0;
float ball_2_health = 0;

uint8_t game_over = 0;

bool HEALTH = true;

// Keeping other stuff in Scene.h without breaking here.
std::vector<PowerUp> POWERUP_OPTIONS;
float POWERUP_SPAWN_RATE = 0.0f;
bool hide_initial_powerups = false;
float GOAL_WIDTH = 10.f;
float SOCCER_BALL_MASS = 10.f;

// https://freesound.org/people/Vogyik/sounds/874623/. 
sf::SoundBuffer crash_sound_buffer("media/crash.wav");
// https://freesound.org/people/volivieri/sounds/37157/ 
sf::SoundBuffer kick_sound_buffer("media/kick.wav");
// https://freesound.org/people/NovaSoundTechnology/sounds/198032
sf::SoundBuffer goal_sound_buffer("media/goal.wav");
// https://freesound.org/people/jeremysykes/sounds/341227/
sf::SoundBuffer powerup_sound_buffer("media/powerup.wav");
// https://freesound.org/people/JimHurt/sounds/875793/

sf::Sound crash_sound(crash_sound_buffer);
sf::Sound kick_sound(kick_sound_buffer);
sf::Sound goal_sound(goal_sound_buffer);
sf::Sound powerup_sound(powerup_sound_buffer);

void resetScene(Scene* scene, bool full_reset) {
	scene->balls = {};
	scene->powerups = {};

	uint16_t soccer_ball_at = 1;
	
	if (full_reset) {
		scene->bottom_score = 0;
		scene->top_score = 0;
		scene->last_winner = 0;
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
				HEIGHT/2.f + 50.f, 
				0.0, 0.0, 50.f, SOCCER_BALL_MASS, SOCCER_BALL, 1, ball_initial_speed));
				soccer_ball_at = 200;
			} else if (scene->last_winner == 1) {
				uint8_t i = (scene->top_score - 1) % ball_1_count;
				scene->balls.push_back(new Ball(200, 
				(i + 1.0) * (border_rect.size.x)/(ball_1_count + 1.0) - 50.f + border_rect.position.x, 
				ball_1_radius * 2.f + border_rect.size.y + 150.f + ball_1_radius*2.f + 40.f, 
				0.0, 0.0, 50.f, SOCCER_BALL_MASS, SOCCER_BALL, 1, 1));
				soccer_ball_at = 1 + i;
			} else if (scene->last_winner == 2) {
				uint8_t i = (scene->bottom_score - 1) % ball_2_count;
				scene->balls.push_back(new Ball(200, 
				(i + 1.0) * (border_rect.size.x)/(ball_2_count + 1.0) - 50.f + border_rect.position.x, 
				HEIGHT - border_rect.position.y - 150.f - ball_2_radius*2.f - 40.f, 
				0.0, 0.0, 50.f, SOCCER_BALL_MASS, SOCCER_BALL, 1, 1));
				soccer_ball_at = 101 + i;
			}
			break;
		}
		case (POWERUP): {
			HEALTH = true;
			break;
		}
		case (DRAW): {
			HEALTH = true;
			
			uint32_t board_width = scene->border_rect.size.x - BORDER_THICKNESS*2;
			uint32_t board_height = scene->border_rect.size.y - BORDER_THICKNESS*2;
			for (uint16_t x = 0; x < board_width; x++) {
				for (uint16_t y = 0; y < board_height; y++) {
					uint32_t this_pixel = 4 * (x + y * board_width);
					if (y > board_height/2.f) {
						(*(scene->drawn_scene_data))[this_pixel + 0] = ball_colors[ball_1_color].r; 
						(*(scene->drawn_scene_data))[this_pixel + 1] = ball_colors[ball_1_color].g; 
						(*(scene->drawn_scene_data))[this_pixel + 2] = ball_colors[ball_1_color].b; 
						(*(scene->drawn_scene_data))[this_pixel + 3] = 150; 
						
						(*(scene->drawn_owners))[x + y * board_width] = 1;
					} else {
						(*(scene->drawn_scene_data))[this_pixel + 0] = ball_colors[ball_2_color].r; 
						(*(scene->drawn_scene_data))[this_pixel + 1] = ball_colors[ball_2_color].g; 
						(*(scene->drawn_scene_data))[this_pixel + 2] = ball_colors[ball_2_color].b; 
						(*(scene->drawn_scene_data))[this_pixel + 3] = 150; 
					
						(*(scene->drawn_owners))[x + y * board_width] = 2;
					}
				}
			}
			scene->total_color_1 = board_width * (board_height/2);
			scene->total_color_2 = scene->total_color_1;
			break;
		}
	}

	for (uint8_t i = 0; i < ball_1_count; i++) {
		float horizontal_speed = 0;

		if (MATCH_TYPE == SOCCER) {
			if (soccer_ball_at != 200) {
				if ((i + 1) % 100 == soccer_ball_at) {
					horizontal_speed = 0;
				} else {
					horizontal_speed = randint(-ball_1_count/2.f * 100, ball_1_count/2.f * 100)/100.0 * 200.0/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor;
				}
			} else {
				if ((float)i == (ball_1_count - 1.f)/2.f) {
					horizontal_speed = 0;
				} else {
					horizontal_speed = randint(-ball_1_count/2.f * 100, ball_1_count/2.f * 100)/100.0 * 200.0/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor;
				}
			}
		} else {
			horizontal_speed = ((float)randint(9900, 10100)/10000.f) * (i - (ball_1_count - 1)/2.0) * 200.0/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor;
		}
		scene->balls.push_back(new Ball(i + 1, 
		(i + 1.0) * (border_rect.size.x)/(ball_1_count + 1.0) - ball_1_radius + border_rect.position.x, 
		(HEIGHT - (border_rect.size.y + border_rect.position.y)) + ball_1_radius*2.f + 20, 
		horizontal_speed, 1000/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor, ball_1_radius, ball_1_mass, ball_1_color, ball_1_health, ball_initial_speed));
	}

	for (uint8_t i = 0; i < ball_2_count; i++) {
		float horizontal_speed = 0;

		if (MATCH_TYPE == SOCCER) {
			if (soccer_ball_at != 200) {
				if (i + 1 == soccer_ball_at) {
					horizontal_speed = 0;
				} else {
					horizontal_speed = randint(-ball_2_count/2.f * 100, ball_2_count/2.f * 100)/100.0 * 200.0/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor;
				}
			} else {
				if ((float)i == (ball_2_count - 1.f)/2.f) {
					horizontal_speed = 0;
				} else {
					horizontal_speed = randint(-ball_2_count/2.f * 100, ball_2_count/2.f * 100)/100.0 * 200.0/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor;
				}
			}
		} else {
			horizontal_speed = ((float)randint(9900, 10100)/10000.f) * (i - (ball_2_count - 1)/2.0) * 200.0/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor;
		}
		scene->balls.push_back(new Ball(i + 101, 
		(i + 1.0) * (border_rect.size.x)/(ball_2_count + 1.0) - ball_2_radius + border_rect.position.x, 
		(HEIGHT - border_rect.position.y) - 20, 
		horizontal_speed, -1000/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor, ball_2_radius, ball_2_mass, ball_2_color, ball_2_health, ball_initial_speed));
	}

	scene->total_time = 0.f;
}

int main(int argc, char** argv) {
	getBallValues(ball_1_color, &ball_1_radius, &ball_1_speed_factor, &ball_1_mass, &ball_1_health);
	getBallValues(ball_2_color, &ball_2_radius, &ball_2_speed_factor, &ball_2_mass, &ball_2_health);
	
	//sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Game", sf::Style::Default, sf::State::Windowed, settings);

	float total_game_duration = 0.f;
	
	border.setOutlineThickness(BORDER_THICKNESS);

	border_rect = border.getGlobalBounds();
	std::vector<uint8_t>* drawn_scene_data = new std::vector<uint8_t>(border_rect.size.x * border_rect.size.y * 4);
	std::vector<uint8_t>* drawn_owners = new std::vector<uint8_t>(border_rect.size.x * border_rect.size.y);
	
	
	// Maybe make a new struct called scene_config or something and load these values in so its not as messy. But not much need right now.
	Scene* scene = new Scene(WIDTH, HEIGHT, ball_2_color, ball_1_color, border_rect, BORDER_THICKNESS, &crash_sound, &kick_sound, &goal_sound, &powerup_sound, HEALTH, MATCH_TYPE, GOAL_WIDTH, POWERUP_SPAWN_RATE, &POWERUP_OPTIONS, initial_acceleration, hide_initial_powerups, ball_initial_speed, drawn_scene_data, drawn_owners, false);
		
	std::cout << "SEED\tWINNER\tFINAL AMOUNT\tWINNER SWITCHES\tFINAL WINNER WINNING FOR\tFIRST COLLISION TIME\tAVERAGE CONTROL LENGTH\tPIXEL PER SECOND\tTOTAL COLLISIONS\tBALLS LEFT BY 4\tBALLS LEFT BY 6\tBALLS LEFT BY 8\tAVERAGE VELOCITY 4-6\tAVERAGE VELOCITY 6-8\tINT{TOTAL CONTROL}\tINT{TOTAL CONTROL^2}\n";	
	for (uint16_t i = 0; i < 1000; i++) {
		uint32_t SEED = std::time(0) + i; 
		std::srand(SEED);
		
		bool first_collision_occurred = false;

		resetScene(scene, true);
		
		BackSend received_info;
		
		double average_ball_speed_46 = 0;
		double average_ball_speed_68 = 0;
		float average_counter = 0.f;
		bool on_6 = false;

		float first_collision_time = 0.f;
		uint32_t last_int_covered = 1;
		
		uint8_t whose_winning = 0;
		float time_winning = 0;
		
		uint16_t winning_switch_count = 0;
		
		double total_control_int = 0;
		double total_control_int_square = 0;
		
		uint32_t total_collisions = 0;
		double average_tiles_flipped = 0;
		
		uint16_t balls_left_by_4 = 0;
		uint16_t balls_left_by_6 = 0;
		uint16_t balls_left_by_8 = 0;

		while (!game_over) {	
			received_info = scene->advanceScene(d_t);
			total_game_duration += d_t;

			total_collisions += received_info.collisions;
			average_tiles_flipped += received_info.tiles_flipped;
			
			float bop = ((float)(scene->total_color_1)/(scene->total_color_1 + scene->total_color_2) - 0.5f) * 200.f;
			total_control_int += bop * d_t;
			total_control_int_square += std::pow(bop, 2.f) * d_t;

			if (received_info.collisions && !first_collision_occurred) {
				first_collision_occurred = true;
				first_collision_time = total_game_duration;
			}
			if (whose_winning != 0) {
				time_winning += d_t;
			}
			if (scene->total_color_1 > scene->total_color_2) {
				if (whose_winning != 1) {
					time_winning = 0.f;
					whose_winning = 1;
					winning_switch_count++;
				}
			} 
			if (scene->total_color_2 > scene->total_color_1) {
				if (whose_winning != 2) {
					time_winning = 0.f;
					whose_winning = 2;
					winning_switch_count++;
				}
			}
			if (total_game_duration > 4 && total_game_duration < 8) {
				uint8_t ball_count = 0;
				double average_speed = 0.f;
				double average_distance = 0.f;
				for (Ball* ball : scene->balls) {
					if (!ball->display) {
						continue;
					} 
					ball_count++;
					average_speed += sf::Vector2f(ball->d_x, ball->d_y).length();

			/*		for (Ball* other_ball : scene->balls) {
						if (!ball->display) {
							continue;
						} 
						if (&ball == &other_ball) {
							continue;
						}
						average_distance += sf::Vector2f(ball->x - other_ball->x, ball->y - other_ball->y).length();
					}
			*/
				}
				average_speed /= ball_count;
				average_distance /= ball_count;
				if (total_game_duration < 6) {
					if (balls_left_by_4 == 0) {
						balls_left_by_4 = ball_count;
					}
					average_ball_speed_46 += average_speed;
					average_counter++;
				} else {
					if (!on_6) {
						average_ball_speed_46 /= average_counter;
						average_counter = 0;
						on_6 = true;
						balls_left_by_6 = ball_count;
					}
					average_ball_speed_68 += average_speed;
					average_counter++;
				}
			} else {
				if (total_game_duration > 8 && on_6) {
					average_ball_speed_68 /= average_counter;
					on_6 = false;
					
					uint8_t ball_count = 0;
					for (Ball* ball : scene->balls) {
						if (!ball->display) {
							continue;
						} 
						ball_count++;
					}

					balls_left_by_8 = ball_count;
				}
			}

			if (MATCH_TYPE == DRAW && total_game_duration > draw_total_time) {
				std::string winner_text = "";
				if (scene->total_color_1 > scene->total_color_2) {
					game_over = 1;
					winner_text = color_strings[ball_1_color];
				}
				else if (scene->total_color_1 < scene->total_color_2) {
					game_over = 2;
					winner_text = color_strings[ball_2_color];
				} 
				else {
					game_over = 3;
				}
				total_game_duration = 0;
				//"SEED\tWINNER\tFINAL AMOUNT\tWINNER SWITCHES\tFINAL WINNER WINNING FOR\tFIRST COLLISION TIME\tAVERAGE CONTROL LENGTH\tPIXEL PER SECOND\tTOTAL COLLISIONS\tBALLS LEFT BY 4\tBALLS LEFT BY 6\tBALLS LEFT BY 8\tAVERAGE VELOCITY 4-6\tAVERAGE VELOCITY 6-8\tINT{TOTAL CONTROL}\tINT{TOTAL CONTROL^2}\n";	
				std::cout
				<< SEED  
				<< "\t" << winner_text  
				<< "\t" << formatNumber(((float)(scene->total_color_1)/(scene->total_color_1 + scene->total_color_2) - 0.5f) * 200.f, 1, false) 
				<< "\t" << winning_switch_count 
				<< "\t" << time_winning 
				<< "\t" << first_collision_time 
				<< "\t" << (15 - first_collision_time)/winning_switch_count
				<< "\t" << average_tiles_flipped/15.f 
				<< "\t" << balls_left_by_4 
				<< "\t" << balls_left_by_6 
				<< "\t" << balls_left_by_8 
				<< "\t" << total_collisions 
				<< "\t" << average_ball_speed_46 
				<< "\t" << average_ball_speed_68
				<< "\t" << total_control_int 
				<< "\t" << total_control_int_square 
				<< std::endl; 
			}
		}
		game_over = false;

		for (Ball* ball : scene->balls) {
			delete ball;
		}
	}
	delete drawn_scene_data;
	delete drawn_owners;
	delete scene;
	
	return 0;
}
