#include <stdio.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#define IC_SENSITIVITY 0.2f
class InteractiveCamera
{
private:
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
    glm::vec3 camPos;
    float fov = 45.0f;

    glm::mat4 lookAt(glm::vec3 eye, glm::vec3 target, glm::vec3 up) {
        glm::vec3 forward = glm::normalize(target - eye);
        glm::vec3 right   = glm::normalize(glm::cross(forward, up));
        glm::vec3 camUp   = glm::cross(right, forward);

        glm::mat4 view(1.0f);

        // Rotation
        view[0][0] = right.x;
        view[1][0] = right.y;
        view[2][0] = right.z;

        view[0][1] = camUp.x;
        view[1][1] = camUp.y;
        view[2][1] = camUp.z;

        view[0][2] = -forward.x;
        view[1][2] = -forward.y;
        view[2][2] = -forward.z;

        glm::mat4 trans(1.0f);

        // Translation
        trans[3][0] = -eye.x;
        trans[3][1] = -eye.y;
        trans[3][2] =  -eye.z;

        return view * trans;
    }

    // InteractiveCamera(glm::vec3 pos, float pitch, float yaw) : 
    //     camPos(pos), pitch(pitch), yaw(yaw) {};
    InteractiveCamera(glm::vec3 pos) : camPos(pos), pitch(0.0f), yaw(-90.0f) {}
    // InteractiveCamera() : camPos(glm::vec3(0.0f)), pitch(0.0f), yaw(270.0f) {};

    glm::mat4 getViewMat() {
        glm::vec3 camDir = getCamDir();

        return lookAt(camPos, camDir + camPos, camUp);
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
