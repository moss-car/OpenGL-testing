#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif
#include <iostream>
#include <stdexcept>
#include <memory>
#include <cmath>
#include <OpenGL/gl3.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <shader.h>
#include <camera.h>

#define V_SHAD_PATH "../data/shader/vert1.vs"
#define F_SHAD_PATH "../data/shader/frag1.fs"
#define L_SHAD_PATH "../data/shader/light.fs"
#define LV_SHAD_PATH "../data/shader/light.vs"
#define RENDER_MODE GL_FILL

float vertices[] = {
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
    -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
    -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
    -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
     0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
    -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
     0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
    -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
};

static float aspect = 800.0f / 600.0f;
static float saved_cursor_x = -1, saved_cursor_y = -1;
static float prev_time;

InteractiveCamera camera = InteractiveCamera(glm::vec3(0.0f, 0.0f, 3.0f));

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
    aspect = (float) width / (float) height;
}

void cursor_position_callback(GLFWwindow *window, double xpos, double ypos) {
    double del_x = (saved_cursor_x > 0) ? xpos - saved_cursor_x : 0;
    double del_y = (saved_cursor_y > 0) ? saved_cursor_y - ypos : 0;

    saved_cursor_x = xpos;
    saved_cursor_y = ypos;

    camera.processCursor(static_cast<float>(del_x), static_cast<float>(del_y));
}

void process_input(GLFWwindow *window, float del_time) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        camera.processForward(del_time);
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        camera.processBackward(del_time);
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        camera.processLeft(del_time);
    }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        camera.processRight(del_time);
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

    GLFWwindow *window = glfwCreateWindow(800, 600, "TestWindow_GL", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create window\n";
        glfwTerminate();
        return NULL;
    }

    int sWidth, sHeight;
    glfwMakeContextCurrent(window);
    glfwGetFramebufferSize(window, &sWidth, &sHeight);
    glViewport(0, 0, sWidth, sHeight);

    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);

    return window;
}

int main(int argc, char **argv) {

    GLFWwindow *window = windowSetup(); 
    if (!window) return -1;

    const GLubyte *renderer = glGetString(GL_RENDERER);
    const GLubyte *version = glGetString(GL_VERSION);

    std::cout << "Renderer: " << renderer << std::endl;
    std::cout << "OpenGL Version Supported: " << version << std::endl;
    
    std::unique_ptr<Shader> cubeShader, lightShader;

    try {
        cubeShader = std::make_unique<Shader>(V_SHAD_PATH, F_SHAD_PATH);
        lightShader = std::make_unique<Shader>(LV_SHAD_PATH, L_SHAD_PATH);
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
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_C);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *) (sizeof(float) * 3));
    glEnableVertexAttribArray(1);

    GLuint light_VAO;
    glGenVertexArrays(1, &light_VAO);
    glBindVertexArray(light_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO_P);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    glPolygonMode(GL_FRONT_AND_BACK, RENDER_MODE);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    while(!glfwWindowShouldClose(window)) {

        float time = static_cast<float>(glfwGetTime());
        float dt = time - prev_time;
        prev_time = time;
        process_input(window, dt);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 view = camera.getViewMat();
        glm::mat4 proj = glm::perspective(glm::radians(camera.fov), aspect, 0.5f, 100.0f);

        //lighting rendering
        glm::vec3 lightColor_0(0.9f, 0.6f, 0.9f), lightColor_1(0.9f, 0.9f, 0.6f);
        glm::vec3 lightPos(3 * sin(time), 0.0f, 3 * cos(time));
        glm::vec3 light2Pos(3 * cos(time), 3 * sin(time), 0.0f);
        glm::mat4 model(1.0f);
        model = glm::translate(model, lightPos);
        glBindVertexArray(light_VAO);
        lightShader->use();
        lightShader->set("model", model);
        lightShader->set("view", view);
        lightShader->set("proj", proj);
        lightShader->set("color", lightColor_0);

        glDrawArrays(GL_TRIANGLES, 0, 36);

        model = glm::translate(glm::mat4(1.0f), light2Pos);
        lightShader->set("model", model);
        lightShader->set("color", lightColor_1);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        //cube rendering
        model = glm::mat4(1.0f);

        glBindVertexArray(VAO);
        cubeShader->use();
        cubeShader->set("model", model);
        cubeShader->set("view", view);
        cubeShader->set("proj", proj);
        cubeShader->set("base", glm::vec3(0.8f, 0.8f, 1.0f));
        cubeShader->set("ls_0", lightPos);
        cubeShader->set("lc_0", lightColor_0);
        cubeShader->set("ls_1", light2Pos);
        cubeShader->set("lc_1", lightColor_1);

        glDrawArrays(GL_TRIANGLES, 0, 36);

        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}