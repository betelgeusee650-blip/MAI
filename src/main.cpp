#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include<cmath>
#include<vector>
using namespace std;

const char *vs = R"(
    #version 330 core
    layout(location = 0) in vec3 aPos;
    uniform mat4 modelLoc;
    void main(){
        gl_Position = modelLoc * vec4(aPos, 1.0);
    }
)";
const char *fs = R"(
    #version 330 core
    out vec4 fragColor;
    void main(){
        fragColor = vec4(1.0, 1.0, 1.0, 1.0);
    }
)";

struct Window
{
    GLFWwindow *window;
    int width = 800;
    int height = 800;
    unsigned int shaderprog = 0, VAO = 0, VBO = 0;
    int modelLocation = 0;
    Window()
    {
        glfwInit();
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        window = glfwCreateWindow(width, height, "MAI", NULL, NULL);
        glfwMakeContextCurrent(window);
        gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
        glViewport(0, 0, width, height);
        glEnable(GL_DEPTH_TEST);
    }

    static void framecallback(GLFWwindow *window, int width, int height)
    {
        glViewport(0, 0, width, height);
    }

    static void mousecallback(GLFWwindow *window, int button, int action, int mods)
    {
    }

    static void cursorcallback(GLFWwindow *window, double xpos, double ypos)
    {
    }

    void processInput()
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }
    }

    void run(int seg, glm::mat4 model)
    {
        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderprog);

        glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));

        glBindVertexArray(VAO);

        glDrawArrays(GL_TRIANGLE_FAN, 0, seg);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    void shader()
    {
        int vertexshader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexshader, 1, &vs, NULL);
        glCompileShader(vertexshader);

        int fragshader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragshader, 1, &fs, NULL);
        glCompileShader(fragshader);

        shaderprog = glCreateProgram();
        glAttachShader(shaderprog, vertexshader);
        glAttachShader(shaderprog, fragshader);
        glLinkProgram(shaderprog);

        modelLocation = glGetUniformLocation(shaderprog, "modelLoc");
    }
};

struct Bone
{
    glm::vec2 pos;
    float length;
    float radius;
    float angle;
    vector<float> vertices;
    unsigned int VBO, VAO;

    Bone(glm::vec2 pos, float l, float r, float angle){
        this->pos = pos;
        length = l;
        radius = r;
        this->angle = angle;
    }

    void setup();
    void generate();
    void drawbone();
};

void Bone::setup(){
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size(), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}



Window window;
int main()
{

    glfwSetFramebufferSizeCallback(window.window, Window::framecallback);
    glfwSetCursorPosCallback(window.window, Window::cursorcallback);
    glfwSetMouseButtonCallback(window.window, Window::mousecallback);

    window.shader();

    vector<float> vertices;
    int segments = 110;
    float r = 0.2f;
    float pi = 3.14159265f;

    vertices.push_back(0.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);

    for (int i = 0; i <= segments; i++)
    {
        float angle = 2.0f * pi * i / segments;
        float x = r * cos(angle);
        float y = r * sin(angle);
        vertices.push_back(x);
        vertices.push_back(y);
        vertices.push_back(0.0f);
    }

    int vertcount = vertices.size() / 3;

    glGenVertexArrays(1, &window.VAO);
    glGenBuffers(1, &window.VBO);

    glBindVertexArray(window.VAO);
    glBindBuffer(GL_ARRAY_BUFFER, window.VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    Bone b = Bone(0.2f, glm::vec3(0.0f));

    while (!glfwWindowShouldClose(window.window))
    {
        float curr = glfwGetTime();
        window.processInput();
        glm::mat4 model1 = b.movecircle(curr);
        window.run(vertcount, model1);
    }
}