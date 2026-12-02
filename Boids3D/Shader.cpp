#include "Shader.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <stdexcept>

Shader::Shader() {
	ID = 0;
}
Shader::Shader(const char* vertexPath, const char* fragmentPath) {
	// Load and compile shaders
	unsigned int vertexShader = compileShader(vertexPath, GL_VERTEX_SHADER);
	unsigned int fragmentShader = compileShader(fragmentPath, GL_FRAGMENT_SHADER);
	// Create shader program
	ID = glCreateProgram();
	glAttachShader(ID, vertexShader);
	glAttachShader(ID, fragmentShader);
	glLinkProgram(ID);
	// Check for linking errors
	int success;
	char infoLog[512];
	glGetProgramiv(ID, GL_LINK_STATUS, &success);
	if (!success) {
		glGetProgramInfoLog(ID, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
	}
	// Delete the shaders as they're linked into our program now and no longer necessary
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

unsigned int Shader::compileShader(const char* path, unsigned int type) {
	std::filesystem::path shaderPath(path);
	if (!shaderPath.is_absolute()) {
		shaderPath = std::filesystem::path(BOIDS_SHADER_DIR) / shaderPath;
	}
	std::ifstream shaderFile(shaderPath);
	if (!shaderFile) {
		throw std::runtime_error("Could not open shader file: " + shaderPath.string());
	}
	std::stringstream shaderStream;
	shaderStream << shaderFile.rdbuf();
	shaderFile.close();
	std::string sourceStr = shaderStream.str();
	const char* source = sourceStr.c_str();

	// unsigned int shader = glCreateShader(type);
	GLuint shader = glCreateShader(type);
	glShaderSource(shader, 1, &source, NULL);
	glCompileShader(shader);
	// Check for compilation errors
	int success;
	char infoLog[512];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::COMPILATION_FAILED\n" << infoLog << std::endl;
	}
	return shader;
}

void Shader::setVec2(std::string_view name, const glm::vec2 &vec) {
	unsigned int location = glGetUniformLocation(ID, name.data());
	if (location == -1) {
		std::cout << "ERROR::SHADER::UNIFORM_NOT_FOUND\n" << name << std::endl;
		return;
	}
	this->use();
	glUniform2f(location, vec.x, vec.y);
}

void Shader::setMat2(std::string_view name, const glm::mat2 &mat) {
	unsigned int location = glGetUniformLocation(ID, name.data());
	if (location == -1) {
		std::cout << "ERROR::SHADER::UNIFORM_NOT_FOUND\n" << name << std::endl;
		return;
	}
	this->use();
	glUniformMatrix2fv(location, 1, GL_FALSE, &mat[0][0]);
}

void Shader::use() {
	if (!ID) {
		std::cout << "ERROR::SHADER::PROGRAM_NOT_CREATED" << std::endl;
		return;
	}
	glUseProgram(ID);
}
