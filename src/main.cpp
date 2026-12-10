#include<iostream>
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<vector>
using namespace std;
#include<cmath>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/glm.hpp>



const char* vs = R"(
    #version 330 core
    layout(location = 0) in vec3 aPos;
    uniform mat4 model;
    void main(){
        gl_Position = model * vec4(aPos, 1.0);
    }
)";
const char* fs = R"(
    #version 300 core
    out vec4 fragColor;
    void main(){
        fragColor = vec4(0.5, 0.3, 0.2, 1.0);
    }
)";


struct Window{
    GLFWwindow* window;
    static float Xpos;
    static float Ypos;

    static const int width = 800;
    static const int height = 800;
    const char* title = "TEST";
    static bool selected;

    Window(){
        glfwInit();
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        window = glfwCreateWindow(width, height, title, NULL, NULL);
        glfwSetMouseButtonCallback(window, mousebuttoncallback);
        glfwMakeContextCurrent(window);
        gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

        glViewport(0, 0, width, height);
        glEnable(GL_DEPTH_TEST);
        glfwSetFramebufferSizeCallback(window, framecallback);
        glfwSetCursorPosCallback(window, cursorcallback);

        glfwSwapInterval(1);
    }

    
    static void mousebuttoncallback(GLFWwindow *window, int button, int action, int mods)
    {
        if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS)
        {
            double xpos, ypos;
            glfwGetCursorPos(window, &xpos, &ypos);

            std::cout << "(" << xpos << ", " << ypos << ")\n";
            Xpos = (2.0f * xpos/width) - 1.0f;
            Ypos = 1.0f - (2.0f * ypos/height);

            float dx = Xpos;
            float dy = Ypos;
            float distance = sqrt(dx*dx + dy*dy);
            if(distance <= 2.0f*2.0f){
                selected = true;
            }
            
        }
        if(button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE){
            selected = false;
        }
    }

    static void cursorcallback(GLFWwindow* window, double xpos, double ypos){
        if(selected){
            Xpos = (2.0f * xpos/ width) - 1.0f;
            Ypos = 1.0f - (2.0f * ypos/height);
        }
    }

    static void framecallback(GLFWwindow* window, int width, int height){
        glViewport(0, 0, width, height);
    }

    void processInput(){
        if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS){
            glfwSetWindowShouldClose(window, true);
        }
    }

    bool shouldClose(){
        return glfwWindowShouldClose(window);
    }

    void pollAndSwap(){
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

};

float g = 9.8f;

//falling motion = u += gt^@

int main(){
    Window window;

    unsigned int vertexshader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexshader, 1, &vs, NULL);
    glCompileShader(vertexshader);

    unsigned int fragshader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragshader, 1, &fs, NULL);
    glCompileShader(fragshader);

    unsigned int shaderprog = glCreateProgram();
    glAttachShader(shaderprog, vertexshader);
    glAttachShader(shaderprog, fragshader);
    glLinkProgram(shaderprog);

    glDeleteShader(vertexshader);
    glDeleteShader(fragshader);

    glm::mat4 modeLocation = glGetUniformLocation(shaderprog, "model");



    vector<float> vertices;
    int segments = 110;
    float r = 0.2f;
    float pi = 3.14159265f;

    vertices.push_back(0.0f);
    vertices.push_back(0.0f);
    vertices.push_back(0.0f);


    for(int i = 0; i<=segments; i++){
        float angle = 2.0f * pi * i / segments;
        float x = r * cos(angle);
        float y = r * sin(angle);
        vertices.push_back(x);
        vertices.push_back(y);
        vertices.push_back(0.0f);
    }





    unsigned int VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    glBufferData(GL_ARRAY_BUFFER, vertices.size()*sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);


    while(!window.shouldClose()){

        float lastframe = 0.0f;

        float currtime = glfwGetTime();

        float delta = currtime - lastframe;
        lastframe = delta;


        
        window.processInput();

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        

        glUseProgram(shaderprog);
        glm::mat4 model1 = glm::mat4(1.0f);
        float gt = g * currtime * currtime;
        


        
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLE_FAN, 0, segments+2);



        window.pollAndSwap();
    }
}



