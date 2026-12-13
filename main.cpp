
#include <iostream>
#include <glm/glm.hpp>
#include <GLFW/glfw3.h>

int main() {
    // Перевіряємо роботу бібліотеки GLM
    glm::vec3 position(1.0f, 2.0f, 3.0f);

    std::cout << "3D Viewer started!" << std::endl;
    std::cout << "Position: "
              << position.x << ", "
              << position.y << ", "
              << position.z << std::endl;

    // Перевіряємо ініціалізацію GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW!" << std::endl;
        return -1;
    }

    std::cout << "GLFW initialized successfully!" << std::endl;

    glfwTerminate();

    return 0;
}
