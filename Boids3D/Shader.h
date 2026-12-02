#pragma once
#include <glm/glm.hpp>
#include <string_view>

class Shader {
public:
    unsigned int ID;
    Shader();
    Shader(const char* vertexPath, const char* fragmentPath);
    void use();
    void setMat2(std::string_view name, const glm::mat2 &mat);
    void setVec2(std::string_view name, const glm::vec2 &vec);
/*    void setMat4(const std::string &name, const glm::mat4 &mat) const;
    void setVec3(const std::string &name, const glm::vec3 &value) const;
    void setFloat(const std::string &name, float value) const;*/
private:
    unsigned int compileShader(const char* source, unsigned int type);
};