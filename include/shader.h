#pragma once
#include <GLFW/glfw3.h>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>

class Shader {
public:
    GLuint ID;

    Shader(const char *vertex_path, const char *fragment_path) {
        std::string vertex_code, fragment_code;
        std::ifstream v_shader_file, f_shader_file;
        v_shader_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);
        f_shader_file.exceptions(std::ifstream::failbit | std::ifstream::badbit);

        try {
            v_shader_file.open(vertex_path);
            f_shader_file.open(fragment_path);
            std::stringstream v_shader_stream, f_shader_stream;
            v_shader_stream << v_shader_file.rdbuf();
            f_shader_stream << f_shader_file.rdbuf();

            v_shader_file.close(); f_shader_file.close();

            vertex_code = v_shader_stream.str();
            fragment_code = f_shader_stream.str();
        } catch (std::ifstream::failure e) {
            std::cout << "ERROR::SHADER::FILE_READ_FAILED\n" << e.what() << std::endl;
        }

        const char *v_string = vertex_code.c_str();
        const char *f_string = fragment_code.c_str();

        GLuint vertex, fragment;

        vertex = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertex, 1, &v_string, NULL);
        glCompileShader(vertex);

        int success; char error_log[512];
        glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(vertex, 512, NULL, error_log);
            std::cerr << "ERROR::SHADER::VERTEX::COMPILE_FAILED\n" << error_log << std::endl;
            throw std::runtime_error("Create shader failed");
        }

        fragment = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragment, 1, &f_string, NULL);
        glCompileShader(fragment);

        glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(fragment, 512, NULL, error_log);
            std::cerr << "ERROR::SHADER::FRAGMENT::COMPILE_FAILED\n" << error_log << std::endl;
            glDeleteShader(vertex);
            throw std::runtime_error("Create shader failed");
        }

        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);

        glGetProgramiv(ID, GL_LINK_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(ID, 512, NULL, error_log);
            std::cerr << "ERROR::PROGRAM::LINKING_FAILED\n" << error_log << std::endl;
            glDeleteShader(vertex); glDeleteShader(fragment);
            throw std::runtime_error("Create shader failed");
        }

        glDeleteShader(vertex); glDeleteShader(fragment);



    }

    ~Shader() {
        glDeleteProgram(ID);
    }

    void use() {
        glUseProgram(ID);
    }

    void setUniform(const std::string &name, bool value) const;
    void setUniform(const std::string &name, int value) const;
    void setUniform(const std::string &name, float value) const;
};