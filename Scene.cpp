#include "Scene.h"
#include <SFML/Audio.hpp>

#include <algorithm>
#include <iostream>
	
long double VectorD::length() {
	return std::pow((x*x)+(y*y), 0.5);
}

VectorD VectorD::normalized() {
	long double length_val = length();
	
	VectorD output = VectorD(x, y);
	output.x /= length_val;
	output.y /= length_val;
	return output;
}

VectorD VectorD::operator+(VectorD rhs) {
	VectorD output = VectorD(x, y);
	output.x += rhs.x;
	output.y += rhs.y;
	return output;
}

VectorD VectorD::operator-(VectorD rhs) {
	VectorD output = VectorD(x, y);
	output.x -= rhs.x;
	output.y -= rhs.y;
	return output;
}

VectorD VectorD::operator*(long double rhs) {
	VectorD output = VectorD(x, y);
	output.x *= rhs;
	output.y *= rhs;
	return output;
}

long double VectorD::dot(VectorD rhs) {
	return x * rhs.x + y * rhs.y;
}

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
	VectorD this_pos = {x + radius, y - radius};
	VectorD other_pos = {x + radius + (radius * collision.position.x), y - radius + (radius * collision.position.y)};
	VectorD this_vel = {d_x, d_y};
	
	if (this_vel.length() != 0 && ((this_vel.normalized() + this_pos) - other_pos).length()
		> ((this_pos) - other_pos).length()) {
		return false;
	}

	VectorD final_vel = ((this_pos - other_pos) * (2 * (this_vel.dot(this_pos - other_pos)/((this_pos - other_pos).length() * (this_pos - other_pos).length())))) * -1 + this_vel;
	
	d_x = final_vel.x;
	d_y = final_vel.y;
	
	return true;
}

VectorD Ball::twoDimCollision(Ball* other_ball) {
	VectorD this_pos = {x + radius, y - radius};
	VectorD other_pos = {other_ball->x + other_ball->radius, other_ball->y - other_ball->radius};
	VectorD this_vel = {d_x, d_y};
	VectorD other_vel = {other_ball->d_x, other_ball->d_y};

	long double mass_ratio = (2.f * other_ball->mass)/(mass + other_ball->mass);
	long double velocity_ratio_n = (this_vel - other_vel).dot(this_pos - other_pos); 
	long double velocity_ratio_d = (this_pos - other_pos).length() * (this_pos - other_pos).length();
	VectorD position_offset = this_pos - other_pos;
	
	VectorD end_vel = position_offset*(mass_ratio)*(velocity_ratio_n/velocity_ratio_d)*-1 + this_vel;
	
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
					VectorD this_ball_mov = this_ball->twoDimCollision(other_ball);
					VectorD other_ball_mov = other_ball->twoDimCollision(this_ball);
					
					if (this_ball_mov.x != this_ball->d_x || this_ball_mov.y != this_ball->d_y)
						crash_sound->play();
					
					other_ball->collided_with.push_back(this_ball->id);
					
					if (have_health && this_ball->color != other_ball->color) {
						float vel_1 = sf::Vector2f(this_ball->d_x/100.f, this_ball->d_y/100.f).length(); 
						float vel_2 = sf::Vector2f(other_ball->d_x/100.f, other_ball->d_y/100.f).length();
						float m_1 = this_ball->mass/100.f;
						float m_2 = other_ball->mass/100.f;

						float ball_1_j = (m_1 * m_1 * vel_1 * vel_1 + m_2 * vel_2); 
						float ball_2_j = (m_1 * vel_1 + m_2 * m_2 * vel_2 * vel_2); 

						this_ball->health -= ball_2_j;
						other_ball->health -= ball_1_j;
						
						std::cout << "\nCollision" << std::endl; 
						std::cout << 2.0 * (ball_2_j/(ball_1_j + other_ball->mass)) << std::endl; 
						std::cout << 2.0 * (ball_1_j/(ball_2_j + other_ball->mass)) << std::endl; 
						std::cout << this_ball->health << std::endl; 
						std::cout << other_ball->health << std::endl; 
						std::cout << "done" << std::endl; 
					}

					this_ball->d_x = this_ball_mov.x;
					this_ball->d_y = this_ball_mov.y;
					
					other_ball->d_x = other_ball_mov.x;
					other_ball->d_y = other_ball_mov.y;
	
					this_ball->display = !(this_ball->health <= 0); 
					other_ball->display = !(other_ball->health <= 0); 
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

		total_energy += (0.5f)*(this_ball->mass)*((this_ball->d_x * this_ball->d_x)+(this_ball->d_y * this_ball->d_y));
	}
};

