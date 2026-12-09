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

Collision Ball::collisionCheck(uint16_t width, uint16_t height, float border_thickness, sf::FloatRect& border_rect, bool soccer, BallColor top_ball_color) {
	// Check for wall collision
	sf::Vector2f collision_pos = {0, 0};
	if (border_sides == 4) {
		if (x <= border_rect.position.x + border_thickness)
			collision_pos.x--;
		if (x + radius*2.f >= border_rect.position.x + border_rect.size.x - border_thickness)
			collision_pos.x++;
		if (y - radius*2.f <= height - (border_rect.size.y + border_rect.position.y) + border_thickness) {
			//Bottom collision
			collision_pos.y--;
		}
		if (y >= (height - border_rect.position.y) - border_thickness) {
			//Top collision
			collision_pos.y++;
		}
		if (soccer && color != SOCCER_BALL) {
			if (color == top_ball_color) {
				if (y <= (height - (border_rect.position.y + border_rect.size.y/2.f)) + 8.f + radius*2.f) {
					collision_pos.y--;
				}
			}
			else if (color != top_ball_color) {
				if (y >= (height - (border_rect.position.y + border_rect.size.y/2.f)) - 8.f) {
					collision_pos.y++;
				}
			}
		}
	} else {
		// Just circle for now.
		float center_pos_x = (border_width)/2.f;
		float center_pos_y = (border_width)/2.f;
		float this_pixel_x = (x - (border_rect.position.x + border_thickness)) + radius;
		float this_pixel_y = ((height - y) - (border_rect.position.y + border_thickness)) + radius;
		
		sf::Vector2f relative_pos = {center_pos_x - this_pixel_x - 0.5f, center_pos_y - this_pixel_y};
		if (relative_pos.length() + radius >= border_width/2.f) {
			relative_pos = relative_pos.normalized();
			collision_pos.x = relative_pos.x * -1.f;
			collision_pos.y = relative_pos.y;
		}
	}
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
	
	/*
	std::cout << "--- Collision Info ---\nMass: " << mass << "\nThis Pos: " << this_pos.x << ", " << this_pos.y << "\nOther Pos: " << other_pos.x << ", " << other_pos.y << "\nThis Vel: " << this_vel.x << ", " << this_vel.y << "\nOther Vel: " << other_vel.x << ", " << other_vel.y << "\nNew vel: " << end_vel.x << ", " << end_vel.y << "\n\n" << std::endl;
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
		>= ((this_vel.normalized() + this_pos) - other_pos).length()) {
		//std::cout << "Using new velocity" << std::endl;
		return end_vel;
	} else {
		//std::cout << "Using old velocity" << std::endl;
		return this_vel;
	}
}

BackSend Scene::advanceScene(float d_t) {
	total_time += d_t;
	
	std::mt19937 this_generator = *generator;
	
	BackSend send_back_info;
	if (match_type == POWERUP) {
		uint16_t spawn_chance = 10000 * (powerup_spawn_rate/std::pow(powerups.size() + 1.f, 3));
		if (((!hide_initial_powerups) || total_time > 3.f) && randint(0, 10000, this_generator) <= spawn_chance) {
			uint8_t tier = randint(0, 100, this_generator);
			if (tier <= 5) {
				tier = 2;
			} else if (tier <= 25) {
				tier = 1;
			} else {
				tier = 0;
			}
			uint8_t choice = randint(0, powerup_options.size()/3, this_generator);
			PowerUp* this_powerup = &powerup_options[choice * 3 + tier];
		
			float x_pos = (float)(randint(border_rect.position.x + border_thickness, border_rect.position.x + border_rect.size.x - 75, this_generator));
			float y_pos = (float)(randint(border_rect.position.y + border_thickness, border_rect.size.y + border_rect.position.y - 75, this_generator));
			powerups.push_back({{x_pos, y_pos}, this_powerup});
		}
	}

	total_energy = 0.f;
	for (uint16_t i = 0; i < balls.size(); i++) {
		balls[i]->collided_with = {};
	}

	for (uint16_t i = 0; i < balls.size(); i++) {
		Ball* this_ball = balls[i];
		if (!this_ball->display)
			continue;

		// Speed is a 1 time effect. Mass is an effect that is removed. Health is continuous.
		float health_mod_increment = 0;
		if (match_type == POWERUP) {
			if (std::get<1>(this_ball->current_powerup) != nullptr) {
				std::get<0>(this_ball->current_powerup) -= d_t;
				if (std::get<0>(this_ball->current_powerup) <= 0) {
					PowerUp* this_powerup = std::get<1>(this_ball->current_powerup);
					if (this_powerup->target == PU_MASS) {
						this_ball->mass /= this_powerup->amount;	
					}
					if (this_powerup->target == PU_SPEED) {
						this_ball->d_x /= this_powerup->amount;	
						this_ball->d_y /= this_powerup->amount;
					}
					this_ball->current_powerup = {0, nullptr};
				} else {
					PowerUp* this_powerup = std::get<1>(this_ball->current_powerup);
					if (this_powerup->target == PU_HEALTH) {
						health_mod_increment += this_powerup->amount;	
					}
				}
				health_mod_increment *= this_ball->max_health;
			}
		}

		bool ball_collision = false;

		Collision collision = this_ball->collisionCheck(width, height, border_thickness, border_rect, match_type == SOCCER, ball_color_top);

		if (collision.occured) {
			if (this_ball->collision(collision)) {
				if (play_sound) {
					if (collision_sound_type == ALL_SOUND) {
						crash_sound->play();
					}
				}
				ball_collision = true;
			}
		} else {
			for (uint16_t s = 0; s < balls.size(); s++) {
				Ball* other_ball = balls[s];
				if (!other_ball->display)
					continue;
				if (i == s) 
					continue;
				if (std::find(this_ball->collided_with.begin(), this_ball->collided_with.end(), other_ball->id) != this_ball->collided_with.end())
					continue;

				ball_collision = this_ball->collisionCheck(other_ball);
					
				if (ball_collision) {
					VectorD this_ball_mov = this_ball->twoDimCollision(other_ball);
					VectorD other_ball_mov = other_ball->twoDimCollision(this_ball);
					
					if (this_ball_mov.x != this_ball->d_x || this_ball_mov.y != this_ball->d_y) {
						if (this_ball->color == SOCCER_BALL || other_ball->color == SOCCER_BALL) {
							if (play_sound) {
								kick_sound->play();
							}
							if (this_ball->color == ball_color_top) {
								send_back_info.collision_with_soccer_ball = 2;
							}
							else if (this_ball->color == ball_color_bottom) {
								send_back_info.collision_with_soccer_ball = 1;
							} else {
								send_back_info.collision_with_soccer_ball = 3;
							}
						} else {
							if (play_sound && !have_death_sound) {
								if (collision_sound_type == ALL_SOUND || collision_sound_type == BALL_TO_BALL) {
									crash_sound->play();
								}
							}
							send_back_info.collisions++;
						}
					}
					other_ball->collided_with.push_back(this_ball->id);
					
					if (have_health && this_ball->color != other_ball->color) {
						float vel_1 = sf::Vector2f(this_ball->d_x, this_ball->d_y).length(); 
						float vel_2 = sf::Vector2f(other_ball->d_x, other_ball->d_y).length();
						float m_1 = this_ball->mass * std::pow(this_ball->health/this_ball->max_health, 0.25);
						float m_2 = other_ball->mass * std::pow(other_ball->health/other_ball->max_health, 0.25);
						
						float ball_1_factor = ((float)randint(800, 1100, this_generator))/1000.f;
						float ball_2_factor = ((float)randint(800, 1100, this_generator))/1000.f;

						float ball_1_j = ((m_1 * vel_1 + std::pow(m_2 * vel_2, 0.5))/100.f) * ball_1_factor; 
						float ball_2_j = ((std::pow(m_1 * vel_1, 0.5) + m_2 * vel_2)/100.f) * ball_2_factor; 

						this_ball->health -= ball_2_j;
						other_ball->health -= ball_1_j;
					}

					this_ball->d_x = this_ball_mov.x;
					this_ball->d_y = this_ball_mov.y;
					
					other_ball->d_x = other_ball_mov.x;
					other_ball->d_y = other_ball_mov.y;
					
					if (have_health) {
						this_ball->display = !(this_ball->health <= 0); 
						other_ball->display = !(other_ball->health <= 0); 
						if (have_death_anim) {
							if (!this_ball->display)
								this_ball->time_of_death = total_time;
							if (!other_ball->display)
								other_ball->time_of_death = total_time;
						}
						if (have_death_sound && play_sound) {
							if (!(this_ball->display && other_ball->display)) {
								death_sound->play();
							} else {
								crash_sound->play();
							}
						}
					}
				}
			}
		}
		this_ball->x += this_ball->d_x * d_t;
		this_ball->y += this_ball->d_y * d_t;

		// Powerup Checking/Collision
		if (match_type == POWERUP && this_ball->color != SOCCER_BALL) {
			uint16_t s = 0;
			while (s < powerups.size()) {
				sf::Vector2f powerup_pos = std::get<0>(powerups[s]);
				powerup_pos.y = (float)height - powerup_pos.y;
				
				float c_1_x = this_ball->x + this_ball->radius;
				float c_1_y = this_ball->y - this_ball->radius;
				float c_2_x = powerup_pos.x + 27.f;
				float c_2_y = powerup_pos.y - 27.f;
				
				float magnitude = std::pow((c_1_x - c_2_x)*(c_1_x - c_2_x)+(c_1_y - c_2_y)*(c_1_y - c_2_y), 0.5);
				if (magnitude <= this_ball->radius + 27.f) {
					PowerUp* this_powerup = std::get<1>(powerups[s]);
					bool apply_powerup = true;
					
					PowerUp* prev_powerup = std::get<1>(this_ball->current_powerup); 
					if (prev_powerup != nullptr) {
						if (this_powerup->tier >= prev_powerup->tier) {
							if (prev_powerup->target == PU_MASS) {
								this_ball->mass /= prev_powerup->amount;	
							}
							if (prev_powerup->target == PU_SPEED) {
								this_ball->d_x /= prev_powerup->amount;	
								this_ball->d_y /= prev_powerup->amount;	
							}
							apply_powerup = true;
							this_ball->current_powerup = {0, nullptr};
						} else {
							apply_powerup = false;
						}
					}
					if (apply_powerup) {
						if (this_powerup->target == PU_MASS) {
							this_ball->mass *= this_powerup->amount;	
						}
						if (this_powerup->target == PU_SPEED) {
							this_ball->d_x *= this_powerup->amount;	
							this_ball->d_y *= this_powerup->amount;	
						}
						this_ball->current_powerup = {this_powerup->duration, this_powerup};
						if (play_sound && collision_sound_type == ALL_SOUND) {
							powerup_sound->play();
						}
					}
					send_back_info.taken_powerups.push_back({std::get<0>(powerups[s]), std::get<1>(powerups[s]), apply_powerup, this_ball});
					powerups.erase(powerups.begin() + s);
				} else {
					s++;
				}
			}
		}
	
		/*
		if (this_ball->health + health_mod_increment <= this_ball->max_health) {
			this_ball->health += health_mod_increment;
		} else {
			this_ball->health = this_ball->max_health;
		}
		*/

		if (match_type == DRAW) {
			for (uint16_t x = 0; x < this_ball->radius*2; x++) {
				for (uint16_t y = 0; y < this_ball->radius*2; y++) {
					//uint32_t center_pixel = 4 * (this_ball->x + x + ((this_ball->y + y) - (height - (border_rect.position.y + border_rect.size.y))) * border_rect.size.x);
					if (sf::Vector2f(x - this_ball->radius, y - this_ball->radius).length() > this_ball->radius) {
						continue;
					}
						
					float center_pos_x = (border_width)/2.f;
					float center_pos_y = (border_width)/2.f;
					uint16_t this_pixel_x = (this_ball->x - (border_rect.position.x + border_thickness)) + x;
					uint16_t this_pixel_y = ((height - this_ball->y) - (border_rect.position.y + border_thickness)) + y;
					
					if (this_pixel_x < 0 || this_pixel_x >= border_rect.size.x - border_thickness*2 || this_pixel_y < 0 || this_pixel_y >= border_rect.size.y - border_thickness) {
						continue;
					}
					
					if (border_sides != 4) {
						uint16_t center_pos_x = (border_width)/2.f;
						uint16_t center_pos_y = (border_width)/2.f;
						
						if (sf::Vector2f(this_pixel_x - center_pos_x, this_pixel_y - center_pos_y - 0.5f).length() > border_width/2.f) {
							continue;
						}
					}

					uint32_t this_a_pixel = (this_pixel_x + this_pixel_y * (border_rect.size.x - border_thickness*2));
					uint32_t this_pixel = 4 * this_a_pixel;
					
					uint8_t this_ball_color = 0;
					if (this_ball->color == ball_color_top) {
						this_ball_color = 2;
					}
					if (this_ball->color == ball_color_bottom) {
						this_ball_color = 1;
					}
					
					if ((*drawn_owners)[this_a_pixel] != this_ball_color) {
						(*drawn_scene_data)[this_pixel + 0] = ball_colors[this_ball->color].r;
						(*drawn_scene_data)[this_pixel + 1] = ball_colors[this_ball->color].g;
						(*drawn_scene_data)[this_pixel + 2] = ball_colors[this_ball->color].b;
						(*drawn_scene_data)[this_pixel + 3] = 125;
					
						if ((*drawn_owners)[this_a_pixel] == 1) {
							total_color_1 -= 1;
						} 
						if ((*drawn_owners)[this_a_pixel] == 2) {
							total_color_2 -= 1;
						}
						(*drawn_owners)[this_a_pixel] = this_ball_color;
						
						if (this_ball_color == 1) {
							total_color_1 += 1;
						} else {
							total_color_2 += 1;
						}
						send_back_info.tiles_flipped++;
					}
					//std::cout << "Writing at " << 4 * (this_ball->x + this_ball->y * width) << std::endl;
					//std::cout << (uint16_t)ball_colors[this_ball->color].r << std::endl;
				}
			}
		}

		// Goal Checking/Scoring 
		if (this_ball->color == SOCCER_BALL) {
			if (this_ball->x + this_ball->radius >= (border_rect.position.x + border_rect.size.x/2.f) - goal_width && this_ball->x + this_ball->radius <= (border_rect.position.x + border_rect.size.x/2.f) + goal_width) {
				if (this_ball->y > height - (border_rect.position.y + border_thickness*2)) {
					send_back_info.end_result = true;	
					bottom_score += 1;
					last_winner = 1;
					if (play_sound) {
						goal_sound->play();
					}
				}
				else if (this_ball->y - this_ball->radius*2.f < height - (border_rect.position.y + border_rect.size.y - border_thickness*2)) {
					send_back_info.end_result = true;	
					top_score += 1;
					last_winner = 2;
					if (play_sound) {
						goal_sound->play();
					}
				}
			}
		}
		
		if (initial_acceleration && total_time < initial_acceleration_duration) {
			this_ball->d_x = (fastAbs(this_ball->d_x) + initial_acceleration_strength * fastAbs(this_ball->max_initial_speed.x)) * sign(this_ball->d_x);
			this_ball->d_y = (fastAbs(this_ball->d_y) + initial_acceleration_strength * fastAbs(this_ball->max_initial_speed.y)) * sign(this_ball->d_y);
		}

		total_energy += (0.5f)*(this_ball->mass)*((this_ball->d_x * this_ball->d_x)+(this_ball->d_y * this_ball->d_y));
	}
	return send_back_info;
};
