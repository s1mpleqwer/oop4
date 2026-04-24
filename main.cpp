#include "glad/glad.h"
#include <GLFW/glfw3.h>//созданиt окна и обработки ввода
#include <glm/glm.hpp>//математика (векторы, матрицы)
#include <glm/gtc/matrix_transform.hpp> //ф-ии трансформации (вращение, перенос)
#include <vector>
#include "Shader.h"
#include "Camera.h"
#include "Cube.h" 

Camera camera(glm::vec3(0.0f, 0.0f, 15.0f));//начальная позиция кубиков
bool showExtraCube = false;//флаг для 2 куба

//обработка клавы, эта функция вызывается каждый кадр
void processInput(GLFWwindow* window, float deltaTime) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.ProcessKeyboard("FORWARD", deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.ProcessKeyboard("BACKWARD", deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.ProcessKeyboard("LEFT", deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.ProcessKeyboard("RIGHT", deltaTime);

    static bool spacePressed = false;
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !spacePressed ) {
        showExtraCube = !showExtraCube;
        spacePressed = true;//защита чтобы не мигало
    }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE) spacePressed = false;
}

int main() {
    glfwInit();
    GLFWwindow* window = glfwCreateWindow(800, 600, "Oop Lab 4", NULL, NULL);
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
    glEnable(GL_DEPTH_TEST); //чтобы кубики были выпуклыми а не впуклыми

    //подгружаем шейдеры
    Shader ourShader("vertex_shader.glsl", "fragment_shader.glsl");
    //создаем объект куба
    Cube cubeEntity;

    float lastFrame = 0.0f;//расчет времени кадра

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = glfwGetTime();
       
        processInput(window, 0.001f);

        glClearColor(0.1f, 0.1f, 0.1f, 1.0f); //темно-серый цвет фона
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);//очистка буфера

        ourShader.use();//активируем шейдер
        ourShader.setVec3("lightColor", glm::vec3(1.0f, 1.0f, 1.0f)); //белый свет

        // Автономная логика: движущийся свет
        glm::vec3 lightPos(2.0f * sin(currentFrame), 1.0f, 2.0f * cos(currentFrame));
        ourShader.setVec3("lightPos", lightPos);// передаем позицию лампы в шейдер
        ourShader.setVec3("viewPos", camera.Position); // передаем позицию камеры (для бликов)

        //матрица проекци
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f); //проекционная матрица-отвечает за перспективу
        glm::mat4 view = camera.GetViewMatrix();// видовая матрица пересчитывает весь мир так, чтобы камера оказалась в центре
        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);

        //основной куб
        cubeEntity.Draw(ourShader, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.0f, 0.5f, 0.5f));

        //доп куб
        if (showExtraCube) {
            cubeEntity.Draw(ourShader, glm::vec3(2.0f, 0.0f, 0.0f), glm::vec3(0.2f, 0.8f, 0.2f));
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}