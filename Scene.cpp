#include "Scene.h"
#include <SFML/Audio.hpp>

#include <algorithm>
#include <iostream>

Collision Ball::collisionCheck(uint16_t width, uint16_t height, uint16_t border_thickness) {
	// Check for wall collision
	sf::Vector2f collision_pos = {0, 0};
	if (x <= border_thickness)
		collision_pos.x--;
	if (x + radius*2.f >= width - border_thickness)
		collision_pos.x++;
	if (y <= border_thickness + radius*2.f)
		collision_pos.y--;
	if (y >= height - border_thickness)
		collision_pos.y++;
	if (collision_pos.x != 0 || collision_pos.y != 0) {
		return Collision(collision_pos);
	} else {
		return {};
	}
}

bool Ball::collisionCheck(Ball* other_ball) {
	float c_1_x = x + radius;
	float c_1_y = y - radius;
	float c_2_x = other_ball->x + other_ball->radius;
	float c_2_y = other_ball->y - other_ball->radius;
	
	float magnitude = std::pow((c_1_x - c_2_x)*(c_1_x - c_2_x)+(c_1_y - c_2_y)*(c_1_y - c_2_y), 0.5);

	return magnitude <= radius + other_ball->radius;
}

void Ball::collision(Collision collision) {
	sf::Vector2f this_pos = {x + radius, y - radius};
	sf::Vector2f other_pos = {x + radius + (radius * collision.position.x), y - radius + (radius * collision.position.y)};
	sf::Vector2f this_vel = {d_x, d_y};
	
	if (((this_vel.normalized() + this_pos) - other_pos).length()
		> ((this_pos) - other_pos).length()) {
		return;
	}

	sf::Vector2f final_vel = this_vel - (2 * (this_vel.dot(this_pos - other_pos)/((this_pos - other_pos).length() * (this_pos - other_pos).length())) * (this_pos - other_pos));
	
	d_x = final_vel.x;
	d_y = final_vel.y;
}

sf::Vector2f Ball::twoDimCollision(Ball* other_ball) {
	sf::Vector2f this_pos = {x + radius, y - radius};
	sf::Vector2f other_pos = {other_ball->x + radius, other_ball->y - radius};
	sf::Vector2f this_vel = {d_x, d_y};
	sf::Vector2f other_vel = {other_ball->d_x, other_ball->d_y};

	float mass_ratio = (2.f * other_ball->mass)/(mass + other_ball->mass);
	float velocity_ratio_n = (this_vel - other_vel).dot(this_pos - other_pos); 
	float velocity_ratio_d = (this_pos - other_pos).length() * (this_pos - other_pos).length();
	sf::Vector2f position_offset = this_pos - other_pos;
	
	/*if (color != other_ball->color && this_vel.length() < other_vel.length()) {
		health--;
	}*/
	
	sf::Vector2f end_vel = this_vel - (mass_ratio)*(velocity_ratio_n/velocity_ratio_d)*position_offset;

	
	if (((end_vel.normalized() + this_pos) - other_pos).length()
		> ((this_vel.normalized() + this_pos) - other_pos).length()) {
		return end_vel;
	} else {
		return this_vel;
	}
}

void Scene::advanceScene(float d_t) {
	total_energy = 0.f;
	for (uint16_t i = 0; i < balls.size(); i++) {
		Ball* this_ball = balls[i];
		if (!this_ball->display)
			continue;

		Collision collision = this_ball->collisionCheck(width, height, border_thickness);
		
		if (collision.occured) {
			crash_sound->play();
			this_ball->collision(collision);
		} else {
			for (uint16_t s = 0; s < balls.size(); s++) {
				if (!balls[s]->display)
					continue;
				if (i == s) 
					continue;

				bool ball_collision = this_ball->collisionCheck(balls[s]);
				if (ball_collision) {
					crash_sound->play();
					Ball* other_ball = balls[s];
					if (this_ball->frames_since_hit.find(other_ball->id) != this_ball->frames_since_hit.end() && this_ball->frames_since_hit[other_ball->id] < 20) {
						continue;
					}
					
					sf::Vector2f this_ball_mov = this_ball->twoDimCollision(other_ball);
					sf::Vector2f other_ball_mov = other_ball->twoDimCollision(this_ball);
					
					this_ball->d_x = this_ball_mov.x;
					this_ball->d_y = this_ball_mov.y;
					
					other_ball->d_x = other_ball_mov.x;
					other_ball->d_y = other_ball_mov.y;
				
					this_ball->display = !this_ball->health == 0; 
					other_ball->display = !other_ball->health == 0; 
				}
			}
		}
		/*if (this_ball->y < 150 && this_ball->color == BLUE) {
			//this_ball->health = 10;
			this_ball->d_x *= 1.01f;
			this_ball->d_y *= 1.01f;
		}
		if (this_ball->y > height - 150 && this_ball->color == RED) {
			//this_ball->health = 10;
			this_ball->d_x *= 1.01f;
			this_ball->d_y *= 1.01f;
		}
		if (this_ball->y < 150 && this_ball->color == RED) {
			this_ball->d_x *= 0.99f;
			this_ball->d_y *= 0.99f;
		}
		if (this_ball->y > height - 150 && this_ball->color == BLUE) {
			this_ball->d_x *= 0.99f;
			this_ball->d_y *= 0.99f;
		}*/
		this_ball->x += this_ball->d_x * d_t;
		this_ball->y += this_ball->d_y * d_t;

		total_energy += (0.5f)*(this_ball->mass)*((this_ball->d_x * this_ball->d_x * 0.001f * 0.001f)+(this_ball->d_y * this_ball->d_y * 0.001f * 0.001f));
	}
};

