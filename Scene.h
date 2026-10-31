#ifndef SCENE_H
#define SCENE_H 

#include <SFML/Audio.hpp>
#include <cstdint>

#include <map>
#include <vector>

enum MatchType {
	DUEL,
	SOCCER,
	POWERUP,
};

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

	DARK_GREEN,
	SOCCER_BALL,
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

	Collision collisionCheck(uint16_t width, uint16_t height, uint16_t border_thickness, bool soccer, BallColor top_ball_color);
	bool collisionCheck(Ball* other_ball);
	bool collision(Collision collision);
	VectorD twoDimCollision(Ball* other_ball);
	
	std::map<uint16_t, uint8_t> frames_since_hit = {}; // To prevent balls from sticking together.

	Ball(uint16_t set_id, long double set_x, long double set_y, long double set_d_x, long double set_d_y, float set_radius, float set_mass, BallColor set_color, float initial_hitpoints) {
		id = set_id;
		x = set_x;
		y = set_y;
		d_x = set_d_x;
		d_y = set_d_y;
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
	BackSend() {
		end_result = false;
		taken_powerups = {};
		collision_with_soccer_ball = false;
	};
};

struct Scene {
	std::vector<Ball*> balls;
	
	BallColor ball_color_top;
	BallColor ball_color_bottom;

	BackSend advanceScene(float d_t);
	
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
	
	std::vector<std::tuple<sf::Vector2f, PowerUp*>> powerups;
	float powerup_spawn_rate;
	std::vector<PowerUp> powerup_options;
	const uint8_t* powerup_backer;

	bool have_health = false;

	int randint(int low, int high) {
		return ((std::rand() + 1) % (high - low)) + low;
	}

	Scene(uint16_t set_width, uint16_t set_height, BallColor set_ball_color_top, BallColor set_ball_color_bottom, uint16_t set_border_thickness, sf::Sound* set_crash_sound, sf::Sound* set_kick_sound, sf::Sound* set_goal_sound, sf::Sound* set_powerup_sound, bool set_have_health, MatchType set_match_type, float set_goal_width, float set_powerup_spawn_rate, std::vector<PowerUp>* set_powerup_options, const uint8_t* set_powerup_backer) {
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
		powerup_backer = set_powerup_backer;
	};
};

#endif
