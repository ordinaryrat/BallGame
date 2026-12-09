#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <string>
#include <iostream>
#include <fstream>
#include <map>

#include <ctime>

#include <unistd.h>

#include <thread>
#include <random>
//#include <mutex>

#include "Scene.h"

float max(float num1, float num2) {
	if (num1 > num2)
		return num1;
	else
		return num2;
}

// --- CONFIGURATION ---

const uint16_t BORDER_THICKNESS = 8;

sf::CircleShape border(border_width/2.f, border_sides);

bool TIMED = true;

/* Normal Amounts:
 * RED: 5
 * PINK: 3 
 * BLUE: 10 
 * GREEN: 2
 * YELLOW: 12
 * DARK_GREEN: 1
 * ORANGE: 1
*/

// --- END OF CONFIGURATION ---

sf::FloatRect border_rect;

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

bool HEALTH = true;

// Keeping other stuff in Scene.h without breaking here.
std::vector<PowerUp> POWERUP_OPTIONS;
float POWERUP_SPAWN_RATE = 0.0f;
bool hide_initial_powerups = false;

// https://freesound.org/people/Vogyik/sounds/874623/. 
sf::SoundBuffer crash_sound_buffer("media/crash.wav");
// https://freesound.org/people/volivieri/sounds/37157/ 
sf::SoundBuffer kick_sound_buffer("media/kick.wav");
// https://freesound.org/people/NovaSoundTechnology/sounds/198032
sf::SoundBuffer goal_sound_buffer("media/goal.wav");
// https://freesound.org/people/jeremysykes/sounds/341227/
sf::SoundBuffer powerup_sound_buffer("media/powerup.wav");
// https://freesound.org/people/JimHurt/sounds/875793/
sf::SoundBuffer death_sound_buffer("media/explosion3.wav");

sf::Sound crash_sound(crash_sound_buffer);
sf::Sound kick_sound(kick_sound_buffer);
sf::Sound goal_sound(goal_sound_buffer);
sf::Sound powerup_sound(powerup_sound_buffer);
sf::Sound death_sound(death_sound_buffer);

