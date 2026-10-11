#include "Scene.h"

#include <iostream>

Collision Ball::collisionCheck(uint16_t width, uint16_t height, uint16_t border_thickness) {
	// Check for wall collision
	if (x <= border_thickness)
		return Collision({-1.f, 0.f});
	if (x + radius*2.f >= width - border_thickness)
		return Collision({1.f, 0.f});
	if (y <= border_thickness + radius*2.f)
		return Collision({0.f, -1.f});
	if (y >= height - border_thickness)
		return Collision({0.f, 1.f});
	return Collision();
}

Collision Ball::collisionCheck(Ball* other_ball) {
	float c_1_x = x + radius;
	float c_1_y = y - radius;
	float c_2_x = other_ball->x + other_ball->radius;
	float c_2_y = other_ball->y - other_ball->radius;
	
	float magnitude = std::pow((c_1_x - c_2_x)*(c_1_x - c_2_x)+(c_1_y - c_2_y)*(c_1_y - c_2_y), 0.5);

	if (magnitude <= radius + other_ball->radius) {
		return Collision({(c_1_x - c_2_x)/magnitude, (c_1_y - c_2_y)/magnitude});
	}
	return Collision();
}

void Ball::collision(Collision collision) {
	float current_angle = std::atan2(d_y, d_x);
	float current_velocity = std::pow((d_x*d_x)+(d_y*d_y), 0.5f);
	float contact_angle = std::atan2(collision.position.y, collision.position.x);

	d_x = -1.f*current_velocity*std::cos(current_angle - contact_angle)*std::cos(contact_angle) + current_velocity*std::sin(current_angle - contact_angle)*std::cos(contact_angle+3.14159f/2.f);
	d_y = -1.f*current_velocity*std::cos(current_angle - contact_angle)*std::sin(contact_angle) + current_velocity*std::sin(current_angle - contact_angle)*std::sin(contact_angle+3.14159f/2.f);
}

sf::Vector2f Ball::twoDimCollision(Ball* other_ball, Collision collision) { 
	// Cannot be updated automatically since the other ball needs to be moved as well.
	float v_1 = std::pow((d_x*d_x)+(d_y*d_y), 0.5f);
	float v_2 = std::pow((other_ball->d_x*other_ball->d_x)+(other_ball->d_y*other_ball->d_y), 0.5f);
	float angle_1 = std::atan2(d_y, d_x);
	float angle_2 = std::atan2(other_ball->d_y, other_ball->d_x);
	float contact_angle = std::atan2(collision.position.y, collision.position.x);
	float mass_2 = other_ball->mass;
	
	float c_1 = (v_1*std::cos(angle_1 - contact_angle)*(mass - mass_2) + 2.f*mass_2*v_2*std::cos(angle_2 - contact_angle))/(mass + mass_2);

	float new_dx = c_1*std::cos(contact_angle)+v_1*std::sin(angle_1 - contact_angle)*std::cos(contact_angle + 3.14159f/2.f);
	float new_dy = c_1*std::sin(contact_angle)+v_1*std::sin(angle_1 - contact_angle)*std::sin(contact_angle + 3.14159f/2.f);

	return {new_dx, new_dy};
}

void Scene::advanceScene() {
	for (uint16_t i = 0; i < balls.size(); i++) {
		balls[i]->did_collision_already = {};
	}
	for (uint16_t i = 0; i < balls.size(); i++) {
		Ball* this_ball = balls[i];

		Collision collision = this_ball->collisionCheck(width, height, border_thickness);
		bool has_collision = false;

		if (collision.occured) {
			this_ball->collision(collision);
			has_collision = true;
		}
		
		for (uint16_t s = 0; s < balls.size(); s++) {
			if (i == s) 
				continue;
			if (std::find(this_ball->did_collision_already.begin(), this_ball->did_collision_already.end(), s) != this_ball->did_collision_already.end())
				continue;

			collision = this_ball->collisionCheck(balls[s]);
			if (collision.occured) {
				Ball* other_ball = balls[s];
				sf::Vector2f this_ball_mov = this_ball->twoDimCollision(other_ball, collision);
				sf::Vector2f other_ball_mov = other_ball->twoDimCollision(this_ball, collision);
				
				this_ball->d_x = this_ball_mov.x;
				this_ball->d_y = this_ball_mov.y;
				
				other_ball->d_x = other_ball_mov.x;
				other_ball->d_y = other_ball_mov.y;
		
				other_ball->x += other_ball->d_x * 1.f;
				other_ball->y += other_ball->d_y * 1.f;
			
				other_ball->did_collision_already.push_back(i);
			}
		}

		this_ball->x += this_ball->d_x * (1.f + (has_collision * 1.f));
		this_ball->y += this_ball->d_y * (1.f + (has_collision * 1.f));
	}
};

