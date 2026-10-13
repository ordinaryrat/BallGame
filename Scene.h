#ifndef SCENE_H
#define SCENE_H 

#include <SFML/Audio.hpp>
#include <cstdint>

#include <map>
#include <vector>

enum BallColor {
	RED,
	GREEN,
	BLUE,
	PURPLE,
	ORANGE,
	YELLOW,
	WHITE,
	PINK,

	DARK_GREEN,
};

enum CollisionType {
	NONE,
	HIT,
	GOAL,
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

struct Ball {
	BallColor color;
	uint16_t id;

	float x = 0;	
	float y = 0;	
	
	float d_x = 0;
	float d_y = 0;
	
	float mass = 1.f;

	float radius = 0;
	
	uint8_t health;
	bool display;
	
	std::vector<uint16_t> collided_with = {};

	Collision collisionCheck(uint16_t width, uint16_t height, uint16_t border_thickness);
	bool collisionCheck(Ball* other_ball);
	bool collision(Collision collision);
	sf::Vector2f twoDimCollision(Ball* other_ball);
	
	std::map<uint16_t, uint8_t> frames_since_hit = {}; // To prevent balls from sticking together.

	Ball(uint16_t set_id, uint16_t set_x, uint16_t set_y, float set_d_x, float set_d_y, float set_radius, float set_mass, BallColor set_color) {
		id = set_id;
		x = set_x;
		y = set_y;
		d_x = set_d_x;
		d_y = set_d_y;
		radius = set_radius;
		mass = set_mass;
		color = set_color;
		
		health = 3;
		display = true;
	};
};

struct Scene {
	std::vector<Ball*> balls;

	void advanceScene(float d_t);
	
	uint16_t width;
	uint16_t height;
	uint16_t border_thickness;
	sf::Sound* crash_sound;
	
	float total_energy;

	Scene(uint16_t set_width, uint16_t set_height, uint16_t set_border_thickness, sf::Sound* set_crash_sound) {
		width = set_width;
		height = set_height;
		border_thickness = set_border_thickness;
		crash_sound = set_crash_sound;
		total_energy = 0.f;
	};
};

#endif
