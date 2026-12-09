#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <string>
#include <iostream>
#include <fstream>
#include <map>

#include <algorithm>

#include <ctime>

#include <unistd.h>

#include "Scene.h"

float max(float num1, float num2) {
	if (num1 > num2)
		return num1;
	else
		return num2;
}

enum BallTexture {
	BALL_SOCCER,
	BALL_PUMPKIN,
};

struct TopText {
	std::string text_string_1;
	std::string text_string_2;
	float appear_time;
	sf::Color text_color;
	bool has_both;
	bool show_colors;
	bool have_underline;

	TopText(std::string set_text_string_1, std::string set_text_string_2, float set_appear_time, sf::Color set_text_color, bool set_have_underline = false, bool set_show_colors = false) {
		text_string_1 = set_text_string_1;
		text_string_2 = set_text_string_2;
		appear_time = set_appear_time;
		text_color = set_text_color;
		has_both = (set_text_string_1 != "" && set_text_string_2 != "") || set_show_colors;
		have_underline = set_have_underline;
		show_colors = set_show_colors;
	}
};

// --- CONFIGURATION ---

TopText top_texts[] = {
	//TopText("First to 5", "", -1.f, sf::Color(255, 255, 255, 255), true, true),
	TopText("Pick a Color", "", -1.f, sf::Color(255, 255, 255, 255), true, true),
	TopText("Who can fill the most?", "", 2.5f, sf::Color(255, 255, 255, 255)),
	//TopText("", "", 2.5f, sf::Color(255, 255, 255, 255)),
	
	//TopText("", "Most territory wins", -1.f, sf::Color(255, 255, 255, 255)),
	//TopText("Who do you think will win?", "Comment your answer", 4.f, sf::Color(200, 200, 255, 255)),
	//TopText("This program was fully", "human made", 8.f, sf::Color(200, 255, 200, 255)),
	//TopText("Please like/sub if you enjoy", "Videos daily", 13.5f, sf::Color(255, 200, 200, 255)),
	//TopText("Did your pick win?", "", 14.f, sf::Color(255, 200, 200, 255)),
	//TopText("Requests are appreciated", "Shorts released daily", 12.5f, sf::Color(255, 200, 200, 255)),
	//TopText("", "Who will win?", 3.5f, sf::Color(255, 255, 255, 255)),
	//TopText("", "", 9.f, sf::Color(255, 200, 200, 255)),
};
uint8_t current_top_text = 0;
float text_delay = 0.35;

const std::string top_text_string = "Who can fill the most?";
bool text_shadow = true;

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

bool CHANGE_BORDER_COLOR = false;
bool DYNAMIC_BORDER = false;
bool HAVE_BORDER_GRAD = false;

const uint16_t BORDER_THICKNESS = 8;
const uint8_t BORDER_OPACITY = 255;
uint8_t BORDER_GRAD_ALPHA = 60;

enum LeaderChangeEffect {
	NO_EFFECT,
	BOX_EFFECT,
	FLASH_EFFECT,
	BOTH_EFFECT,
};

const LeaderChangeEffect leader_change_effect = BOTH_EFFECT;

bool show_gourds = false; // In future make enum which top right decor and bottom right decor set to.
bool show_web = false;

// SOCCER
BallTexture BALL_TEXTURE = BALL_SOCCER;

// POWERUP
sf::Texture powerup_tier_textures[3] = {sf::Texture("media/bronzepu.png"), sf::Texture("media/silverpu.png"), sf::Texture("media/goldpu.png")};
sf::Image powerup_backer("media/goldpu.png");

uint32_t SEED = 1794337474;

const float POWERUP_SPAWN_RATE = 0.02f;
std::vector<PowerUp> POWERUP_OPTIONS = {
	PowerUp("Heal 25%", PU_HEALTH, 0, 0.0021, 2), 
	PowerUp("Heal 50%", PU_HEALTH, 1, 0.0042, 2), 
	PowerUp("Heal 100%", PU_HEALTH, 2, 0.0083, 2),
	
	PowerUp("Speed +25%", PU_SPEED, 0, 1.25, 6), 
	PowerUp("Speed +75%", PU_SPEED, 1, 1.75, 6), 
	PowerUp("Speed +150%", PU_SPEED, 2, 2.5, 6),
	
	PowerUp("Mass +25%", PU_MASS, 0, 1.25, 6), 
	PowerUp("Mass +50%", PU_MASS, 1, 1.5, 6), 
	PowerUp("Mass +100%", PU_MASS, 2, 2.0, 6),
};

bool hide_initial_powerups = true;

// DELAYS
float first_delay_time = 1.0f; 
bool first_delay = true;

const float second_delay_time = 1.0f;
bool second_delay = true;

const float end_delay_time = 2.0f;
bool end_delay = true;
bool repeat = false;

// CLOCK SOUND
bool clock_sound_playing = false;
sf::SoundBuffer clock_sound_buffer("media/clock.wav");

// --- END OF CONFIGURATION ---

sf::FloatRect border_rect;

sf::Music music("media/Peloc.mp3");

std::map<Target, sf::Texture> powerup_textures = {
	{PU_HEALTH, sf::Texture("media/health.png")},
	{PU_SPEED, sf::Texture("media/speed.png")},
	{PU_MASS, sf::Texture("media/mass.png")},
};

sf::Color powerup_tier_colors[3] = {sf::Color(198, 73, 0), sf::Color(198, 198, 198), sf::Color(255, 216, 0)};

bool HEALTH = false;

// https://freesound.org/people/Vogyik/sounds/874623/. 
sf::SoundBuffer crash_sound_buffer("media/crash.wav");

// https://freesound.org/people/volivieri/sounds/37157/ 
sf::SoundBuffer kick_sound_buffer("media/kick.wav");

// https://freesound.org/people/NovaSoundTechnology/sounds/198032
sf::SoundBuffer goal_sound_buffer("media/goal.wav");

// https://freesound.org/people/jeremysykes/sounds/341227/
sf::SoundBuffer powerup_sound_buffer("media/powerup.wav");

// https://freesound.org/people/Cyberios/sounds/145788/ 
sf::SoundBuffer death_sound_buffer("media/explosion3.wav");

// https://freesound.org/people/JimHurt/sounds/875793/

sf::Sound crash_sound(crash_sound_buffer);
sf::Sound kick_sound(kick_sound_buffer);
sf::Sound goal_sound(goal_sound_buffer);
sf::Sound powerup_sound(powerup_sound_buffer);
sf::Sound death_sound(death_sound_buffer);
sf::Sound clock_sound(clock_sound_buffer);

sf::Font courier("media/Courier.ttf");

sf::Texture soccer_ball_texture("media/soccerball.png");
sf::Texture pumpkin_ball_texture("media/pumpkin.png");

sf::Texture gourds_texture("media/gourds.png");
sf::Sprite gourds_sprite(gourds_texture);

sf::Texture web_texture("media/spiderweb.png");
sf::Sprite web_sprite(web_texture);

sf::Clock delta_clock;

float fastMax(float num1, float num2) {
	if (num1 >= num2) {
		return num1;
	}
	return num2;
}
float fastMin(float num1, float num2) {
	if (num1 <= num2) {
		return num1;
	}
	return num2;
}

