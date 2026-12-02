#pragma once

#include <glm/glm.hpp> 
#include <array>
#include <string_view>
#include "Shader.h"
#include "Constants.h"

class Boid
{
public:
	Boid();
	Boid(const glm::vec2& position, const glm::vec2& heading);
	void update();
	void render();
	static void initializeShader(std::string_view vertexPath, std::string_view fragmentPath);
	static void init();
	static void loop();
	void checkIfColliding(Boid* otherBoids, int numBoids);
	//static constexpr float vertices[] = {
	//	-0.025f, -0.025f,
	//	 0.025f, -0.025f,
	//	 0.0f,  0.05f,
	//};
	//static constexpr float vertices[] = {
	//	-0.025f, -0.025f,
	//	 -0.025f, 0.025f,
	//	 0.05f,  0.0f,
	//};
	static constexpr float vertices[] = {
		-25.0f, -25.0f,
		-25.0f, 25.0f,
		 50.0f,  00.0f,
	};
	static constexpr float vertexColors[] = {
		0.0f, 0.5f, 0.5f,
		0.0f, 0.5f, 0.5f,
		0.0f, 0.5f, 0.5f
	};
	static constexpr float minVisionAngle = -120.0f;
	static constexpr float maxVisionAngle = 120.0f;

	// static constexpr float minVisionAngle = -180.0f;
	// static constexpr float maxVisionAngle = 180.0f;
	static constexpr float visionDistance = 400.0f;
	static constexpr float idealDistance = 150.0f;
	static constexpr float maxSpeed = 1000.0f;
	static constexpr float maxForce = 10.0f;
private:
	glm::vec2 position;
	glm::vec2 velocity;
	glm::vec2 heading;
	static Shader shader;
	static std::array<Boid, Constants::NUM_BOIDS> boids;
};