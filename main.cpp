
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <glad/gl.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

// Зчитування тексту шейдера з файлу
std::string readShaderFile(const std::string& filePath) {
    std::ifstream shaderFile(filePath);

    if (!shaderFile.is_open()) {
        std::cerr << "Не вдалося відкрити файл шейдера: " << filePath << std::endl;
        return "";
    }

    std::stringstream shaderStream;
    shaderStream << shaderFile.rdbuf();

    return shaderStream.str();
}

// Компіляція шейдера
unsigned int compileShader(unsigned int type, const std::string& source) {
    unsigned int shader = glCreateShader(type);

    const char* sourceCode = source.c_str();
    glShaderSource(shader, 1, &sourceCode, nullptr);
    glCompileShader(shader);

    int success;
    char infoLog[512];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Помилка компіляції шейдера:\n" << infoLog << std::endl;
    }

    return shader;
}

// Створення та компонування шейдерної програми
unsigned int createShaderProgram() {
    // Зчитуємо код шейдерів із файлів
    std::string vertexSource = readShaderFile("shaders/vertex.glsl");
    std::string fragmentSource = readShaderFile("shaders/fragment.glsl");

    if (vertexSource.empty() || fragmentSource.empty()) {
        return 0;
    }

    // Компілюємо шейдери
    unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    unsigned int fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    // Створюємо шейдерну програму
    unsigned int shaderProgram = glCreateProgram();

    // Приєднуємо шейдери до програми
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    // Компонуємо програму
    glLinkProgram(shaderProgram);

    int success;
    char infoLog[512];

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
        std::cerr << "Помилка компонування шейдерної програми:\n"
                  << infoLog << std::endl;
    }

    // Видаляємо окремі шейдери після компонування
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return success ? shaderProgram : 0;
}

// Обробка зміни розміру вікна
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

int main() {

    // Ініціалізація GLFW
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW!" << std::endl;
        return -1;
    }

    // Налаштування версії OpenGL
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Створення вікна
    GLFWwindow* window = glfwCreateWindow(
        1000,
        700,
        "3D Viewer",
        nullptr,
        nullptr
    );

    if (window == nullptr) {
        std::cerr << "Failed to create GLFW window!" << std::endl;
        glfwTerminate();
        return -1;
    }

    // Активація OpenGL-контексту
    glfwMakeContextCurrent(window);

    // Ініціалізація GLAD
    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD!" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Налаштування області відображення
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glViewport(0, 0, 1000, 700);

    std::cout << "OpenGL initialized successfully!" << std::endl;
    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;

    // Створення шейдерної програми
    unsigned int shaderProgram = createShaderProgram();

    if (shaderProgram == 0) {
        std::cerr << "Не вдалося створити шейдерну програму!" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // Координати вершин трикутника
    float vertices[] = {
        -0.5f, -0.5f, 0.0f,
        0.5f, -0.5f, 0.0f,
        0.0f,  0.5f, 0.0f
    };

    // Створення VAO та VBO
    unsigned int VAO;
    unsigned int VBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // Активуємо VAO
    glBindVertexArray(VAO);

    // Передаємо координати вершин у буфер
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Налаштовуємо атрибути вершин
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Від'єднуємо буфери
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // Основний цикл програми
    while (!glfwWindowShouldClose(window)) {

        // Очищення екрану
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Використовуємо шейдерну програму
        glUseProgram(shaderProgram);

        // Активуємо VAO
        glBindVertexArray(VAO);

        // Малюємо трикутник
        glDrawArrays(GL_TRIANGLES, 0, 3);

        // Від'єднуємо VAO
        glBindVertexArray(0);

        // Оновлення вікна
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Звільнення ресурсів OpenGL
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    // Завершення роботи
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
