#define GLEW_DLL
#define GLFW_DLL
#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

int main() {
    if (!glfwInit()) {
        std::cerr << "Ошибка инициализации GLFW" << std::endl;
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(512, 512, "Star 4-points", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        return -1;
    }

    while (!glfwWindowShouldClose(window)) {
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        glViewport(0, 0, width, height);

        glClearColor(0.5f, 0.2f, 0.7f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glBegin(GL_TRIANGLE_FAN);
        // Центральная точка
        glColor3f(1.0f, 1.0f, 1.0f);
        glVertex2f(0.0f, 0.0f);

        // 1. Верхний луч
        glColor3f(0.0f, 1.0f, 0.0f); glVertex2f(0.0f, 0.5f);
        glColor3f(0.0f, 0.5f, 0.0f); glVertex2f(0.15f, 0.15f);

        // 2. Правый луч
        glColor3f(0.0f, 1.0f, 0.0f); glVertex2f(0.5f, 0.0f);
        glColor3f(0.0f, 0.5f, 0.0f); glVertex2f(0.15f, -0.15f);

        // 3. Нижний луч
        glColor3f(0.0f, 1.0f, 0.0f); glVertex2f(0.0f, -0.5f);
        glColor3f(0.0f, 0.5f, 0.0f); glVertex2f(-0.15f, -0.15f);

        // 4. Левый луч
        glColor3f(0.0f, 1.0f, 0.0f); glVertex2f(-0.5f, 0.0f);
        glColor3f(0.0f, 0.5f, 0.0f); glVertex2f(-0.15f, 0.15f);

        // Замыкание
        glColor3f(0.0f, 1.0f, 0.0f); glVertex2f(0.0f, 0.5f);
        glEnd();

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}