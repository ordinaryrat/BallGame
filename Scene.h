#ifndef SCENE_H
#define SCENE_H 

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

#include <cstdint>

#include <map>
#include <vector>
#include <iostream>

enum BallColor {
	RED,
	GREEN,
	BLUE,
	PURPLE,
	VIOLET,
	ORANGE,
	YELLOW,
	WHITE,
	PINK,
	TEAL,
	LIME,

	DARK_GREEN,
	SOCCER_BALL,
};

static std::map<BallColor, sf::Color> ball_colors = {
	{RED, sf::Color(255, 0, 0)},
	{GREEN, sf::Color(0, 255, 0)},
	{BLUE, sf::Color(0, 0, 255)},
	{LIME, sf::Color(191, 255, 0)},
	{TEAL, sf::Color(0, 255, 255)},
	{PURPLE, sf::Color(255, 0, 255)},
	{VIOLET, sf::Color(255, 0, 200)},
	{ORANGE, sf::Color(255, 125, 0)},
	{YELLOW, sf::Color(255, 255, 0)},
	{WHITE, sf::Color(255, 255, 255)},
	{PINK, sf::Color(255, 100, 235)},
	{DARK_GREEN, sf::Color(0, 75, 0)},
};

static std::map<BallColor, std::string> color_strings = {
	{RED, "Red"},
	{GREEN, "Green"},
	{BLUE, "Blue"},
	{PURPLE, "Purple"},
	{VIOLET, "Violet"},
	{ORANGE, "Orange"}, 
	{TEAL, "Teal"}, 
	{LIME, "Lime"}, 
	{YELLOW, "Yellow"},
	{WHITE, "White"},
	{PINK, "Pink"},
	{DARK_GREEN, "Dark Green"},
	{SOCCER_BALL, "Soccer Ball"},
};
	
static int randint(int low, int high) {
	return ((std::rand() + 1) % (high - low)) + low;
}
	

enum MatchType {
	DUEL,
	SOCCER,
	POWERUP,
	DRAW,
};

enum CollisionType {
	NONE,
	HIT,
	GOAL,
};

enum Target {
	PU_HEALTH,
	PU_SPEED,
	PU_MASS,
	
	PU_END,
};

struct PowerUp {
	std::string name;
	Target target;
	uint8_t tier;
	float amount;
	float duration;

	PowerUp(std::string set_name, Target set_target, uint8_t set_tier, float set_amount, float set_duration) {
		name = set_name;
		target = set_target;
		tier = set_tier;
		amount = set_amount;
		duration = set_duration;
	}
};

struct Collision {
	bool occured;
	
	sf::Vector2f position;

	Collision() {
		occured = false;
	};
	Collision(sf::Vector2f set_position) {
		occured = true;
		position = set_position;
	};
};

struct VectorD {
	long double x;
	long double y;
	
	VectorD(long double set_x, long double set_y) {
		x = set_x;
		y = set_y;
	}

	long double length();
	VectorD normalized();
	VectorD operator+(VectorD rhs);
	VectorD operator-(VectorD rhs);
	VectorD operator*(long double rhs);
	long double dot(VectorD rhs);
};

struct Ball {
	BallColor color;
	uint16_t id;

	long double x = 0;	
	long double y = 0;	
	
	long double d_x = 0;
	long double d_y = 0;
	
	float mass = 1.f;

	float radius = 0;
	
	float health;
	float max_health;

	bool display;
	
	std::tuple<float, PowerUp*> current_powerup;

	std::vector<uint16_t> collided_with = {};

	Collision collisionCheck(uint16_t width, uint16_t height, float total_border, sf::FloatRect& border_rect, bool soccer, BallColor top_ball_color); 
	bool collisionCheck(Ball* other_ball);
	bool collision(Collision collision);
	VectorD twoDimCollision(Ball* other_ball);
	
	std::map<uint16_t, uint8_t> frames_since_hit = {}; // To prevent balls from sticking together.

	sf::Vector2f max_initial_speed;