std::vector<uint8_t>* generateRectGrad(uint16_t width, uint16_t height, uint16_t outline_width, uint16_t outline_height, sf::Color color_1, sf::Color color_2) {
	std::vector<uint8_t>* output = new std::vector<uint8_t>((width) * (height) * 4);
	for (uint16_t y = 0; y < outline_height; y++) {
		for (uint16_t x = 0; x < width; x++) {
			float percentile = (float)y/(float)outline_height;
			uint32_t pixel = (x + y * width) * 4;
			
			if (x < outline_width) {
				if (outline_width - x > outline_height - y) {
					percentile = (float)x/(float)outline_width;
				}
			}
			if (x > width - outline_width) {
				if (x - (width - outline_width) > outline_height - y) {
					percentile = 1 - (float)(x - (width - outline_width))/(float)(outline_width);
				}
			}
			(*output)[pixel + 0] = (uint8_t)((percentile * color_2.r + (1.f - percentile) * color_1.r));
			(*output)[pixel + 1] = (uint8_t)((percentile * color_2.g + (1.f - percentile) * color_1.g));
			(*output)[pixel + 2] = (uint8_t)((percentile * color_2.b + (1.f - percentile) * color_1.b));
			(*output)[pixel + 3] = (uint8_t)((percentile * color_2.a + (1.f - percentile) * color_1.a));
		}
	}
	for (uint16_t y = height - outline_height; y < height; y++) {
		for (uint16_t x = 0; x < width; x++) {
			float percentile = 1 - (float)(y - (height - outline_height))/(float)outline_height;
			uint32_t pixel = (x + y * width) * 4;
			if (x < outline_width) {
				if (x < height - y) {
					percentile = (float)x/(float)outline_width;
				}
			}
			if (x > width - outline_width) {
				if (width - x < height - y) {
					percentile = 1 - (float)(x - (width - outline_width))/(float)(outline_width);
				}
			}
			(*output)[pixel + 0] = (uint8_t)((percentile * color_2.r + (1.f - percentile) * color_1.r));
			(*output)[pixel + 1] = (uint8_t)((percentile * color_2.g + (1.f - percentile) * color_1.g));
			(*output)[pixel + 2] = (uint8_t)((percentile * color_2.b + (1.f - percentile) * color_1.b));
			(*output)[pixel + 3] = (uint8_t)((percentile * color_2.a + (1.f - percentile) * color_1.a));
		}
	}
	for (uint16_t x = 0; x < outline_width; x++) {
		for (uint16_t y = outline_height; y < height - outline_height; y++) {
			float percentile = (float)x/(float)outline_width;
			uint32_t pixel = (x + y * width) * 4;
			(*output)[pixel + 0] = (uint8_t)((percentile * color_2.r + (1.f - percentile) * color_1.r));
			(*output)[pixel + 1] = (uint8_t)((percentile * color_2.g + (1.f - percentile) * color_1.g));
			(*output)[pixel + 2] = (uint8_t)((percentile * color_2.b + (1.f - percentile) * color_1.b));
			(*output)[pixel + 3] = (uint8_t)((percentile * color_2.a + (1.f - percentile) * color_1.a));
		}
	}
	for (uint16_t x = width - outline_width; x < width; x++) {
		for (uint16_t y = outline_height; y < height - outline_height; y++) {
			float percentile = (float)(width - x)/(float)outline_width;
			uint32_t pixel = (x + y * width) * 4;
			(*output)[pixel + 0] = (uint8_t)((percentile * color_2.r + (1.f - percentile) * color_1.r));
			(*output)[pixel + 1] = (uint8_t)((percentile * color_2.g + (1.f - percentile) * color_1.g));
			(*output)[pixel + 2] = (uint8_t)((percentile * color_2.b + (1.f - percentile) * color_1.b));
			(*output)[pixel + 3] = (uint8_t)((percentile * color_2.a + (1.f - percentile) * color_1.a));
		}
	}

	return output;
}

std::vector<uint8_t>* generateGradient(uint16_t width, uint16_t height, sf::Color color_1, sf::Color color_2, bool vertical = true) {
	std::vector<uint8_t>* output = new std::vector<uint8_t>(width * height * 4);
	for (uint16_t y = 0; y < height; y++) {
		for (uint16_t x = 0; x < width; x++) {
			uint32_t pixel = (x + y * width) * 4;
			float percentile;
			if (vertical) {
				percentile = ((float)y/(float)height);
			} else {
				percentile = ((float)x/(float)width);
			}
			(*output)[pixel + 0] = (uint8_t)((percentile * color_2.r + (1.f - percentile) * color_1.r));
			(*output)[pixel + 1] = (uint8_t)((percentile * color_2.g + (1.f - percentile) * color_1.g));
			(*output)[pixel + 2] = (uint8_t)((percentile * color_2.b + (1.f - percentile) * color_1.b));
			(*output)[pixel + 3] = (uint8_t)((percentile * color_2.a + (1.f - percentile) * color_1.a));
		}
	}

	return output;
}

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
	
float ball_1_radius = 0;
float ball_2_radius = 0;

float ball_1_speed_factor = 0;
float ball_2_speed_factor = 0;

float ball_1_mass = 0;
float ball_2_mass = 0;

float ball_1_health = 0;
float ball_2_health = 0;

uint8_t game_over = 0;

sf::Text top_text_1(courier, top_texts[current_top_text].text_string_1, 54);
sf::Text top_text_2(courier, top_texts[current_top_text].text_string_2, 54);
sf::Text top_text_3(courier, "or", 64);
sf::Text top_text_color_1(courier, top_texts[current_top_text].text_string_2, 64);
sf::Text top_text_color_2(courier, top_texts[current_top_text].text_string_2, 64);

void resetScene(Scene* scene, std::mt19937& generator, bool full_reset = false) {
	top_text_1.setString(top_texts[current_top_text].text_string_1);
	top_text_2.setString(top_texts[current_top_text].text_string_2);
	if (show_ball_scores) {
		top_text_color_1.setString(color_strings[ball_2_color] + " [" + std::to_string(ball_2_score) + "]");
		top_text_color_2.setString(color_strings[ball_1_color] + " [" + std::to_string(ball_1_score) + "]");
	} else {
		top_text_color_1.setString(color_strings[ball_2_color]);
		top_text_color_2.setString(color_strings[ball_1_color]);
	}
	top_text_1.setFillColor(top_texts[current_top_text].text_color);
	top_text_2.setFillColor(top_texts[current_top_text].text_color);
	top_text_1.setOutlineColor(top_texts[current_top_text].text_color);
	top_text_2.setOutlineColor(top_texts[current_top_text].text_color);
	
	scene->balls = {};
	scene->powerups = {};

	uint16_t soccer_ball_at = 1;
	
	if (full_reset) {
		current_top_text = 0;
		
		scene->bottom_score = 0;
		scene->top_score = 0;
		scene->last_winner = 0;
	}
	
	/*std::cout << "Border rect x: " << border_rect.position.x << std::endl;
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
	
	 /*for (Ball* ball : scene->balls) {
		std::cout << color_strings[ball->color] << std::endl;
		std::cout << ball->x << std::endl;
		std::cout << ball->y << std::endl;
		std::cout << ball->d_x << std::endl;
		std::cout << ball->d_y << std::endl;
	}*/
}

struct EventText {
	sf::Text* text;
	float current_duration;
	float total_duration;
	sf::Vector2f text_pos;
	Ball* follow_ball;

	EventText(sf::Text* set_text, float set_total_duration, sf::Vector2f set_text_pos, Ball* set_follow_ball) {
		text = set_text;
		current_duration = 0;
		total_duration = set_total_duration;
		text_pos = set_text_pos;
		follow_ball = set_follow_ball;
	}
};

std::vector<EventText> event_texts = {};

sf::Color toRGBA(sf::Color prev_color, uint8_t a_val, bool saturate = false, uint8_t saturate_amount = 0) {
	if (saturate)
		return sf::Color(fastMin(255, prev_color.r + saturate_amount), fastMin(255, prev_color.g + saturate_amount), fastMin(255, prev_color.b + saturate_amount), a_val);
	else
		return sf::Color(prev_color.r, prev_color.g, prev_color.b, a_val);
}

std::vector<uint8_t> converted_table_results;
std::vector<uint8_t> converted_matches_played;
uint16_t last_result_updated_1 = 0;
uint16_t last_result_updated_2 = 0;

void convertTableResult() {
	converted_matches_played.clear();
	converted_table_results.clear();
	converted_matches_played.resize(table_colors.size(), 255);
	converted_table_results.resize(table_colors.size() * (table_colors.size() + 1), 255);
	
	for (auto match : table_results) {
		std::tuple<BallColor, BallColor> match_sides = match.first;
		BallColor match_color_1 = std::get<0>(match_sides);
		BallColor match_color_2 = std::get<1>(match_sides);

		uint16_t row = std::find(table_colors.begin(), table_colors.end(), match_color_1) - table_colors.begin();
		uint16_t column = std::find(table_colors.begin(), table_colors.end(), match_color_2) - table_colors.begin();
		
		if (converted_table_results[(table_colors.size()) + (row * (table_colors.size() + 1))] == 255) {
			converted_table_results[(table_colors.size()) + (row * (table_colors.size() + 1))] = 0;
			converted_matches_played[row] = 0;
		}
		if (converted_table_results[(table_colors.size()) + (column * (table_colors.size() + 1))] == 255) {
			converted_table_results[(table_colors.size()) + (column * (table_colors.size() + 1))] = 0;
			converted_matches_played[column] = 0;
		}
		if (converted_table_results[column + row * (table_colors.size() + 1)] == 255) {
			converted_table_results[column + row * (table_colors.size() + 1)] = 0;
		}
		if (converted_table_results[row + column * (table_colors.size() + 1)] == 255) {
			converted_table_results[row + column * (table_colors.size() + 1)] = 0;
		}

		if (match.second == 1) {
			converted_table_results[(table_colors.size()) + (row * (table_colors.size() + 1))]++;
			converted_table_results[column + row * (table_colors.size() + 1)]++;
		} else {
			converted_table_results[(table_colors.size()) + (column * (table_colors.size() + 1))]++;
			converted_table_results[row + column * (table_colors.size() + 1)]++;
		}
		converted_matches_played[column]++;
		converted_matches_played[row]++;

		last_result_updated_1 = row + column * (table_colors.size() + 1);
		last_result_updated_2 = column + row * (table_colors.size() + 1);
	}
}

