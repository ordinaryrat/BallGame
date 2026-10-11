#ifndef SCENE_H
#define SCENE_H 

#include <SFML/Graphics.hpp>
#include <cstdint>

#include <map>
#include <vector>

enum BallColor {
	RED,
	GREEN,
	BLUE,
	WHITE,
};

enum CollisionType {
	NONE,
	HIT,
	GOAL,
};

struct Collision {
	bool occured;
	sf::Vector2f position;
	
	void flip() {
		position = {-position.x, -position.y};
	}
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

	float x = 0;	
	float y = 0;	
	
	float d_x = 0;
	float d_y = 0;
	
	float mass = 1.f;

	float radius = 0;
	
	std::vector<uint16_t> did_collision_already = {};

	Collision collisionCheck(uint16_t width, uint16_t height, uint16_t border_thickness);
	Collision collisionCheck(Ball* other_ball);
	void collision(Collision collision);
	sf::Vector2f twoDimCollision(Ball* other_ball, Collision collision);

	Ball(uint16_t set_x, uint16_t set_y, float set_d_x, float set_d_y, float set_radius, float set_mass, BallColor set_color) {
		x = set_x;
		y = set_y;
		d_x = set_d_x;
		d_y = set_d_y;
		radius = set_radius;
		mass = set_mass;
		color = set_color;
	};
};

struct Scene {
	std::vector<Ball*> balls;

	void advanceScene();
	
	uint16_t width;
	uint16_t height;
	uint16_t border_thickness;
	
	Scene(uint16_t set_width, uint16_t set_height, uint16_t set_border_thickness) {
		width = set_width;
		height = set_height;
		border_thickness = set_border_thickness;
	};
};

#endif
