#include <GLFW/glfw3.h>
#include <GL/gl.h>

#include <iostream>
#include <vector>
#include <cmath>

struct vec3 {
    float x, y, z;

    vec3() : x(0), y(0), z(0) {}
    vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    vec3 operator*(const vec3& other) const {
        return vec3(x * other.x, y * other.y, z * other.z);
    }

    vec3 operator*(const std::vector<vec3> &others) const {
        const vec3 helper = {x, y, z};
        vec3 res;

        res.x = others[0].x * helper.x + others[0].y * helper.y + others[0].z * helper.z;
        res.y = others[1].x * helper.x + others[1].y * helper.y + others[1].z * helper.z;
        res.z = others[2].x * helper.x + others[2].y * helper.y + others[2].z * helper.z;
        return res;
    }
};


// g++ main.cpp -lGL -lglfw -o main

int main() {

    vec3 v1(-0.5,    -0.5,      1);
    vec3 v2(0,       0.5,       1);
    vec3 v3(0.5,     -0.5,      1);

    GLFWwindow* window;

    if (!glfwInit()) {
        return 1;
    }

    window = glfwCreateWindow(800, 600, "Matrizes", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    /* Make the window's context current */
    glfwMakeContextCurrent(window);

    vec3 w1 = {v1.x, v1.y, v1.z};
    vec3 w2 = {v2.x, v2.y, v2.z};
    vec3 w3 = {v3.x, v3.y, v3.z};

    float tx = 0.5;
    float ty = 0.5;
    std::vector<vec3> matTranslacao = {{1, 0, tx}, {0, 1, ty}, {0, 0, 1}};

    float sx = 0.5;
    float sy = 1.0;
    std::vector<vec3> matEscala = {{sx, 0, 0}, {0, sy, 0}, {0, 0, 1}};

    std::vector<vec3> matReflexao = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};

    float shx = 0.5;
    std::vector<vec3> matCisalhamento = {{1, shx, 0}, {0, 1, 0}, {0, 0, 1}};

    float alpha = M_PI;
    std::vector<vec3> matRotacao = {{std::cos(alpha), -std::sin(alpha), 0}, {std::sin(alpha), std::cos(alpha), 0}, {0, 0, 1}};

    /* Loop until the user closes the window */
    while (!glfwWindowShouldClose(window))
    {
        /* Render here */
        glClear(GL_COLOR_BUFFER_BIT);

        glBegin(GL_TRIANGLES);
            glColor3f(1, 1, 1);

            // // Desenhar o triângulo base
            // glVertex2f(w1.x, w1.y);
            // glVertex2f(w2.x, w2.y);
            // glVertex2f(w3.x, w1.y);

            // Translação
            glVertex2f((w1 * matTranslacao).x, (w1 * matTranslacao).y);
            glVertex2f((w2 * matTranslacao).x, (w2 * matTranslacao).y);
            glVertex2f((w3 * matTranslacao).x, (w1 * matTranslacao).y);

            // // Escala
            // glVertex2f((w1 * matEscala).x, (w1 * matEscala).y);
            // glVertex2f((w2 * matEscala).x, (w2 * matEscala).y);
            // glVertex2f((w3 * matEscala).x, (w1 * matEscala).y);

            // // Cisalhamento
            // glVertex2f((w1 * matCisalhamento).x, (w1 * matCisalhamento).y);
            // glVertex2f((w2 * matCisalhamento).x, (w2 * matCisalhamento).y);
            // glVertex2f((w3 * matCisalhamento).x, (w1 * matCisalhamento).y);

            // // Rotação
            // glVertex2f((w1 * matRotacao).x, (w1 * matRotacao).y);
            // glVertex2f((w2 * matRotacao).x, (w2 * matRotacao).y);
            // glVertex2f((w3 * matRotacao).x, (w1 * matRotacao).y);
        glEnd();

        /* Swap front and back buffers */
        glfwSwapBuffers(window);

        /* Poll for and process events */
        glfwPollEvents();
    }

    glfwTerminate();

    return 0;
}