void resetScene(Scene* scene, std::mt19937& generator, bool full_reset = false) {
	scene->balls = {};
	scene->powerups = {};

	uint16_t soccer_ball_at = 1;
	
	if (full_reset) {
		scene->bottom_score = 0;
		scene->top_score = 0;
		scene->last_winner = 0;
	}

	/*
	std::cout << "Border rect x: " << border_rect.position.x << std::endl;
	std::cout << "Border rect size x: " << border_rect.size.x << std::endl;
	std::cout << "Border rect y: " << border_rect.position.y << std::endl;
	std::cout << "Border rect size y: " << border_rect.size.y << std::endl;
	*/

	switch (MATCH_TYPE) {
		case (DUEL): {
			HEALTH = true;
			break;
		}
		case (SOCCER): {
			if (scene->last_winner == 0) {
				scene->balls.push_back(new Ball(200, 
				border_rect.position.x + border_rect.size.x/2.f - 50.f, 
				HEIGHT - (border_rect.position.y + border_rect.size.y/2.f) + 50.f, 
				0.0, 0.0, 50.f, SOCCER_BALL_MASS, SOCCER_BALL, 1, ball_initial_speed));
				soccer_ball_at = 200;
			} else if (scene->last_winner == 2) {
				uint8_t i = (scene->top_score - 1) % ball_1_count;
				scene->balls.push_back(new Ball(200, 
				(i + 1.0) * (border_rect.size.x)/(ball_1_count + 1.0) - 50.f + border_rect.position.x, 
				(HEIGHT - (border_rect.size.y + border_rect.position.y)) + ball_1_radius*2.f + initial_y_factor + ball_1_radius*2.f, 
				0.0, 0.0, 50.f, SOCCER_BALL_MASS, SOCCER_BALL, 1, 1));
				soccer_ball_at = 1 + i;
			} else if (scene->last_winner == 1) {
				uint8_t i = (scene->bottom_score - 1) % ball_2_count;
				scene->balls.push_back(new Ball(200, 
				(i + 1.0) * (border_rect.size.x)/(ball_2_count + 1.0) - 50.f + border_rect.position.x, 
				(HEIGHT - border_rect.position.y) - initial_y_factor - ball_2_radius*2.f, 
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
					if (start_filled) {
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
					} else {
						(*(scene->drawn_scene_data))[this_pixel + 0] = 0; 
						(*(scene->drawn_scene_data))[this_pixel + 1] = 0; 
						(*(scene->drawn_scene_data))[this_pixel + 2] = 0; 
						(*(scene->drawn_scene_data))[this_pixel + 3] = 0; 
					
						(*(scene->drawn_owners))[x + y * board_width] = 3;
					}
				}
			}
			if (start_filled) {	
				scene->total_color_1 = board_width * (board_height/2);
				scene->total_color_2 = scene->total_color_1;
			} else {
				scene->total_color_1 = 1;
				scene->total_color_2 = 1;
			}
			break;
		}
	}

	for (uint8_t i = 0; i < ball_1_count; i++) {
		float horizontal_speed = 0;
		float small_circle_radius = border_width/2.f - (ball_1_radius + initial_y_factor);

		if (MATCH_TYPE == SOCCER) {
			if (soccer_ball_at != 200) {
				if ((i + 1) % 100 == soccer_ball_at) {
					horizontal_speed = 0;
				} else {
					horizontal_speed = randint(-ball_1_count/2.f * 100, ball_1_count/2.f * 100, generator)/100.0 * 200.0/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor;
				}
			} else {
				if ((float)i == (ball_1_count - 1.f)/2.f) {
					horizontal_speed = 0;
				} else {
					horizontal_speed = randint(-ball_1_count/2.f * 100, ball_1_count/2.f * 100, generator)/100.0 * 200.0/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor;
				}
			}
		} else {
			horizontal_speed = ((float)randint(9900, 10100, generator)/10000.f) * (i - (ball_1_count - 1)/2.0) * 200.0/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor;
		}
		if (border_sides == 4) {
			scene->balls.push_back(new Ball(i + 1, 
			(i + 1.0) * (border_rect.size.x)/(ball_1_count + 1.0) - ball_1_radius + border_rect.position.x, 
			(HEIGHT - (border_rect.size.y + border_rect.position.y)) + ball_1_radius*2.f + initial_y_factor, 
			horizontal_speed, 1000/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor, ball_1_radius, ball_1_mass, ball_1_color, ball_1_health, ball_initial_speed));
		} else {
			float center_pos_x = (border_width)/2.f;
			float center_pos_y = (border_width)/2.f;
			float phi = (i + 1.0) * (pi)/(ball_1_count + 1.0) + pi;
			
			//std::cout << "Have valuses: " << border_rect.position.x << ": " << center_pos_x << ": " << small_circle_radius << ": " << std::cos(phi) << ": " << ball_1_radius << std::endl;
			//std::cout << "Setting ball speed: " << border_rect.position.x + center_pos_x + small_circle_radius * std::cos(phi) - ball_1_radius << std::endl;

			scene->balls.push_back(new Ball(i + 1, 
			border_rect.position.x + center_pos_x + small_circle_radius * std::cos(phi) - ball_1_radius, 
			(HEIGHT - border_rect.position.y) - center_pos_y + small_circle_radius * std::sin(phi) + ball_1_radius, 
			horizontal_speed, 1000/std::pow(ball_1_mass, 0.3) * ball_1_speed_factor, ball_1_radius, ball_1_mass, ball_1_color, ball_1_health, ball_initial_speed));
		}
	}

	for (uint8_t i = 0; i < ball_2_count; i++) {
		float horizontal_speed = 0;
		float small_circle_radius = border_width/2.f - (ball_2_radius + initial_y_factor);

		if (MATCH_TYPE == SOCCER) {
			if (soccer_ball_at != 200) {
				if (i + 1 == soccer_ball_at) {
					horizontal_speed = 0;
				} else {
					horizontal_speed = randint(-ball_2_count/2.f * 100, ball_2_count/2.f * 100, generator)/100.0 * 200.0/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor;
				}
			} else {
				if ((float)i == (ball_2_count - 1.f)/2.f) {
					horizontal_speed = 0;
				} else {
					horizontal_speed = randint(-ball_2_count/2.f * 100, ball_2_count/2.f * 100, generator)/100.0 * 200.0/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor;
				}
			}
		} else {
			horizontal_speed = ((float)randint(9900, 10100, generator)/10000.f) * (i - (ball_2_count - 1)/2.0) * 200.0/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor;
		}
		if (border_sides == 4) {
			scene->balls.push_back(new Ball(i + 101, 
			(i + 1.0) * (border_rect.size.x)/(ball_2_count + 1.0) - ball_2_radius + border_rect.position.x, 
			(HEIGHT - border_rect.position.y) - initial_y_factor, 
			horizontal_speed, -1000/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor, ball_2_radius, ball_2_mass, ball_2_color, ball_2_health, ball_initial_speed));
		} else {
			float center_pos_x = (border_width)/2.f;
			float center_pos_y = (border_width)/2.f;
			float phi = (i + 1.0) * (-pi)/(ball_2_count + 1.0) + pi;

			scene->balls.push_back(new Ball(i + 101, 
			border_rect.position.x + center_pos_x + small_circle_radius * std::cos(phi) - ball_2_radius, 
			(HEIGHT - border_rect.position.y) - center_pos_y + small_circle_radius * std::sin(phi) + ball_2_radius, 
			horizontal_speed, -1000/std::pow(ball_2_mass, 0.3) * ball_2_speed_factor, ball_2_radius, ball_2_mass, ball_2_color, ball_2_health, ball_initial_speed));
		}
	}

	scene->total_time = 0.f;
	
	/*
	for (Ball* ball : scene->balls) {
		std::cout << color_strings[ball->color] << std::endl;
		std::cout << ball->x << std::endl;
		std::cout << ball->y << std::endl;
		std::cout << ball->d_x << std::endl;
		std::cout << ball->d_y << std::endl;
	}
	*/
}

//std::mutex cout_mutex;
std::vector<std::string> string_array(batch_count * batch_size);

void runGame(uint16_t i) {
	string_array[i] = " TEMP ";
	float total_game_duration = 0.f;
	
	std::vector<uint8_t>* drawn_scene_data = new std::vector<uint8_t>(border_rect.size.x * border_rect.size.y * 4);
	std::vector<uint8_t>* drawn_owners = new std::vector<uint8_t>(border_rect.size.x * border_rect.size.y);
	
	uint32_t SEED = std::time(0) + i; 
	std::mt19937* generator = new std::mt19937(SEED);
	
	// Maybe make a new struct called scene_config or something and load these values in so its not as messy. But not much need right now.
	Scene* scene = new Scene(WIDTH, HEIGHT, ball_2_color, ball_1_color, border_rect, BORDER_THICKNESS, &crash_sound, &kick_sound, &goal_sound, &powerup_sound, &death_sound, HEALTH, MATCH_TYPE, GOAL_WIDTH, POWERUP_SPAWN_RATE, &POWERUP_OPTIONS, initial_acceleration, hide_initial_powerups, ball_initial_speed, drawn_scene_data, drawn_owners, false, generator);
	
	bool first_collision_occurred = false;

	resetScene(scene, *generator, true);
	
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
	
	float max_s_ball_hang = 0.f;
	float current_s_ball_hang = 0.f;
	
	uint8_t last_collided_with_ball = 0;
	uint16_t ball_kick_count = 0;
	uint16_t own_goals = 0;
	uint16_t alternations = 0;
	int max_difference = 0;

	uint8_t game_over = 0;

	while (!game_over) {	
		received_info = scene->advanceScene(d_t);
		total_game_duration += d_t;

		total_collisions += received_info.collisions;
		average_tiles_flipped += received_info.tiles_flipped;
		
		float bop = ((float)(scene->total_color_1)/(scene->total_color_1 + scene->total_color_2) - 0.5f) * 200.f;
		total_control_int += bop * d_t;
		total_control_int_square += std::pow(bop, 2.f) * d_t;

		if (MATCH_TYPE == DRAW) {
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
		} else if (MATCH_TYPE == SOCCER) {
			if (received_info.collision_with_soccer_ball && !first_collision_occurred) {
				first_collision_occurred = true;
				first_collision_time = total_game_duration;
			}
			if (received_info.collision_with_soccer_ball) {
				current_s_ball_hang = 0.f;
				if (last_collided_with_ball != 0 && last_collided_with_ball != received_info.collision_with_soccer_ball) {
					alternations += 1;
				}
				last_collided_with_ball = received_info.collision_with_soccer_ball;
				ball_kick_count++;
			}

			current_s_ball_hang += d_t;
			if (current_s_ball_hang > max_s_ball_hang) {
				max_s_ball_hang = current_s_ball_hang;
			}
		}
		if (game_over == 0 && received_info.end_result) {
			if (scene->last_winner != last_collided_with_ball) {
				own_goals++;
			}
			if (fastAbs(scene->top_score - scene->bottom_score) > fastAbs(max_difference)) {
				max_difference = fastAbs(scene->top_score - scene->bottom_score);
			}
			last_collided_with_ball = 0;
			current_s_ball_hang = 0.f;
			resetScene(scene, *generator);
		}

		if (TIMED && total_game_duration > draw_total_time) {
			std::string winner_text = "";
			if (MATCH_TYPE == DRAW) {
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
					winner_text = "Tie"; 
				}
			} else {
				if (scene->bottom_score > scene->top_score) {
					game_over = 1;
					winner_text = color_strings[ball_1_color];
				}
				else if (scene->bottom_score < scene->top_score) {
					game_over = 2;
					winner_text = color_strings[ball_2_color];
				} 
				else {
					game_over = 3;
					winner_text = "Tie"; 
				}

			}
			total_game_duration = 0;
			
		//	const std::lock_guard<std::mutex> lock(cout_mutex);
			
			if (MATCH_TYPE == DRAW) {
				//"SEED\tWINNER\tFINAL AMOUNT\tWINNER SWITCHES\tFINAL WINNER WINNING FOR\tFIRST COLLISION TIME\tAVERAGE CONTROL LENGTH\tPIXEL PER SECOND\tTOTAL COLLISIONS\tBALLS LEFT BY 4\tBALLS LEFT BY 6\tBALLS LEFT BY 8\tAVERAGE VELOCITY 4-6\tAVERAGE VELOCITY 6-8\tINT{TOTAL CONTROL}\tINT{TOTAL CONTROL^2}\n";	
				std::string output_string = std::string(
				std::to_string(SEED)
				+ "\t" + winner_text  
				+ "\t" + formatNumber(((float)(scene->total_color_1)/(scene->total_color_1 + scene->total_color_2) - 0.5f) * 200.f, 1, false) 
				+ "\t" + std::to_string(winning_switch_count) 
				+ "\t" + std::to_string(time_winning)
				+ "\t" + std::to_string(first_collision_time)
				+ "\t" + std::to_string((15 - first_collision_time)/winning_switch_count)
				+ "\t" + std::to_string(average_tiles_flipped/15.f)
				+ "\t" + std::to_string(total_collisions) 
				+ "\t" + std::to_string(balls_left_by_4) 
				+ "\t" + std::to_string(balls_left_by_6) 
				+ "\t" + std::to_string(balls_left_by_8)
				+ "\t" + std::to_string(average_ball_speed_46)
				+ "\t" + std::to_string(average_ball_speed_68)
				+ "\t" + std::to_string(total_control_int)
				+ "\t" + std::to_string(total_control_int_square));
				string_array[i] = output_string;
			}
			else if (MATCH_TYPE == SOCCER) {
				//"SEED\tWINNER\tTOP SCORE\tBOTTOM SCORE\tMAX S-BALL HANG TIME\tTIME OF FIRST COLLISION (S-BALL)\tS-BALL KICKS\tOWN GOALS\tALTERNATIONS\tMAX DIFFERENCE\n" << std::endl;	
				std::string output_string = std::string(
				std::to_string(SEED)
				+ "\t" + winner_text 
				+ "\t" + std::to_string(scene->top_score)
				+ "\t" + std::to_string(scene->bottom_score)
				+ "\t" + std::to_string(max_s_ball_hang)
				+ "\t" + std::to_string(first_collision_time)
				+ "\t" + std::to_string(ball_kick_count)
				+ "\t" + std::to_string(own_goals)
				+ "\t" + std::to_string(alternations)
				+ "\t" + std::to_string(max_difference)); 
				string_array[i] = output_string;
			}
		}
	}
	game_over = false;

	for (Ball* ball : scene->balls) {
		delete ball;
	}
	delete drawn_scene_data;
	delete drawn_owners;
	delete scene;
	delete generator;
}