	Ball(uint16_t set_id, long double set_x, long double set_y, long double set_d_x, long double set_d_y, float set_radius, float set_mass, BallColor set_color, float initial_hitpoints, float initial_speed_mod) {
		id = set_id;
		x = set_x;
		y = set_y;
		max_initial_speed = sf::Vector2f(set_d_x, set_d_y);
		d_x = set_d_x * initial_speed_mod;
		d_y = set_d_y * initial_speed_mod;
		
		radius = set_radius;
		mass = set_mass;
		color = set_color;
		
		max_health = initial_hitpoints;
		health = max_health;

		display = true;
	
		current_powerup = {0, nullptr};
	};
};

struct BackSend {
	// Container for all the information that is sent back from advancing the scene.
	bool end_result;
	std::vector<std::tuple<sf::Vector2f, PowerUp*, bool, Ball*>> taken_powerups; // This should probably be its own struct at this point.
	
	bool collision_with_soccer_ball;
	uint32_t collisions;
	uint32_t tiles_flipped;
	BackSend() {
		end_result = false;
		taken_powerups = {};
		collision_with_soccer_ball = false;
		collisions = 0;
		tiles_flipped = 0;
	};
};

struct Scene {
	std::vector<Ball*> balls;
	
	BallColor ball_color_top;
	BallColor ball_color_bottom;

	BackSend advanceScene(float d_t);
	
	float total_time = 0.f;

	uint16_t width;
	uint16_t height;
	uint16_t border_thickness;
	
	sf::Sound* crash_sound;
	sf::Sound* kick_sound;
	sf::Sound* goal_sound;
	sf::Sound* powerup_sound;
	
	float total_energy;
	
	uint16_t top_score;
	uint16_t bottom_score;
	uint8_t last_winner;
	
	MatchType match_type;
	
	float goal_width;
	
	bool initial_acceleration;
	
	sf::FloatRect border_rect;

	std::vector<std::tuple<sf::Vector2f, PowerUp*>> powerups;
	float powerup_spawn_rate;
	std::vector<PowerUp> powerup_options;
	bool hide_initial_powerups;
	float initial_speed_mod = 0.f;

	bool have_health = false;
	
	std::vector<uint8_t>* drawn_scene_data;
	std::vector<uint8_t>* drawn_owners;

	uint32_t total_color_1 = 0;
	uint32_t total_color_2 = 0;
	
	bool play_sound;

	float fastAbs(float num) {
		if (num < 0) {
			return num * -1.f;
		}
		return num;
	}
	
	float sign(float num) {
		if (num < 0) {
			return -1.f;
		}
		return 1.f;
	}

	Scene(uint16_t set_width, uint16_t set_height, BallColor set_ball_color_top, BallColor set_ball_color_bottom, sf::FloatRect set_border_rect, uint16_t set_border_thickness, sf::Sound* set_crash_sound, sf::Sound* set_kick_sound, sf::Sound* set_goal_sound, sf::Sound* set_powerup_sound, bool set_have_health, MatchType set_match_type, float set_goal_width, float set_powerup_spawn_rate, std::vector<PowerUp>* set_powerup_options, bool set_initial_acceleration, bool set_hide_initial_powerups, float set_initial_speed_mod, std::vector<uint8_t>* set_drawn_scene_data, std::vector<uint8_t>* set_drawn_owners, bool set_play_sound) {
		width = set_width;
		height = set_height;
		border_thickness = set_border_thickness;
		
		crash_sound = set_crash_sound;
		kick_sound = set_kick_sound;
		goal_sound = set_goal_sound;
		powerup_sound = set_powerup_sound;
		
		have_health = set_have_health;
		match_type = set_match_type;
		goal_width = set_goal_width;
		
		ball_color_top = set_ball_color_top;
		ball_color_bottom = set_ball_color_bottom;
		
		top_score = 0;
		bottom_score = 0;
		last_winner = 0;

		total_energy = 0.f;
	
		powerups = {};
		powerup_spawn_rate = set_powerup_spawn_rate;
		powerup_options = *set_powerup_options;

		initial_acceleration = set_initial_acceleration;
		hide_initial_powerups = set_hide_initial_powerups;
		initial_speed_mod = set_initial_speed_mod;
		
		border_rect = set_border_rect;
	
		drawn_scene_data = set_drawn_scene_data;
		drawn_owners = set_drawn_owners;
	
		play_sound = set_play_sound;
	};
};

#endif
