#include <stdio.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#define IC_SENSITIVITY 0.2f
class InteractiveCamera
{
private:
    glm::vec3 camPos;
    float pitch, yaw;
    glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);

    glm::vec3 getCamDir() {
        return glm::vec3(
            cos(glm::radians(yaw)) * cos(glm::radians(pitch)),
            sin(glm::radians(pitch)),
            sin(glm::radians(yaw)) * cos(glm::radians(pitch))
        );
    }

    
public:
    float fov = 45.0f;

    // InteractiveCamera(glm::vec3 pos, float pitch, float yaw) : 
    //     camPos(pos), pitch(pitch), yaw(yaw) {};
    InteractiveCamera(glm::vec3 pos) : camPos(pos), pitch(0.0f), yaw(-90.0f) {}
    // InteractiveCamera() : camPos(glm::vec3(0.0f)), pitch(0.0f), yaw(270.0f) {};

    glm::mat4 getViewMat() {
        glm::vec3 camDir = getCamDir();

        return glm::lookAt(camPos, camDir + camPos, camUp);
    }

    void processCursor(float x_ofs, float y_ofs) {
        yaw += IC_SENSITIVITY * x_ofs;
        pitch += IC_SENSITIVITY * y_ofs;

        if (pitch > 89.0f) {
            pitch = 89.0f;
        } else if (pitch < -89.0f) {
            pitch = -89.0f;
        }
    }

    void processForward(float del_time) {
        glm::vec3 frontDir = getCamDir();
        camPos += frontDir * del_time;
    }

    void processBackward(float del_time) {
        glm::vec3 backDir = -1.0f * getCamDir();
        camPos += backDir * del_time;
    }

    void processLeft(float del_time) {
        glm::vec3 leftDir = -1.0f * glm::cross(getCamDir(), camUp);
        camPos += leftDir * del_time;
    }

    void processRight(float del_time) {
        glm::vec3 rightDir = glm::cross(getCamDir(), camUp);
        camPos += rightDir * del_time;
    }
};
