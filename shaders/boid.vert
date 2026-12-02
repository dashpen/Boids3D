#version 330 core
layout (location = 0) in vec2 vertex;
uniform vec2 boidPosition;
uniform mat2 boidTransform;
// uniform float boidHeading;

void main()
{
	vec2 transformedVertex = boidTransform * vertex;
	// Rotate the vertex based on the boid's heading
	// float cosTheta = cos(boidHeading);
	// float sinTheta = sin(boidHeading);
	// vec2 rotatedVertex = vec2(
		// transformedVertex.x * cosTheta - transformedVertex.y * sinTheta,
		// transformedVertex.x * sinTheta + transformedVertex.y * cosTheta
	// );
	// Translate the vertex to the boid's position
	gl_Position = vec4(transformedVertex + boidPosition, 0.0, 1.0);
}