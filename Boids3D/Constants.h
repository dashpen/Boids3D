#pragma once

namespace Constants {
	static constexpr int NUM_BOIDS = 50;
	static constexpr float SCALE_FACTOR = 1000.0f; // Scale factor for converting between world coordinates and OpenGL coordinates
	static constexpr float VERTICAL_BOUNDARY = 1.0f * SCALE_FACTOR; // Top boundary in world coordinates
	static constexpr float HORIZONTAL_BOUNDARY = 1.0f * SCALE_FACTOR; // Bottom boundary in world coordinates
	static constexpr int FRAMES_PER_SECOND = 165;
}