int main(int argc, char** argv) {
	getBallValues(MATCH_TYPE, ball_1_color, &ball_1_radius, &ball_1_speed_factor, &ball_1_mass, &ball_1_health);
	getBallValues(MATCH_TYPE, ball_2_color, &ball_2_radius, &ball_2_speed_factor, &ball_2_mass, &ball_2_health);
	
	//sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Game", sf::Style::Default, sf::State::Windowed, settings);
	
	sf::ContextSettings settings;
	settings.antiAliasingLevel = 8;
	
	border.setOutlineThickness(BORDER_THICKNESS);
	border.setPosition(border_top_left);
	border_rect = border.getGlobalBounds();
	std::cout << border_rect.position.x << std::endl;	
	switch (MATCH_TYPE) {
		case DUEL:
			HEALTH = true;
			break;
		case SOCCER:
			HEALTH = false;
			break;
		case POWERUP:
			HEALTH = true;
			break;
		case DRAW:
			HEALTH = true;
			break;
	}
	
	std::vector<std::thread> threads = {};
	for (uint16_t batch = 0; batch < batch_count; batch++) { 
		for (uint16_t i = 0; i < batch_size; i++) {
			threads.push_back(std::thread(runGame, batch * batch_size + i));
		}
		for (uint16_t i = 0; i < batch_size; i++) {
			threads[batch * batch_size + i].join();
		}
	}	
	if (MATCH_TYPE == SOCCER) {
		std::cout << "SEED\tWINNER\tTOP SCORE\tBOTTOM SCORE\tMAX S-BALL HANG TIME\tTIME OF FIRST COLLISION (S-BALL)\tS-BALL KICKS\tOWN GOALS\tALTERNATIONS\tMAX DIFFERENCE" << std::endl;	
	} else if (MATCH_TYPE == DRAW) {
		std::cout << "SEED\tWINNER\tFINAL AMOUNT\tWINNER SWITCHES\tFINAL WINNER WINNING FOR\tFIRST COLLISION TIME\tAVERAGE CONTROL LENGTH\tPIXEL PER SECOND\tTOTAL COLLISIONS\tBALLS LEFT BY 4\tBALLS LEFT BY 6\tBALLS LEFT BY 8\tAVERAGE VELOCITY 4-6\tAVERAGE VELOCITY 6-8\tINT{TOTAL CONTROL}\tINT{TOTAL CONTROL^2}" << std::endl;	
	}
	for (uint16_t i = 0; i < batch_count * batch_size; i++) {
		std::cout << string_array[i] << std::endl;
	}
	return 0;
}