int main(int argc, char** argv) {
	getBallValues(MATCH_TYPE, ball_1_color, &ball_1_radius, &ball_1_speed_factor, &ball_1_mass, &ball_1_health);
	getBallValues(MATCH_TYPE, ball_2_color, &ball_2_radius, &ball_2_speed_factor, &ball_2_mass, &ball_2_health);
	
	if (argc > 1) {
		SEED = std::stoi(argv[1]);
	}
	std::cout << "SEED: " << SEED << std::endl;

	sf::Sprite powerup_tier_sprites[] = {sf::Sprite(powerup_tier_textures[0]), sf::Sprite(powerup_tier_textures[1]), sf::Sprite(powerup_tier_textures[2])};

	std::map<Target, sf::Sprite*> powerup_sprites = {};
	
	for (int i = 0; i != PU_END; i++) {
		powerup_sprites.insert_or_assign(static_cast<Target>(i), new sf::Sprite(powerup_textures[static_cast<Target>(i)]));
	}
	
	sf::ContextSettings settings;
	settings.antiAliasingLevel = 8;

	sf::RenderWindow window(sf::VideoMode({WIDTH, HEIGHT}), "Game", sf::Style::Default, sf::State::Windowed, settings);

	float current_time_progress = 0.f;
	float total_game_duration = 0.f;
	
	uint8_t top_text_alpha = 255.f;

	sf::CircleShape ball(5.f, 40);

	sf::CircleShape soccer_ball(50.f, 40);
	soccer_ball_texture.setSmooth(true);
	pumpkin_ball_texture.setSmooth(true);	
	gourds_texture.setSmooth(true);
	web_texture.setSmooth(true);	

	switch (BALL_TEXTURE) {
		case BALL_SOCCER:	
			soccer_ball.setTexture(&soccer_ball_texture);
			break;
		case BALL_PUMPKIN:
			soccer_ball.setTexture(&pumpkin_ball_texture);
			break;
	}
	sf::RectangleShape goal({GOAL_WIDTH * 2.f, BORDER_THICKNESS});

	sf::CircleShape border(border_width/2.f, border_sides);
	border.setFillColor(sf::Color(0, 0, 0, 0));
	
	sf::Color border_color = {255, 255, 255, BORDER_OPACITY};
	border.setOutlineColor(border_color);

	border.setOutlineThickness(BORDER_THICKNESS);
	border.setPosition(border_top_left);
	border_rect = border.getGlobalBounds();
	std::cout << border_rect.position.x << std::endl;	
	
	std::vector<uint8_t>* drawn_scene_data = new std::vector<uint8_t>(border_rect.size.x * border_rect.size.y * 4);
	std::vector<uint8_t>* drawn_owners = new std::vector<uint8_t>(border_rect.size.x * border_rect.size.y);
	
	sf::Texture drawn_scene_texture({(uint32_t)(border_rect.size.x - BORDER_THICKNESS*2), (uint32_t)(border_rect.size.y - BORDER_THICKNESS*2)});
	drawn_scene_texture.update(drawn_scene_data->data());
	drawn_scene_texture.setSmooth(true);

	sf::Sprite drawn_scene(drawn_scene_texture);
	drawn_scene.setPosition(border_top_left);
	
	sf::RectangleShape delay_cover({WIDTH, HEIGHT});
	delay_cover.setFillColor(sf::Color(255, 255, 255, 160));
	
	sf::RectangleShape health_bar({10, 10});
	health_bar.setFillColor(sf::Color(0, 0, 0, 255));
	health_bar.setOutlineColor({255, 255, 255});
	health_bar.setOutlineThickness(3);
	
	sf::RectangleShape draw_share_bar({border_rect.size.x, 50});
	sf::RectangleShape draw_share_bar_c1({border_rect.size.x, 50});
	sf::RectangleShape draw_share_bar_c2({border_rect.size.x, 50});
	
	sf::Text draw_share_percent_text(courier, "0", 40);
	draw_share_percent_text.setStyle(sf::Text::Bold);

	float table_box_size = 70.f;
	
	sf::CircleShape draw_share_text_pointer(15.f, 3); // Triangle.
	draw_share_text_pointer.setFillColor(sf::Color(255, 255, 255, 255));
	
	sf::RectangleShape draw_share_text_switch_rect({15.f, 50.f}); 
	draw_share_text_switch_rect.setFillColor(sf::Color(255, 255, 255, 100));
	draw_share_text_switch_rect.setOutlineThickness(1.f);
	draw_share_text_switch_rect.setOutlineColor(sf::Color(255, 255, 255, 255));

	sf::RectangleShape filled_in_health_bar({10, 10});

	sf::RectangleShape line_part({14, 8});
	
	sf::Text health_bar_amount(courier, "0", 18);
	health_bar_amount.setStyle(sf::Text::Bold);

	sf::Text total_energy_text(courier, "0", 20);
	sf::Text timer_text(courier, "1", 80);
	
	top_text_1.setStyle(sf::Text::Bold | sf::Text::Underlined);
	// top_text_1.setStyle(sf::Text::Bold);
	top_text_1.setOutlineColor({255, 255, 255, 255});
	top_text_1.setFillColor({255, 255, 255, 255});
	//top_text_1.setOutlineThickness(0.2f);
	
	top_text_2.setStyle(sf::Text::Bold | sf::Text::Underlined);
	// top_text_2.setStyle(sf::Text::Bold);
	top_text_2.setOutlineColor({255, 255, 255, 255});
	top_text_2.setFillColor({255, 255, 255, 255});
	//top_text_2.setOutlineThickness(0.2f);
	
	top_text_3.setStyle(sf::Text::Bold);
	// top_text_3.setStyle(sf::Text::Bold);
	top_text_3.setOutlineColor({255, 255, 255, 255});
	top_text_3.setFillColor({255, 255, 255, 255});
	//top_text_3.setOutlineThickness(0.2f);
	
	top_text_color_1.setStyle(sf::Text::Bold);
	// top_text_color_1.setStyle(sf::Text::Bold);
	top_text_color_1.setOutlineColor({255, 255, 255, 255});
	top_text_color_1.setFillColor({255, 255, 255, 255});
	top_text_color_1.setOutlineThickness(0.8f);
	top_text_color_1.setString(color_strings[ball_2_color]);
	
	top_text_color_2.setStyle(sf::Text::Bold);
	// top_text_color_2.setStyle(sf::Text::Bold);
	top_text_color_2.setOutlineColor({255, 255, 255, 255});
	top_text_color_2.setFillColor({255, 255, 255, 255});
	top_text_color_2.setOutlineThickness(0.8f);
	top_text_color_2.setString(color_strings[ball_1_color]);

	/*sf::Text top_text_shadow(courier, top_text_string, 60);
		// top_text_shadow.setStyle(sf::Text::Bold | sf::Text::Underlined);
		top_text_shadow.setStyle(sf::Text::Bold);
		top_text_shadow.setOutlineColor({255, 255, 255, 30});
		top_text_shadow.setFillColor({255, 255, 255, 30});
		top_text_shadow.setOutlineThickness(2.5f);
	*/

	sf::Text soccer_score_text(courier, "0", 50);
	soccer_score_text.setStyle(sf::Text::Bold);
	sf::Text game_winner_text(courier, "0", 80);
	game_winner_text.setStyle(sf::Text::Bold);
	sf::Text game_subscriber_text(courier, "0", 40);
	game_subscriber_text.setStyle(sf::Text::Bold);
	
	sf::Text ball_table_text(courier, "0", 35);
	ball_table_text.setStyle(sf::Text::Bold | sf::Text::Underlined);
	
	sf::Text vert_ball_table_text(courier, "0", 35);
	
	sf::Text results_ball_table_text(courier, "0", 35);
	results_ball_table_text.setStyle(sf::Text::Bold | sf::Text::Underlined);
	
	sf::Text total_draw_time_remaining(courier, "0", 60);
	total_draw_time_remaining.setStyle(sf::Text::Bold);
	
	sf::RectangleShape table_box({table_box_size, table_box_size});
	table_box.setFillColor({0, 0, 0, 0});
	table_box.setOutlineColor({255, 255, 255, 255});
	table_box.setOutlineThickness(1.f);

	sf::Text table_box_element(courier, "0", 22);
	table_box_element.setStyle(sf::Text::Bold);
	
	sf::Text table_end_result(courier, "5 wins to advance", 46);
	table_end_result.setStyle(sf::Text::Bold);
	sf::Text table_end_result_2(courier, "Who are you rooting for?", 46);
	table_end_result_2.setStyle(sf::Text::Bold);

	music.setLooping(true);
	
	sf::Texture bottom_area_grad_text({border_rect.size.x, 175});
	std::vector<uint8_t>* temp_grad = generateGradient(border_rect.size.x, 175, {0, 0, 0, 0},  toRGBA(ball_colors[ball_1_color], 150));
	bottom_area_grad_text.update(temp_grad->data());
	delete temp_grad;

	sf::Sprite bottom_area_grad(bottom_area_grad_text);

	uint32_t total_soccer_kicks = 0;
	
	sf::Texture top_area_grad_text({border_rect.size.x, 175});
	temp_grad = generateGradient(border_rect.size.x, 175, toRGBA(ball_colors[ball_2_color], 150), {0, 0, 0, 0});
	top_area_grad_text.update(temp_grad->data());
	delete temp_grad;
	
	sf::Sprite top_area_grad(top_area_grad_text);
	
	sf::Texture left_outer_grad_text({(uint32_t)border_rect.size.x + 50, (uint32_t)border_rect.size.y + 50});
	
	sf::Sprite left_outer_grad(left_outer_grad_text);
	
	left_outer_grad.setPosition({border_rect.position.x - 25, border_rect.position.y - 25});
	
	// Setting for HEALTH 
	HEALTH = MATCH_TYPE == DUEL || MATCH_TYPE == POWERUP || MATCH_TYPE == DRAW;

	std::mt19937* generator = new std::mt19937(SEED);

	// Maybe make a new struct called scene_config or something and load these values in so its not as messy. But not much need right now.
	Scene* scene = new Scene(WIDTH, HEIGHT, ball_2_color, ball_1_color, border_rect, BORDER_THICKNESS, &crash_sound, &kick_sound, &goal_sound, &powerup_sound, &death_sound, HEALTH, MATCH_TYPE, GOAL_WIDTH, POWERUP_SPAWN_RATE, &POWERUP_OPTIONS, initial_acceleration, hide_initial_powerups, ball_initial_speed, drawn_scene_data, drawn_owners, true, generator);
	
	gourds_sprite.setScale({0.3f, 0.3f});
	gourds_sprite.setPosition({border_rect.position.x + border_rect.size.x - 190, border_rect.position.y + border_rect.size.y - 90});
	
	web_sprite.setScale({0.3f, 0.3f});
	web_sprite.setPosition({border_rect.position.x + border_rect.size.x - 108, border_rect.position.y + border_rect.size.y});
	
	draw_share_bar.setPosition({border_rect.position.x, border_rect.position.y + border_rect.size.y + 30});
	draw_share_bar_c1.setPosition({border_rect.position.x, border_rect.position.y + border_rect.size.y + 30});
	draw_share_bar_c2.setPosition({border_rect.position.x, border_rect.position.y + border_rect.size.y + 30});
	
	draw_share_bar_c1.setFillColor(ball_colors[ball_2_color]);
	draw_share_bar_c2.setFillColor(ball_colors[ball_1_color]);
	
	resetScene(scene, *generator, true);
	drawn_scene_texture.update(drawn_scene_data->data());
	
	uint8_t last_leader = 0;

	float leader_change_occurred_time = 0.f;
	float goal_scored_occurred_time = 10.f;
	
	convertTableResult();

	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
				window.close();
				return 0;
			}
			if (const auto* key_pressed = event->getIf<sf::Event::KeyPressed>()) {
				if (key_pressed->scancode == sf::Keyboard::Scancode::Enter) {
					first_delay = true;
					first_delay_time = 0.5f;

					second_delay = true;
					current_time_progress = 0.f;
					total_game_duration = 0.f;

					total_soccer_kicks = 0;
					resetScene(scene, *generator, true);
					
					game_over = 0;

					drawn_scene_texture.update(drawn_scene_data->data());
					
					break;
				}
			}
		}

		window.clear();

		/*if (this_ball->color == BLUE)
			ball.setFillColor({0, 0, (uint8_t)(105.5 + 50 * (this_ball->health))});	
		if (this_ball->color == RED)
			ball.setFillColor({(uint8_t)(105.5 + 50 * (this_ball->health)), 0, 0});	
		*/
      	
		if (!clock_sound_playing && draw_total_time - total_game_duration < 5 && draw_total_time - total_game_duration > 0.05) {
			clock_sound.play();
			clock_sound_playing = true;
		} else {
			if (clock_sound_playing) {
				if (draw_total_time - total_game_duration < 0.05 || draw_total_time - total_game_duration > 5) {
					clock_sound.stop();
					clock_sound_playing = false;
				}
			}
		}

		if (MATCH_TYPE == SOCCER) {
			uint8_t set_alpha = (uint8_t)((float)(150.f + (100.f * std::sin(goal_scored_occurred_time * 10.f))/(std::pow(goal_scored_occurred_time, 3.f) + 3)));
			std::vector<uint8_t>* temp_grad = generateGradient(border_rect.size.x, 175, {0, 0, 0, 0},  toRGBA(ball_colors[ball_1_color], set_alpha));
			bottom_area_grad_text.update(temp_grad->data());
			delete temp_grad;
			
			temp_grad = generateGradient(border_rect.size.x, 175, toRGBA(ball_colors[ball_2_color], set_alpha), {0, 0, 0, 0});
			top_area_grad_text.update(temp_grad->data());
			delete temp_grad;

			top_area_grad.setPosition({border_rect.position.x, border_rect.position.y});
			window.draw(top_area_grad);
			
			bottom_area_grad.setPosition({border_rect.position.x, border_rect.position.y + border_rect.size.y - 175});
			window.draw(bottom_area_grad);
			
			line_part.setFillColor(ball_colors[ball_2_color]);
			goal.setFillColor(ball_colors[ball_2_color]);
			for (float x = BORDER_THICKNESS; x < border_rect.size.x; x += 40.f) {
				line_part.setPosition({x + border_rect.position.x, border_rect.position.y + border_rect.size.y/2.f - 8.f});
				window.draw(line_part);
			}
			goal.setPosition({border_rect.position.x + border_rect.size.x/2.f - GOAL_WIDTH, border_rect.position.y});
			window.draw(goal);
			
			line_part.setFillColor(ball_colors[ball_1_color]);
			goal.setFillColor(ball_colors[ball_1_color]);
			for (float x = BORDER_THICKNESS; x < border_rect.size.x; x += 40.f) {
				line_part.setPosition({x + border_rect.position.x, border_rect.position.y + border_rect.size.y/2.f + 8.f});
				window.draw(line_part);
			}
			goal.setPosition({border_rect.position.x + border_rect.size.x/2.f - GOAL_WIDTH, border_rect.position.y + border_rect.size.y - BORDER_THICKNESS});
			window.draw(goal);
		}
		
		sf::FloatRect temp_text_rect = top_text_1.getGlobalBounds();
		float top_text_width = temp_text_rect.size.x;
		
		// TOP TEXT
		if (game_over == 0) {
			if (!top_texts[current_top_text].has_both) {
				top_text_1.setPosition({WIDTH/2.f - top_text_width/2.f, 295.f});
				window.draw(top_text_1);
			} else {
				top_text_1.setPosition({WIDTH/2.f - top_text_width/2.f, 260.f});
				temp_text_rect = top_text_2.getGlobalBounds();
				top_text_width = temp_text_rect.size.x;
				top_text_2.setPosition({WIDTH/2.f - top_text_width/2.f, 335.f});
				window.draw(top_text_1);
				window.draw(top_text_2);
			}
			if (top_texts[current_top_text].show_colors) {
				top_text_color_1.setFillColor(toRGBA(ball_colors[ball_2_color], top_text_alpha));
				top_text_color_1.setOutlineColor(toRGBA(ball_colors[ball_2_color], top_text_alpha));
				temp_text_rect = top_text_color_1.getGlobalBounds();
				float temp_size_1 = temp_text_rect.size.x;
				
				top_text_color_2.setFillColor(toRGBA(ball_colors[ball_1_color], top_text_alpha));
				top_text_color_2.setOutlineColor(toRGBA(ball_colors[ball_1_color], top_text_alpha));
				
				top_text_3.setFillColor(toRGBA({255, 255, 255}, top_text_alpha));
				top_text_3.setOutlineColor(toRGBA({255, 255, 255}, top_text_alpha));
				
				temp_text_rect = top_text_color_2.getGlobalBounds();
				float temp_size_2 = temp_text_rect.size.x;
				float temp_size_3 = top_text_3.getGlobalBounds().size.x;
				
				float word_spacing = 50.f;

				/*
				top_text_color_1.setPosition({border_rect.position.x + border_rect.size.x/2.f - (temp_size_3/2.f + word_spacing + temp_size_1), 255.f});
				window.draw(top_text_color_1);
				
				top_text_color_2.setPosition({border_rect.position.x + border_rect.size.x/2.f + temp_size_3/2.f + word_spacing, 255.f});
				window.draw(top_text_color_2);
				
				top_text_3.setPosition({border_rect.position.x + border_rect.size.x/2.f - temp_size_3/2.f, 255.f});
				window.draw(top_text_3);
				*/
				
				/*
				top_text_color_1.setPosition({border_rect.position.x + border_rect.size.x/2.f - (temp_size_3/2.f + word_spacing + temp_size_1), 255.f});
				window.draw(top_text_color_1);
				
				top_text_color_2.setPosition({border_rect.position.x + border_rect.size.x/2.f + temp_size_3/2.f + word_spacing, 255.f});
				window.draw(top_text_color_2);
				
				top_text_3.setPosition({border_rect.position.x + border_rect.size.x/2.f - temp_size_3/2.f, 255.f});
				window.draw(top_text_3);
				*/

				float total_size = temp_size_1 + temp_size_2 + temp_size_3 + (word_spacing * 2.f);

				top_text_color_1.setPosition({border_rect.position.x + border_rect.size.x/2.f - total_size/2.f, 325.f});
				window.draw(top_text_color_1);
				
				top_text_color_2.setPosition({border_rect.position.x + border_rect.size.x/2.f - total_size/2.f + (temp_size_1 + word_spacing * 2.f + temp_size_3), 325.f});
				window.draw(top_text_color_2);
				
				top_text_3.setPosition({border_rect.position.x + border_rect.size.x/2.f - total_size/2.f + (temp_size_1 + word_spacing), 325.f});
				window.draw(top_text_3);
			/*	
				temp_text_rect = top_text_2.getGlobalBounds();
				top_text_width = temp_text_rect.size.x;
			*/
			}
		}
				
		// GAME DRAWING	
		if (game_over == 0 || !end_of_game_screen || end_delay_time >= current_time_progress) {
			window.draw(border);
			if (MATCH_TYPE == DRAW) {
				window.draw(drawn_scene);
			}
			for (Ball* this_ball : scene->balls) {
				if (!this_ball->display && total_game_duration - this_ball->time_of_death > this_ball->radius/death_anim_factor)
					continue;
				if (this_ball->display) {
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
						if (this_ball->color == WHITE) {
							health_bar.setOutlineColor({0, 0, 0, 255});
							health_bar.setFillColor({50, 50, 50, 255});
						} else {
							health_bar.setOutlineColor({255, 255, 255, 255});
							health_bar.setFillColor({0, 0, 0, 255});
						}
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
					if (MATCH_TYPE == POWERUP) {
						PowerUp* prev_powerup = std::get<1>(this_ball->current_powerup); 
						
						if (prev_powerup != nullptr) {
							float health_bar_width = this_ball->radius*(0.9f);
							float health_bar_height = this_ball->radius*(0.3f);
							health_bar.setPosition({(float)this_ball->x + this_ball->radius - (health_bar_width*0.5f), (float)(HEIGHT - this_ball->y) + this_ball->radius - (this_ball->radius*0.6f + health_bar_height/2.f)});	
							health_bar.setSize({health_bar_width, health_bar_height});
							window.draw(health_bar);
						/*	
							powerup_sprites[prev_powerup->target]->setPosition({(float)this_ball->x + this_ball->radius - (health_bar_width*0.5f) - 16.f, (float)(HEIGHT - this_ball->y) + this_ball->radius - (this_ball->radius*0.6f + health_bar_height)});
							window.draw(*(powerup_sprites[prev_powerup->target]));
						*/	
							health_bar_width *= ((float)std::get<0>(this_ball->current_powerup)/(float)prev_powerup->duration);
							filled_in_health_bar.setPosition({(float)this_ball->x + this_ball->radius - (health_bar_width*0.5f), (float)(HEIGHT - this_ball->y) + this_ball->radius - (this_ball->radius*0.6f + health_bar_height/2.f)});	
							filled_in_health_bar.setSize({health_bar_width, health_bar_height});
							filled_in_health_bar.setFillColor({(uint8_t)(255 - ball_colors[this_ball->color].r), (uint8_t)(255 - ball_colors[this_ball->color].g), (uint8_t)(255 - ball_colors[this_ball->color].b)});
							window.draw(filled_in_health_bar);
						}
					}
				} else {
					ball.setPosition({(float)this_ball->x, (float)(HEIGHT - this_ball->y)});
					ball.setRadius(this_ball->radius);
					ball.setFillColor(toRGBA(ball_colors[this_ball->color], 255 * (this_ball->radius/death_anim_factor - (total_game_duration - this_ball->time_of_death)), true, 255 * ((total_game_duration - this_ball->time_of_death) - this_ball->radius/death_anim_factor)));
					window.draw(ball);
				}
			}
			if (MATCH_TYPE == DRAW) {
				window.draw(draw_share_bar);
				float intermediary_point = border_rect.size.x * scene->total_color_2/(scene->total_color_1 + scene->total_color_2);
				draw_share_bar_c1.setSize({intermediary_point, 50.f});
				window.draw(draw_share_bar_c1);
				
				draw_share_bar_c2.setSize({border_rect.size.x - intermediary_point, 50.f});
				draw_share_bar_c2.setPosition({border_rect.position.x + intermediary_point, border_rect.position.y + border_rect.size.y + 30});
				window.draw(draw_share_bar_c2);
				
				if (scene->total_color_1 > scene->total_color_2) {
					draw_share_percent_text.setFillColor(ball_colors[ball_1_color]);
					draw_share_percent_text.setString("+" + formatNumber(((float)(scene->total_color_1)/(scene->total_color_1 + scene->total_color_2) - 0.5f) * 200.f, 1, false) + "%");
					
					draw_share_text_pointer.setFillColor(ball_colors[ball_1_color]);
					if (last_leader != 1) {
						last_leader = 1;	
						leader_change_occurred_time = 0.f;	
					} 
				} else if (scene->total_color_1 < scene->total_color_2) {
					draw_share_percent_text.setFillColor(ball_colors[ball_2_color]);
					draw_share_percent_text.setString("+" + formatNumber(((float)(scene->total_color_2)/(scene->total_color_1 + scene->total_color_2) - 0.5f) * 200.f, 1, false) + "%");
					
					draw_share_text_pointer.setFillColor(ball_colors[ball_2_color]);
					if (last_leader != 2) {
						last_leader = 2;	
						leader_change_occurred_time = 0.f;	
					} 
				} else {
					draw_share_percent_text.setFillColor({200, 200, 200});
					draw_share_percent_text.setString("0%");
					
					draw_share_text_pointer.setFillColor({200, 200, 200});
				
					last_leader = 0.f;	
				}
			
				temp_text_rect = draw_share_percent_text.getGlobalBounds();
				draw_share_percent_text.setPosition({border_rect.position.x + intermediary_point - temp_text_rect.size.x/2.f, border_rect.position.y + border_rect.size.y + 120});
				draw_share_text_pointer.setPosition({border_rect.position.x + intermediary_point - 15.f, border_rect.position.y + border_rect.size.y + 90});

				window.draw(draw_share_text_pointer);
				window.draw(draw_share_percent_text);
				
				window.draw(left_outer_grad);
			
				if (leader_change_effect == BOX_EFFECT) {
					if (leader_change_occurred_time < 1.5f) {
						draw_share_text_switch_rect.setPosition(temp_text_rect.position);
						draw_share_text_switch_rect.setSize(temp_text_rect.size);
						draw_share_text_switch_rect.setFillColor(sf::Color(255, 255, 255, (uint8_t)((float)(100.f * (1.5f - leader_change_occurred_time)))));
						window.draw(draw_share_text_switch_rect);
					}
				}
				if (leader_change_effect == BOTH_EFFECT) {
					if (leader_change_occurred_time < 1.5f) {
						draw_share_text_switch_rect.setPosition({temp_text_rect.position.x, temp_text_rect.position.y + temp_text_rect.size.y + 6});
						draw_share_text_switch_rect.setSize({temp_text_rect.size.x, 1});
						draw_share_text_switch_rect.setFillColor(sf::Color(255, 255, 255, (uint8_t)((float)(100.f * (1.5f - leader_change_occurred_time)))));
						draw_share_text_switch_rect.setOutlineColor(sf::Color(255, 255, 255, (uint8_t)((float)(100.f * (1.5f - leader_change_occurred_time)))));
						window.draw(draw_share_text_switch_rect);
					}
				}
			}
			if (TIMED) {
				//total_draw_time_remaining.setString(std::to_string((uint16_t)std::ceil(draw_total_time - total_game_duration)));
				if (draw_total_time - total_game_duration < 0.05) {
					total_draw_time_remaining.setString("0.00");
				} else {
					if (draw_total_time - total_game_duration < 5.f) {
						total_draw_time_remaining.setString(formatNumber(draw_total_time - total_game_duration, 2, false));
					} else {
						total_draw_time_remaining.setString(std::to_string((uint16_t)std::ceil(draw_total_time - total_game_duration)));
					}
				}
				if (draw_total_time - total_game_duration < 5.f) {
					total_draw_time_remaining.setFillColor({255, 0, 0, 255});
				} else {
					total_draw_time_remaining.setFillColor({255, 255, 255, 255});
				}
				temp_text_rect = total_draw_time_remaining.getGlobalBounds();

				total_draw_time_remaining.setPosition({border_rect.position.x + border_rect.size.x/2.f - temp_text_rect.size.x/2.f, border_rect.position.y - 90});
				window.draw(total_draw_time_remaining);
			}
		}
		sf::Time temp_dt = delta_clock.restart();
		
		current_time_progress += temp_dt.asSeconds();
		if (TIMED && total_game_duration > draw_total_time && game_over == 0) {
			if (MATCH_TYPE == DRAW) {
				if (scene->total_color_1 > scene->total_color_2) {
					game_over = 1;
					table_results.insert_or_assign({ball_1_color, ball_2_color}, 1);
				}
				else if (scene->total_color_1 < scene->total_color_2) {
					game_over = 2;
					table_results.insert_or_assign({ball_1_color, ball_2_color}, 2);
				}
				convertTableResult();
			}
			if (MATCH_TYPE == SOCCER) {
				if (scene->top_score > scene->bottom_score) {
					game_over = 2;
				}
				else if (scene->top_score < scene->bottom_score) {
					game_over = 1;
				} else {
					game_over = 3;
				}
			}
		}
		/*if (total_game_duration > 24.f) { // Preventing overly long games.
			first_delay = true;
			first_delay_time = 0.5f;

			second_delay = true;
			current_time_progress = 0.f;
			total_game_duration = 0.f;

			total_soccer_kicks = 0;
			resetScene(scene, true);
			drawn_scene_texture.update(drawn_scene_data->data());
		}*/
		
		if (first_delay) {
			if (current_time_progress > first_delay_time) {
				first_delay = false;
				current_time_progress = 0.f;
				//music.play();
				//start_sound.play();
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
				if (CHANGE_BORDER_COLOR) {
					if (MATCH_TYPE == DRAW && DYNAMIC_BORDER) {
						border_color = {
							(uint8_t)((ball_colors[ball_1_color].r * 0.5f + ball_colors[ball_2_color].r * 0.5f)), 
							(uint8_t)((ball_colors[ball_1_color].g * 0.5f + ball_colors[ball_2_color].g * 0.5f)), 
							(uint8_t)((ball_colors[ball_1_color].b * 0.5f + ball_colors[ball_2_color].b * 0.5f)),
						};
						if (HAVE_BORDER_GRAD) {
							temp_grad = generateRectGrad(border_rect.size.x + 50, border_rect.size.y + 50, 25, 25, {0, 0, 0, 0}, toRGBA(border_color, BORDER_GRAD_ALPHA));
							left_outer_grad_text.update(temp_grad->data());
							delete temp_grad;
						}
						border.setOutlineColor(toRGBA(border_color, BORDER_OPACITY));	
					} else {
						border_color = {
							(uint8_t)((ball_colors[ball_1_color].r)/2.f), 
							(uint8_t)((ball_colors[ball_1_color].g)/2.f), 
							(uint8_t)((ball_colors[ball_1_color].b)/2.f),
						};

						border.setOutlineColor(toRGBA(border_color, BORDER_OPACITY));	
					}
				}
			}
		} else {
			if (current_time_progress >= d_t) {
				uint16_t i = 0;
				while (i < event_texts.size()) {
					event_texts[i].current_duration += d_t;
					if (event_texts[i].current_duration >= event_texts[i].total_duration) {
						event_texts.erase(event_texts.begin() + i);
					} else {
						i++;
					}
				}
				BackSend received_info;

				if (game_over == 0) {	
					received_info = scene->advanceScene(d_t);
					
					if (MATCH_TYPE == SOCCER) {
						if (received_info.collision_with_soccer_ball != 0) {
							leader_change_occurred_time = 0.f;
							last_leader = 1;
						}
						if (received_info.end_result) {
							goal_scored_occurred_time = 0.f;
						}
						total_soccer_kicks++;
					}
					
					/*std::cout << "total_game_duration: " << total_game_duration << std::endl;
					for (Ball* ball : scene->balls) {
						std::cout << color_strings[ball->color] << std::endl;
						std::cout << ball->x << std::endl;
						std::cout << ball->y << std::endl;
						std::cout << ball->d_x << std::endl;
						std::cout << ball->d_y << std::endl;
					}*/
					
					if (MATCH_TYPE == DRAW) {
						drawn_scene_texture.update(drawn_scene_data->data());
					}
					if (CHANGE_BORDER_COLOR) {
						if (MATCH_TYPE == DRAW && DYNAMIC_BORDER) {
							float temp_square_c1 = std::pow(scene->total_color_1/10000.f, 3);
							float temp_square_c2 = std::pow(scene->total_color_2/10000.f, 3);
							float share_1 = temp_square_c1/(temp_square_c1 + temp_square_c2);
							float share_2 = temp_square_c2/(temp_square_c1 + temp_square_c2);
							
							/*float share_1 = (float)scene->total_color_1/(scene->total_color_1 + scene->total_color_2);
							float share_2 = (float)scene->total_color_2/(scene->total_color_1 + scene->total_color_2);*/
							if ((leader_change_effect == FLASH_EFFECT || leader_change_effect == BOTH_EFFECT) && ((last_leader != 0 && leader_change_occurred_time < 1.5f))) {
								border_color = {
									(uint8_t)fastMin((ball_colors[ball_1_color].r * share_1 + ball_colors[ball_2_color].r * share_2) + 100.f * (1.5f - leader_change_occurred_time), 255), 
									(uint8_t)fastMin((ball_colors[ball_1_color].g * share_1 + ball_colors[ball_2_color].g * share_2) + 100.f * (1.5f - leader_change_occurred_time), 255), 
									(uint8_t)fastMin((ball_colors[ball_1_color].b * share_1 + ball_colors[ball_2_color].b * share_2) + 100.f * (1.5f - leader_change_occurred_time), 255), 
								};
							} else {
								border_color = {
									(uint8_t)((ball_colors[ball_1_color].r * share_1 + ball_colors[ball_2_color].r * share_2)), 
									(uint8_t)((ball_colors[ball_1_color].g * share_1 + ball_colors[ball_2_color].g * share_2)), 
									(uint8_t)((ball_colors[ball_1_color].b * share_1 + ball_colors[ball_2_color].b * share_2)),
								};
							}
							if (HAVE_BORDER_GRAD) {
								temp_grad = generateRectGrad(border_rect.size.x + 50, border_rect.size.y + 50, 25, 25, {0, 0, 0, 0}, toRGBA(border_color, BORDER_GRAD_ALPHA));
								left_outer_grad_text.update(temp_grad->data());
								delete temp_grad;
							}
						} else {
							if ((leader_change_effect == FLASH_EFFECT || leader_change_effect == BOTH_EFFECT) && ((goal_scored_occurred_time < 1.f))) {
								border_color = {
									(uint8_t)fastMin((ball_colors[ball_1_color].r * fastAbs((float)std::cos(total_game_duration/6.f)) + ball_colors[ball_2_color].r * fastAbs((float)std::sin(total_game_duration/6.f)))/2.f + 150.f * (float)(1.f - goal_scored_occurred_time), 255), 
									(uint8_t)fastMin((ball_colors[ball_1_color].g * fastAbs((float)std::cos(total_game_duration/6.f)) + ball_colors[ball_2_color].g * fastAbs((float)std::sin(total_game_duration/6.f)))/2.f + 150.f * (float)(1.f - goal_scored_occurred_time), 255), 
									(uint8_t)fastMin((ball_colors[ball_1_color].b * fastAbs((float)std::cos(total_game_duration/6.f)) + ball_colors[ball_2_color].b * fastAbs((float)std::sin(total_game_duration/6.f)))/2.f + 150.f * (float)(1.f - goal_scored_occurred_time), 255), 
								};
							} else { 
								if ((leader_change_effect == FLASH_EFFECT || leader_change_effect == BOTH_EFFECT) && ((last_leader != 0 && leader_change_occurred_time < 0.75f))) {
									border_color = {
										(uint8_t)fastMin((ball_colors[ball_1_color].r * fastAbs((float)std::cos(total_game_duration/6.f)) + ball_colors[ball_2_color].r * fastAbs((float)std::sin(total_game_duration/6.f)))/2.f + 75.f * (float)(0.75f - leader_change_occurred_time), 255), 
										(uint8_t)fastMin((ball_colors[ball_1_color].g * fastAbs((float)std::cos(total_game_duration/6.f)) + ball_colors[ball_2_color].g * fastAbs((float)std::sin(total_game_duration/6.f)))/2.f + 75.f * (float)(0.75f - leader_change_occurred_time), 255), 
										(uint8_t)fastMin((ball_colors[ball_1_color].b * fastAbs((float)std::cos(total_game_duration/6.f)) + ball_colors[ball_2_color].b * fastAbs((float)std::sin(total_game_duration/6.f)))/2.f + 75.f * (float)(0.75f - leader_change_occurred_time), 255), 
									};
								} else {
									border_color = {
										(uint8_t)((ball_colors[ball_1_color].r * fastAbs((float)std::cos(total_game_duration/6.f)) + ball_colors[ball_2_color].r * fastAbs((float)std::sin(total_game_duration/6.f)))/2.f), 
										(uint8_t)((ball_colors[ball_1_color].g * fastAbs((float)std::cos(total_game_duration/6.f)) + ball_colors[ball_2_color].g * fastAbs((float)std::sin(total_game_duration/6.f)))/2.f), 
										(uint8_t)((ball_colors[ball_1_color].b * fastAbs((float)std::cos(total_game_duration/6.f)) + ball_colors[ball_2_color].b * fastAbs((float)std::sin(total_game_duration/6.f)))/2.f),
									};
								}
							}
						}
						border.setOutlineColor(toRGBA(border_color, BORDER_OPACITY));
					}
					
					float this_window = total_game_duration - top_texts[current_top_text].appear_time;
					float next_window;
					if (sizeof(top_texts)/sizeof(TopText) - 1 > current_top_text) {
						next_window = total_game_duration - top_texts[current_top_text + 1].appear_time;
					}
					else {
						next_window = -5.f;
					}
					top_text_alpha = 255.f;
					if (next_window >= 0.f) {
						current_top_text += 1;
						top_text_1.setString(top_texts[current_top_text].text_string_1);
						top_text_2.setString(top_texts[current_top_text].text_string_2);
						top_text_1.setFillColor(top_texts[current_top_text].text_color);
						top_text_2.setFillColor(top_texts[current_top_text].text_color);
						top_text_1.setOutlineColor(top_texts[current_top_text].text_color);
						top_text_2.setOutlineColor(top_texts[current_top_text].text_color);
						this_window = next_window; 
					} else {
						if (next_window >= -text_delay && next_window <= 0.f) {
							// Fade-out
							top_text_alpha = (uint8_t)(255.f * (float)((-1.f * next_window)/text_delay));
							//std::cout << "1 tempalp" << top_text_alpha << std::endl;
							top_text_1.setFillColor(toRGBA(top_texts[current_top_text].text_color, top_text_alpha));
							top_text_2.setFillColor(toRGBA(top_texts[current_top_text].text_color, top_text_alpha));
							top_text_1.setOutlineColor(toRGBA(top_texts[current_top_text].text_color, top_text_alpha));
							top_text_2.setOutlineColor(toRGBA(top_texts[current_top_text].text_color, top_text_alpha));
						}
					}
					if (this_window <= text_delay && this_window >= 0.f) {
						// Fade-in 
						top_text_alpha = (uint8_t)(255.f * (float)((this_window)/text_delay));
						//std::cout << "2 tempalp" << top_text_alpha << std::endl;
						top_text_1.setFillColor(toRGBA(top_texts[current_top_text].text_color, top_text_alpha));
						top_text_2.setFillColor(toRGBA(top_texts[current_top_text].text_color, top_text_alpha));
						top_text_1.setOutlineColor(toRGBA(top_texts[current_top_text].text_color, top_text_alpha));
						top_text_2.setOutlineColor(toRGBA(top_texts[current_top_text].text_color, top_text_alpha));
					}
				}
				
				if (game_over == 0 && received_info.end_result) {
					if (MATCH_TYPE == SOCCER) {
						/*f (scene->bottom_score >= 2) {
							game_over = 1;
						}
						else if (scene->top_score >= 2) {
							game_over = 2;
						}*/
						if (game_over != 0) {
							std::cout << "Total Duration is " << total_game_duration << std::endl;
							std::cout << "Kick frequency is " << total_soccer_kicks/total_game_duration << std::endl;
							/*if (
								(!(MATCH_TYPE == DUEL) || (total_game_duration > 14.f && total_game_duration < 27.f))
								&& (!(MATCH_TYPE == SOCCER) || (((float)total_soccer_kicks)/total_game_duration > 2.f && total_game_duration > 13.f && total_game_duration < 19.f))
								) {
								std::cout << "not repeating" << std::endl;
								repeat = false;
							}*/
							current_time_progress = 0.f;
						}
					}
					resetScene(scene, *generator, false);
					drawn_scene_texture.update(drawn_scene_data->data());
				}
				/*		
		 		for (std::tuple<sf::Vector2f, PowerUp*, bool, Ball*> powerup_info : received_info.taken_powerups) {
					PowerUp* this_powerup = std::get<1>(powerup_info);
					sf::Text* new_text = new sf::Text(courier, "", 50);
					if (std::get<2>(powerup_info)) {
						new_text->setString(this_powerup->name);
					} else {
						new_text->setString("Ignored");
					}
					new_text->setStyle(sf::Text::Bold);
					new_text->setPosition(std::get<0>(powerup_info));
					new_text->setFillColor(powerup_tier_colors[this_powerup->tier]);
					event_texts.push_back(EventText(new_text, 1.5, std::get<0>(powerup_info), std::get<3>(powerup_info)));
				}
				*/
				if (game_over == 0) {
					total_game_duration += d_t;
					current_time_progress -= d_t;
					goal_scored_occurred_time += d_t;	
				}
			}
		}
	
		if (MATCH_TYPE != SOCCER && MATCH_TYPE != DRAW) {
			total_energy_text.setPosition({border_rect.position.x, (10 + border_rect.position.y + border_rect.size.y)});
			total_energy_text.setString("Total Kinetic Energy (1 pixel = 1 m): " + formatNumber(scene->total_energy, 1) + "J");
			window.draw(total_energy_text);
		}
		
		if (MATCH_TYPE == SOCCER) {
			sf::FloatRect temp_text_rect = soccer_score_text.getGlobalBounds();
			soccer_score_text.setPosition({10 + border_rect.position.x, border_rect.position.y + border_rect.size.y - temp_text_rect.size.y*2.f - 10.f});
			soccer_score_text.setString(std::to_string(scene->bottom_score));
			soccer_score_text.setOutlineColor(ball_colors[ball_1_color]);
			soccer_score_text.setOutlineThickness(1.f);
			window.draw(soccer_score_text);
			
			soccer_score_text.setPosition({10 + border_rect.position.x, border_rect.position.y + 10.f});
			soccer_score_text.setString(std::to_string(scene->top_score));
			soccer_score_text.setOutlineColor(ball_colors[ball_2_color]);
			soccer_score_text.setOutlineThickness(1.f);
			window.draw(soccer_score_text);
		}
		
		if (MATCH_TYPE == POWERUP) {
			for (uint16_t i = 0; i < scene->powerups.size(); i++) {
				std::tuple<sf::Vector2f, PowerUp*> this_powerup = scene->powerups[i];
				
				powerup_tier_sprites[std::get<1>(this_powerup)->tier].setPosition({std::get<0>(this_powerup).x, std::get<0>(this_powerup).y});
				window.draw(powerup_tier_sprites[std::get<1>(this_powerup)->tier]);
				
				powerup_sprites[std::get<1>(this_powerup)->target]->setPosition({std::get<0>(this_powerup).x + 15.f, std::get<0>(this_powerup).y + 16.f});
				window.draw(*(powerup_sprites[std::get<1>(this_powerup)->target]));
			}
		}
		
		uint16_t i = 0;
		while (i < event_texts.size()) {
			sf::Text* this_text = event_texts[i].text;
			//float font_size = (event_texts[i].end_font_size - event_texts[i].initial_font_size) * (event_texts[i].current_duration/event_texts[i].total_duration) + event_texts[i].initial_font_size;
			//this_text->setCharacterSize((uint8_t)font_size);
			float scale_change = 0.05 + (event_texts[i].current_duration/event_texts[i].total_duration) * 1.2; 
			this_text->setScale({scale_change, scale_change});
			sf::FloatRect temp_text_rect = this_text->getGlobalBounds();
			//if (event_texts[i].follow_ball != nullptr && event_texts[i].follow_ball->display) {
				//this_text->setPosition({event_texts[i].follow_ball->x - temp_text_rect.size.x/2.f, (HEIGHT - event_texts[i].follow_ball->y) - temp_text_rect.size.y/2.f});
			//} else {
				this_text->setPosition({event_texts[i].text_pos.x - temp_text_rect.size.x/2.f, event_texts[i].text_pos.y - temp_text_rect.size.y/2.f});
			//}
			window.draw(*this_text);
			i++;
		}

		if (game_over != 0) {
			if (end_delay) {
				if (end_of_game_screen || end_delay_time >= current_time_progress) {
					if (game_over == 1) {
						game_winner_text.setString(color_strings[ball_1_color] + " Wins!");
						sf::FloatRect temp_text_rect = game_winner_text.getGlobalBounds();
						game_winner_text.setPosition({border_rect.position.x + (border_rect.size.x/2.f) - temp_text_rect.size.x/2.f, 225.f});
						game_winner_text.setOutlineColor(ball_colors[ball_1_color]);
						game_winner_text.setOutlineThickness(2.f);
						window.draw(game_winner_text);
					} 
					else if (game_over == 2) {
						game_winner_text.setString(color_strings[ball_2_color] + " Wins!");
						sf::FloatRect temp_text_rect = game_winner_text.getGlobalBounds();
						game_winner_text.setPosition({border_rect.position.x + (border_rect.size.x/2.f) - temp_text_rect.size.x/2.f, 225.f});
						game_winner_text.setOutlineColor(ball_colors[ball_2_color]);
						game_winner_text.setOutlineThickness(2.f);
						window.draw(game_winner_text);
					} 
					else if (game_over == 3) {
						game_winner_text.setString("Tie!");
						sf::FloatRect temp_text_rect = game_winner_text.getGlobalBounds();
						game_winner_text.setPosition({border_rect.position.x + (border_rect.size.x/2.f) - temp_text_rect.size.x/2.f, 225.f});
						game_winner_text.setOutlineColor({90, 90, 90, 255});
						game_winner_text.setOutlineThickness(2.f);
						window.draw(game_winner_text);
					}
					/*game_subscriber_text.setString("Subscribe for more");
					sf::FloatRect temp_text_rect = game_subscriber_text.getGlobalBounds();
					game_subscriber_text.setPosition({border_rect.position.x + (border_rect.size.x/2.f) - temp_text_rect.size.x/2.f, border_rect.position.y + border_rect.size.y + 160.f});
					game_subscriber_text.setOutlineThickness(2.f);
					window.draw(game_subscriber_text);
					*/
				}
				if (end_delay_time < current_time_progress) {
					if (repeat) {
						end_delay = false;
					} else {
						float initial_table_x = (WIDTH/2.f - ((table_box_size + 1) * table_colors.size())/2.f) - 17.f;
						float initial_table_y = 600.f;
						for (uint8_t x = 0; x < table_colors.size() + 1; x++) {
							for (uint8_t y = 0; y < table_colors.size(); y++) {
								table_box.setPosition({(initial_table_x + 17.f) + x * (table_box_size + 1.f), initial_table_y + y * (table_box_size + 1.f)});
								window.draw(table_box);
								
								uint16_t this_val = x + y * (table_colors.size() + 1);
								
								table_box_element.setString("");
								if (x == y) {
									table_box_element.setString("X");
								} else {
									if (x == table_colors.size()) {
										if (converted_table_results[this_val] != 255) {
											table_box_element.setString(std::to_string(converted_table_results[this_val]) + "/" + std::to_string(converted_matches_played[y]));
										} else {
											table_box_element.setString("-");
										}
									} else {
										if (converted_table_results[this_val] != 255) {
											table_box_element.setString(std::to_string(converted_table_results[this_val]));
										}
									}
								}
								if (last_result_updated_1 == this_val || last_result_updated_2 == this_val) {
									if (converted_table_results[this_val] == 0) { 
										table_box_element.setFillColor({255, 0, 0});
									} else if (converted_table_results[this_val] == 1) { 
										table_box_element.setFillColor({0, 255, 0});
									}
								} else {
									table_box_element.setFillColor({255, 255, 255});
								}

								sf::FloatRect temp_text_rect = table_box_element.getGlobalBounds();
								
								table_box_element.setPosition({(initial_table_x + 16.f) + (x) * (table_box_size + 1.f) + table_box_size/2.f - temp_text_rect.size.x/2.f, (initial_table_y - 7.f) + (y) * (table_box_size + 1.f) + table_box_size/2.f - temp_text_rect.size.y/2.f});
								
								window.draw(table_box_element);
							}
						}
						// Display Table of Results
						for (uint8_t i = 0; i < table_colors.size(); i++) {
							BallColor this_color = table_colors[i];

							ball_table_text.setString(color_strings[this_color]);
							sf::FloatRect temp_text_rect = ball_table_text.getGlobalBounds();
							
							ball_table_text.setPosition({initial_table_x - temp_text_rect.size.x, initial_table_y - 16.f + (table_box_size + 1.f) * i + table_box_size/2.f - temp_text_rect.size.y/2.f});
							ball_table_text.setFillColor(ball_colors[this_color]);
							window.draw(ball_table_text);
						}
						for (uint8_t i = 0; i < table_colors.size() + 1; i++) {
							if (i == table_colors.size()) {
								results_ball_table_text.setString("Total:");
								results_ball_table_text.setFillColor({255, 255, 255, 255});
								
								results_ball_table_text.setRotation(sf::degrees(90.f));	
								sf::FloatRect temp_text_rect = results_ball_table_text.getGlobalBounds();
								results_ball_table_text.setPosition({initial_table_x + 57.f + (table_box_size + 1.f) * i + table_box_size/2.f - temp_text_rect.size.x/2.f, (initial_table_y - 24.f) - temp_text_rect.size.y});
								
								window.draw(results_ball_table_text);
							} else {
								BallColor this_color = table_colors[i];
								vert_ball_table_text.setString(color_strings[this_color]);
								vert_ball_table_text.setFillColor(ball_colors[this_color]);
								
								vert_ball_table_text.setRotation(sf::degrees(90.f));	
								sf::FloatRect temp_text_rect = vert_ball_table_text.getGlobalBounds();
								vert_ball_table_text.setPosition({initial_table_x + 57.f + (table_box_size + 1.f) * i + table_box_size/2.f - temp_text_rect.size.x/2.f, (initial_table_y - 24.f) - temp_text_rect.size.y});
								
								window.draw(vert_ball_table_text);
							}
						}
						
						sf::FloatRect temp_text_rect = table_end_result.getGlobalBounds();
						
						table_end_result.setPosition({WIDTH/2.f - temp_text_rect.size.x/2.f, initial_table_y + table_colors.size() * (table_box_size + 1.f) + 25.f});	
						window.draw(table_end_result);
						
						temp_text_rect = table_end_result_2.getGlobalBounds();
						
						table_end_result_2.setPosition({WIDTH/2.f - temp_text_rect.size.x/2.f, initial_table_y + table_colors.size() * (table_box_size + 1.f) + 85.f});	
						window.draw(table_end_result_2);
					}
				}
			} else {
				std::cout << "resetting" << std::endl;
				
				end_delay = true;
				game_over = 0;
				
				first_delay = true;
				first_delay_time = 0.5f;
				
				second_delay = true;
				current_time_progress = 0.f;
				total_game_duration = 0.f;
				
				total_soccer_kicks = 0;
				resetScene(scene, *generator, true);
				drawn_scene_texture.update(drawn_scene_data->data());
			}
		}
		
		/*top_text_shadow.setPosition({WIDTH/2.f + 5.f - top_text_width/2.f, 225.f + 5.f});
		window.draw(top_text_shadow);
		*/
	
		leader_change_occurred_time += d_t;	
		
		if (show_gourds) {
			window.draw(gourds_sprite);
		}

		if (show_web) {
			window.draw(web_sprite);
		}

		if (first_delay) {
			delay_cover.setFillColor({0, 0, 0, 255}); // Removing delay and making this more of a deliminator.
		//	delay_cover.setFillColor({255, 255, 255, (uint8_t)((1 - (current_time_progress/second_delay_time)) * 150.f)});
			window.draw(delay_cover);
		}
		if (!first_delay && second_delay) {
			//delay_cover.setFillColor({255, 255, 255, (uint8_t)((1 - (current_time_progress/second_delay_time)) * 150.f)});
			//window.draw(delay_cover);
		}

		window.display();
	}

	return 0;
}
