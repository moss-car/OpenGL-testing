#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif
#include <iostream>
#include <stdexcept>
#include <memory>
#include <OpenGL/gl3.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <shader.h>

#define V_SHAD_PATH "../data/shader/vert1.vs"
#define F_SHAD_PATH "../data/shader/frag1.fs"
#define RENDER_MODE GL_FILL

const float verticies[] = {
    -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
     0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
     0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
     0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
};

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
}

void process_input(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

GLFWwindow *windowSetup() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialise glfw\n";
        return NULL;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);

    GLFWwindow *window = glfwCreateWindow(800, 800, "TestWindow_GL", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create window\n";
        glfwTerminate();
        return NULL;
    }

    int sWidth, sHeight;
    glfwMakeContextCurrent(window);
    glfwGetFramebufferSize(window, &sWidth, &sHeight);
    glViewport(0, 0, sWidth, sHeight);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    return window;
}

int main(int argc, char **argv) {

    GLFWwindow *window = windowSetup(); 
    if (!window) return -1;

    const GLubyte *renderer = glGetString(GL_RENDERER);
    const GLubyte *version = glGetString(GL_VERSION);

    std::cout << "Renderer: " << renderer << std::endl;
    std::cout << "OpenGL Version Supported: " << version << std::endl;
    
    std::unique_ptr<Shader> myShader;

    try {
        myShader = std::make_unique<Shader>(V_SHAD_PATH, F_SHAD_PATH);
    } catch (const std::exception &e){
        std::cerr << "Error: " << e.what() << std::endl;
        return -1;
    }

    GLuint VBO_P, VBO_C, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO_P);
    glGenBuffers(1, &VBO_C);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_P);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticies), verticies, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    glPolygonMode(GL_FRONT_AND_BACK, RENDER_MODE);
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);

    while(!glfwWindowShouldClose(window)) {
        process_input(window);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glBindVertexArray(VAO);
        int uniformLocation = glGetUniformLocation(myShader->ID, "ofs");
        int transMatrixLoc = glGetUniformLocation(myShader->ID, "trans");

        glm::mat4 trans = glm::mat4(1.0f);
        trans = glm::translate(trans, glm::vec3(0.5f, -0.5f, 0.0f));
        trans = glm::rotate(trans, (float) glfwGetTime(), glm::vec3(0.0f, 0.0f, 1.0f));

        myShader->use();
        glUniform1f(uniformLocation, 0.0f);
        glUniformMatrix4fv(transMatrixLoc, 1, GL_FALSE, glm::value_ptr(trans));

        glDrawArrays(GL_TRIANGLES, 0, 3);

        trans = glm::mat4(1.0f);
        trans = glm::translate(trans, glm::vec3(-0.5f, 0.5f, 0.0f));
        trans = glm::scale(trans, glm::vec3(sin(glfwGetTime())));
        glUniformMatrix4fv(transMatrixLoc, 1, GL_FALSE, glm::value_ptr(trans));

        glDrawArrays(GL_TRIANGLES, 0, 6);

        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}