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

bool Ball::collision(Collision collision) {
	sf::Vector2f this_pos = {x + radius, y - radius};
	sf::Vector2f other_pos = {x + radius + (radius * collision.position.x), y - radius + (radius * collision.position.y)};
	sf::Vector2f this_vel = {d_x, d_y};
	
	if (this_vel.length() != 0 && ((this_vel.normalized() + this_pos) - other_pos).length()
		> ((this_pos) - other_pos).length()) {
		return false;
	}

	sf::Vector2f final_vel = this_vel - (2 * (this_vel.dot(this_pos - other_pos)/((this_pos - other_pos).length() * (this_pos - other_pos).length())) * (this_pos - other_pos));
	
	d_x = final_vel.x;
	d_y = final_vel.y;
	
	return true;
}

sf::Vector2f Ball::twoDimCollision(Ball* other_ball) {
	sf::Vector2f this_pos = {x + radius, y - radius};
	sf::Vector2f other_pos = {other_ball->x + other_ball->radius, other_ball->y - other_ball->radius};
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
	
/*	std::cout << "--- Collision Info ---\nMass: " << mass << "\nThis Pos: " << this_pos.x << ", " << this_pos.y << "\nOther Pos: " << other_pos.x << ", " << other_pos.y << "\nThis Vel: " << this_vel.x << ", " << this_vel.y << "\nOther Vel: " << other_vel.x << ", " << other_vel.y << "\nNew vel: " << end_vel.x << ", " << end_vel.y << "\n\n" << std::endl;
	std::cout << "Other data:\nMass Ratio: " << mass_ratio << "\nVel Ratio N: " << velocity_ratio_n << "\nVel Ratio D: " << velocity_ratio_d << "\nPosition Offset: " << position_offset.x << ", " << position_offset.y << std::endl;
	std::cout << "Options: " << ((end_vel.normalized() + this_pos) - other_pos).length() << " > " << ((this_vel.normalized() + this_pos) - other_pos).length() << std::endl;
	*/
	
	// Need to treat these two possiblities because they cause errors for normalization.
	if (end_vel.length() == 0.f) { // Should never really happen anyways.
		return end_vel;
	}
	if (this_vel.length() == 0.f) { // On the other hand, this can happen with initial conditions.
		return end_vel;
	}
	if (((end_vel.normalized() + this_pos) - other_pos).length()
		> ((this_vel.normalized() + this_pos) - other_pos).length()) {
		//std::cout << "Using new velocity" << std::endl;
		return end_vel;
	} else {
		//std::cout << "Using old velocity" << std::endl;
		return this_vel;
	}
}

void Scene::advanceScene(float d_t) {
	total_energy = 0.f;
	for (uint16_t i = 0; i < balls.size(); i++) {
		balls[i]->collided_with = {};
	}

	for (uint16_t i = 0; i < balls.size(); i++) {
		Ball* this_ball = balls[i];
		if (!this_ball->display)
			continue;

		Collision collision = this_ball->collisionCheck(width, height, border_thickness);

		if (collision.occured) {
			if (this_ball->collision(collision))
				crash_sound->play();
		} else {
			for (uint16_t s = 0; s < balls.size(); s++) {
				Ball* other_ball = balls[s];
				if (!other_ball->display)
					continue;
				if (i == s) 
					continue;
				if (std::find(this_ball->collided_with.begin(), this_ball->collided_with.end(), other_ball->id) != this_ball->collided_with.end())
					continue;

				bool ball_collision = this_ball->collisionCheck(other_ball);
				
				if (ball_collision) {
					sf::Vector2f this_ball_mov = this_ball->twoDimCollision(other_ball);
					sf::Vector2f other_ball_mov = other_ball->twoDimCollision(this_ball);
					
					if (this_ball_mov.x != this_ball->d_x || this_ball_mov.y != this_ball->d_y)
						crash_sound->play();
					
					other_ball->collided_with.push_back(this_ball->id);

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

