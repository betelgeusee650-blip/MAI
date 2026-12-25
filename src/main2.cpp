#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include <vector>
using namespace std;

glm::vec2 g(0.0f, 9.8f);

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

    void processInput()
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        {
            glfwSetWindowShouldClose(window, true);
        }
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
    static void mousecallback(GLFWwindow *window, int button, int action, int mods);
    static void cursorcallback(GLFWwindow *window, double xpos, double ypos);
};

struct Bone
{
    bool selected; 
    glm::vec2 pos;
    float length;
    float radius;
    float angle;
    vector<float> vertices;
    unsigned int VBO = 0, VAO = 0;
    int seg = 20;
    float v;


    Bone(glm::vec2 pos, float l, float r, float angle)
    {
        this->pos = pos;
        length = l*0.2;
        radius = r*0.2;
        this->angle = angle;
        selected = false;
    }

    void setup();
    void generate();
    void drawbone(Window window, float time);
    bool isSelected(double x, double y);
};

bool Bone::isSelected(double x, double y){

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(pos, 0.0f));
    model = glm::rotate(model, angle, glm::vec3(0.0f, 0.0f, 1.0f));
    glm::mat4 inv = glm::inverse(model);
    glm::vec4 mouse = inv * glm::vec4(x, y, 0.0f, 1.0f);
    double x1 = mouse.x;
    double y1 = mouse.y;

    //circles
    float d1 = glm::distance(glm::vec2(x1, y1), glm::vec2(0.0f, length));
    float d2 = glm::distance(glm::vec2(x1, y1), glm::vec2(0.0f, -length));

    if (d1 <= radius){return true;}
    if (d2 <= radius){return true;}

    return false;
}

void Bone::setup()
{
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Bone::generate()
{
    // circle1
    vertices.push_back(0.0f);
    vertices.push_back(0.0f+length);
    vertices.push_back(0.0f);

    for (int i = 0; i <= 20; i++)
    {
        float ang = 2.0f * glm::pi<float>() * i / seg;
        float x = radius * cos(ang);
        float y = radius * sin(ang);
        vertices.push_back(x);
        vertices.push_back(y+length);
        vertices.push_back(0.0f);
    }

    //circle 2
    vertices.push_back(0.0f);
    vertices.push_back(0.0f - length);
    vertices.push_back(0.0f);

    for (int i = 0; i <= 20; i++)
    {
        float ang = 2.0f * glm::pi<float>() * i / seg;
        float x = radius * cos(ang);
        float y = radius * sin(ang);
        vertices.push_back(x);
        vertices.push_back(y - length);
        vertices.push_back(0.0f);
    }

    // rectangle
    // radius is 0.5
    vertices.push_back(-radius);//left top
    vertices.push_back(length);
    vertices.push_back(0.0f);

    vertices.push_back(-radius); // left bottom
    vertices.push_back(-length);
    vertices.push_back(0.0f);

    vertices.push_back(radius); // right top
    vertices.push_back(length);
    vertices.push_back(0.0f);

    vertices.push_back(radius); // right bottom
    vertices.push_back(-length);
    vertices.push_back(0.0f);
}

void Bone::drawbone(Window window, float time)
{
    int modelLocation = window.modelLocation;
    int circleVertices = 22;
    glm::mat4 model = glm::mat4(1.0f);
    float y = 0;//- 0.5 * 5.8f * time * time;
    model = glm::translate(model, glm::vec3(pos.x, pos.y + y, 0.0f));
    model = glm::rotate(model, angle, glm::vec3(0.0f, 0.0f, 1.0f));
    
    glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(model));

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, circleVertices);
    glDrawArrays(GL_TRIANGLE_FAN, circleVertices, circleVertices);
    glDrawArrays(GL_TRIANGLE_STRIP, 2* circleVertices, 4);
    glBindVertexArray(0);
}

struct Wall{
    //floor, wall, whatever
    float length;
    float width;
    vector<float> wallv;
    unsigned int VAO = 0, VBO = 0;
    Wall(float l, float w){
        length = l;
        width = w;
    }
    void setup();
    void generate();
    void drawwall();
};

void Wall::setup(){
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, wallv.size() * sizeof(float), wallv.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Wall::generate(){
    wallv.push_back(-length);
    wallv.push_back(width);
    wallv.push_back(0.0f);

    wallv.push_back(-length);
    wallv.push_back(-width);
    wallv.push_back(0.0f);

    wallv.push_back(length);
    wallv.push_back(width);
    wallv.push_back(0.0f);

    wallv.push_back(length);
    wallv.push_back(-width);
    wallv.push_back(0.0f);
}

void Wall::drawwall(){
    glm::mat4 model = glm::mat4(1.0f);
    //model = glm::translate(model, glm::vec3())
    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glBindVertexArray(0);
}

void init(vector<Bone*> bones){
    for(Bone* b : bones){
        b->generate();
        b->setup();
    }
}

void run(vector<Bone*> bones, Window window, float time){
    for(Bone* b : bones){
        b->drawbone(window, time);
    }
}

vector<Bone*> Bones;
Bone* selectedBone = nullptr;
Window window;

int main()
{
    glfwSetFramebufferSizeCallback(window.window, Window::framecallback);
    glfwSetCursorPosCallback(window.window, Window::cursorcallback);
    glfwSetMouseButtonCallback(window.window, Window::mousecallback);

    window.shader();

    Bone rightarm(glm::vec2(0.3f, 0.5f), 0.2f, 0.2f, 0.0f);
    Bone leftarm(glm::vec2(-0.3f, 0.5f), 0.2f, 0.2f, 0.0f);
    Bone leftforearm(glm::vec2(-0.3f, 0.32f), 0.2f, 0.2f, 0.0f);

    Bones.push_back(&rightarm);
    Bones.push_back(&leftarm);
    Bones.push_back(&leftforearm);

    init(Bones);
    Wall w(1.0f, 0.3f);
    w.generate();
    w.setup();

    while (!glfwWindowShouldClose(window.window))
    {
        float time = glfwGetTime();

        window.processInput();

        glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        glUseProgram(window.shaderprog);

        run(Bones, window, time);
        w.drawwall();

        glfwSwapBuffers(window.window);
        glfwPollEvents();
    }
}

glm::vec2 dragoffset(0.0f, 0.0f);

void Window::mousecallback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
    {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);

        int width, height;
        glfwGetWindowSize(window, &width, &height);

        double x = (xpos / width) * 2.0f - 1.0f;
        double y = 1.0f - (ypos / height) * 2.0f;
        selectedBone = nullptr;
        for (Bone *b : Bones)
        {
            b->selected = false;
            if (b->isSelected(x, y))
            {
                b->selected = true;
                selectedBone = b;
                break;
            }
        }
    }else if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE){
        selectedBone = nullptr;
    }
}

void Window::cursorcallback(GLFWwindow *window, double xpos, double ypos)
    {
        if(selectedBone!=nullptr){
            int width, height;
            glfwGetWindowSize(window, &width, &height);

            double x = (xpos / width) * 2.0f - 1.0f;
            double y = 1.0f - (ypos / height) * 2.0f;
            selectedBone->pos = glm::vec2(x, y) + dragoffset;
        }
}