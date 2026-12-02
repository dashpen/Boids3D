// Boids1.cpp : Defines the entry point for the application.M
//

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <array>
#include <chrono>
#include <thread>
#include <cmath>
#include <cstdlib>
#include <iostream>

#include "Shader.h"
#include "Constants.h"
#include "Boid.h"


int main()
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(800, 600, "Boids3D", NULL, NULL);
	if (!window)
	{
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	glfwSetKeyCallback(window, [](GLFWwindow* window, int key, int scancode, int action, int mods) {
		if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
			glfwSetWindowShouldClose(window, GLFW_TRUE);
		});

	unsigned int VBO, VAO;
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(Boid::vertices), Boid::vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	Boid::initializeShader("boid.vert", "boid.frag");

	constexpr int NUM_BOIDS = Constants::NUM_BOIDS;
	std::array<Boid, NUM_BOIDS> boids;
	for (int i = 0; i < NUM_BOIDS; ++i)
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

	//constexpr auto microsecondsPerFrame = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::seconds(1)) / Constants::FRAMES_PER_SECOND;
	constexpr auto microsecondsPerFrame = std::chrono::microseconds(1000000 / Constants::FRAMES_PER_SECOND);
	int frameNumber = 0;
	auto lastTime = std::chrono::high_resolution_clock::now();
	while (!glfwWindowShouldClose(window))
	{
		auto frameStart = std::chrono::high_resolution_clock::now();
		glClearColor(0.3f, 0.3f, 0.5f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		glBindVertexArray(VAO);
		for (int i = 0; i < NUM_BOIDS; ++i)
		{
			boids[i].update(boids.data(), NUM_BOIDS);
			boids[i].render();
		}
		glfwSwapBuffers(window);
		glfwPollEvents();
		auto frameEnd = std::chrono::high_resolution_clock::now();
		auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(frameEnd - frameStart);

        if (elapsed < microsecondsPerFrame) {
            auto time_remaining = microsecondsPerFrame - elapsed;

            // 1. Cooperative Sleep: OS scheduler gives up CPU if remaining time is large.
            // We use a 2ms threshold. Sleep for slightly less than the remaining time.
            if (time_remaining > std::chrono::milliseconds(16)) {
                std::this_thread::sleep_for(time_remaining - std::chrono::milliseconds(15));
            }

            // 2. High-Precision Spin Lock: Burn remaining CPU cycles for sub-millisecond accuracy.
            while (std::chrono::high_resolution_clock::now() - frameStart < microsecondsPerFrame) {
			#if defined(_MSC_VER)
				__nop(); // MSVC Compiler hint to prevent pipeline stalls
			#elif defined(__GNUC__) || defined(__clang__)
				asm volatile("nop"); // GCC/Clang optimization barrier
			#endif
			}
		}
		static constexpr bool enableFPSCounter = false;
		if (enableFPSCounter && ++frameNumber % Constants::FRAMES_PER_SECOND == 0) {
			std::cout << "Frame: " << frameNumber << " Time: " << std::chrono::duration_cast<std::chrono::milliseconds>(frameEnd - lastTime).count() << " ms" << std::endl;
			std::cout << "FPS: " << frameNumber * 1000 / std::chrono::duration_cast<std::chrono::milliseconds>(frameEnd - lastTime).count() << std::endl;
			frameNumber = 0;
			lastTime = frameEnd;
		}
	}

	glfwTerminate();
	return 0;
}
