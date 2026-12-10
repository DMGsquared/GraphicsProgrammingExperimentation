#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include "headers/shaders.h"
#include "headers/stb_image.h"
#include <vector>
#include <array>

void compilationChecker(unsigned int shader);
void framebuffer_resize_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);
void makeCircle(float radius, std::array<float, 3> center, std::vector<float> &vertices);
void loadTexture4C(std::string path, bool flip = true);
double pi = M_PI;

int main(){
    std::cout << "hello world" << "\n";
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    std::cout << "Done" << std::endl;
    GLFWwindow* window = glfwCreateWindow(800, 800, "Hello Window", NULL ,NULL);
    if (window == NULL){
        std::cout << "Window is cooked" << std::endl;
        glfwTerminate();
        return -1; 
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std::cout << "glad is cooked" << std::endl;
        return -1;
    }
    glViewport(0,0,800,800);
    glfwSetFramebufferSizeCallback(window, framebuffer_resize_callback);

    Shader shader = Shader("../src/shader.vs", "../src/shader.fs");


    float vertices1[] = {
    -0.5f, -0.5f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f,
    0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f,
    0.0f, 0.5f, 0.0f, 0.0f, 0.0f, 1.f, 0.5f, 0.0f
    };
    std::vector<float> vertices;
    makeCircle(.5, std::array<float,3>{.0f, .0f, .0f}, vertices);

    //for(const auto &vertex : vertices){
        //std::cout<< vertex << "\n";
    //}

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(float), vertices.data(), GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3*sizeof(float)));
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6*sizeof(float)));
    glEnableVertexAttribArray(2); 

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);

    //int nrAttributes;
    //glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &nrAttributes);
    //std::cout << "Maximum nr of vertex attributes supported:" << nrAttributes << std::endl;

    unsigned int texture1;
    glGenTextures(1, &texture1);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture1);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    loadTexture4C("../assets/Smile.png");

    unsigned int texture2;
    glGenTextures(1, &texture1);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, texture2);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    loadTexture4C("../assets/Frown.png");

    shader.use();
    shader.setInt("texture1", 0);
    shader.setInt("texture2", 1);
    while(!glfwWindowShouldClose(window)){
        processInput(window);
        glfwPollEvents();
        float timeValue = glfwGetTime();
        float greenValue = (std::sinf(timeValue)/2.0f)+.5f;
        //int vertexColorLocation = glGetUniformLocation(shaderProgram, "ourColor");

        glClearColor(0.0f, 0.0f,0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.use();

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, vertices.size());
        // glBindVertexArray(VAO1);
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        
        glfwSwapBuffers(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    shader.deleteProgram();

    glfwTerminate();
    return 0;
}

void framebuffer_resize_callback(GLFWwindow* window, int width, int height){
    glViewport(0,0, width,height);
}
void processInput(GLFWwindow* window){
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}
void compilationChecker(unsigned int shader){
    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if(!success){
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
}
void loadTexture4C(std::string path, bool flip){
    stbi_set_flip_vertically_on_load(flip);
    int width, height, nrChannels;
    unsigned char *data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
    if(data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout<<"Failed to load texture" <<std::endl;
    }
    stbi_image_free(data);
}
void makeCircle(float radius, std::array<float, 3> center, std::vector<float> &vertices)
{   
    std::vector<float> triangle;
    std::vector<float> point1;
    std::vector<float> point2;
    const float fullTurn = 2*pi;
    const int stepSize = 5;
    for (int i = 0; i < 360; i+=stepSize)
    {
        point1.insert(point1.end(), {std::cosf(i*fullTurn/360)*radius+center[0], std::sinf(i*fullTurn/360)*radius+center[1], 0.0f, 
                                    1.0f, .0f, .0f, 
                                    0.5f+(std::cosf(i*fullTurn/360)/2), 0.5f+(std::sinf(i*fullTurn/360)/2)});
        point2.insert(point2.end(), {std::cosf((i+stepSize)*fullTurn/360)*radius+center[0], std::sinf((i+stepSize)*fullTurn/360)*radius+center[1], 0.0f,
                                    0.0f, 1.0f, .0f, 
                                    0.5f+(std::cosf((i+stepSize)*fullTurn/360)/2), 0.5f+(std::sinf((i+stepSize)*fullTurn/360)/2)});
        triangle.insert(triangle.end(), {center[0], center[1], center[2], .5f, .5f, .5f, 0.5f, 0.5f});
        triangle.insert(triangle.end(), point1.begin(), point1.end());
        triangle.insert(triangle.end(), point2.begin(), point2.end());
        // for(const auto &vertex : triangle)
        // {
        //     std::cout << vertex << " ";
        // }
        // std::cout << "\n";
        // // for(const auto &vertex : point1)
        // // {
        // //     std::cout << vertex << " ";
        // // }
        vertices.insert(vertices.end(), triangle.begin(), triangle.end());
        // for(const auto &vertex : vertices)
        // {
        //     std::cout << vertex << " ";
        // }
        // std::cout << "\n";
        point1.clear();
        point2.clear();
        triangle.clear();
    }
}
