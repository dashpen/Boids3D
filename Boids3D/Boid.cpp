#include "Boid.h"
#include <memory>
#include <string_view>
#include <glm/glm.hpp>
#include <glad/glad.h>
#include <iostream>
#include "Shader.h"
#include "Constants.h"

Boid::Boid()
{
	this->position = glm::vec2(0.0f, 0.0f);
	this->velocity = glm::vec2(1.0f, 0.0f);
	this->heading = glm::normalize(this->velocity);
}

Boid::Boid(const glm::vec2& position, const glm::vec2& velocity)
{
	this->position = position;
	this->velocity = velocity;
	this->heading = glm::normalize(velocity);
}

void Boid::update() {
	int numBoids = boids.size();
	glm::vec2 acceleration(0.0f, 0.0f);
	for (int i = 0; i < numBoids; ++i)
	{
		float maxAcceleration = maxForce; // Define a maximum acceleration for the boid
		if (&boids[i] == this) continue; // Avoid self-comparison
		glm::vec2 direction = boids[i].position - this->position;
		float distance = glm::length(direction);
		if (distance > visionDistance) continue;
		
		glm::vec2 heading = this->heading;
		float angle = glm::degrees(glm::acos(glm::dot(glm::normalize(direction), heading)));
		if (angle > maxVisionAngle || angle < minVisionAngle) continue;

		// Implement behavior based on the other boid's position and heading
		// For example, you could adjust this boid's heading or position
		
		glm::vec2 collisionAvoidanceForce = glm::vec2(0.0f, 0.0f);
		if (distance < idealDistance) {
			collisionAvoidanceForce = glm::normalize(this->position - boids[i].position) * (idealDistance - distance) * 1000.0f;
			//collisionAvoidanceForce = glm::vec2(1000.0f, 1000.0f); // Apply a fixed force to avoid collision
		}
		acceleration += collisionAvoidanceForce;
	}
	float timeStep = 1.0f / Constants::FRAMES_PER_SECOND; // Assuming a fixed time step for simplicity
	this->velocity = glm::normalize(this->velocity + acceleration * timeStep) * maxSpeed;
	// this->velocity = glm::normalize(this->velocity + acceleration) * maxSpeed;
	this->heading = glm::normalize(this->velocity);
	float x = this->position.x + this->velocity.x * timeStep;
	float y = this->position.y + this->velocity.y * timeStep;

	if (x > Constants::HORIZONTAL_BOUNDARY) x = -Constants::HORIZONTAL_BOUNDARY;
	if (x < -Constants::HORIZONTAL_BOUNDARY) x = Constants::HORIZONTAL_BOUNDARY;
	if (y > Constants::VERTICAL_BOUNDARY) y = -Constants::VERTICAL_BOUNDARY;
	if (y < -Constants::VERTICAL_BOUNDARY) y = Constants::VERTICAL_BOUNDARY;
	this->position = glm::vec2(x, y);
	this->heading = glm::normalize(this->velocity);
}

// void Boid::checkIfColliding(Boid* otherBoids, int numBoids)
// {
// 	for (int i = 0; i < numBoids; ++i)
// 	{
// 		if (&otherBoids[i] == this) continue; // Avoid self-comparison
// 		glm::vec2 direction = otherBoids[i].position - this->position;
// 		float distance = glm::length(direction);
// 	}
// }

Shader Boid::shader = Shader(); // Define the shader as a static member
std::array<Boid, Constants::NUM_BOIDS> Boid::boids{};
void Boid::initializeShader(std::string_view vertexPath, std::string_view fragmentPath) {
	shader = Shader(vertexPath.data(), fragmentPath.data());
}

void Boid::render() {
	shader.use();
	shader.setVec2("boidPosition", this->position / Constants::SCALE_FACTOR);
	glm::mat2 rotationMatrix = glm::mat2(this->heading, glm::vec2(-this->heading.y, this->heading.x));
	float scale = 1.0f / Constants::SCALE_FACTOR; // Scale down the boid size
	glm::mat2 scaleMatrix = glm::mat2(scale, 0.0f, 0.0f, scale); // Scale down the boid size
	glm::mat2 transformMatrix = rotationMatrix * scaleMatrix; // Combine rotation and scaling
	shader.setMat2("boidTransform", transformMatrix);
	glDrawArrays(GL_TRIANGLES, 0, 3);
}

void Boid::init() {
	Boid::initializeShader("boid.vert", "boid.frag");

	for (size_t i = 0; i < boids.size(); ++i)
	{
		glm::vec2 randomPosition = glm::vec2(
			(static_cast<float>(std::rand()) / RAND_MAX) * 2.0f * Constants::HORIZONTAL_BOUNDARY - Constants::HORIZONTAL_BOUNDARY,
			(static_cast<float>(std::rand()) / RAND_MAX) * 2.0f * Constants::VERTICAL_BOUNDARY - Constants::VERTICAL_BOUNDARY
		);
		float randomAngle = static_cast<float>(std::rand()) / RAND_MAX * 2.0f * 3.14159265358979323846f; // Random angle in radians
		float speed = Boid::maxSpeed;
		glm::vec2 randomVelocity = glm::vec2(
			cos(randomAngle) * speed,
			sin(randomAngle) * speed
		);
		boids[i] = Boid(randomPosition, randomVelocity);
	}
}

void Boid::loop() {
	for (size_t i = 0; i < boids.size(); ++i)
	{
		boids[i].update();
		boids[i].render();
	}
}