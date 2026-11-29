/*
render multiple objects from .obj file with camera movement capablity
features/constraints:
    - objects have normals but no texture
    - single directional light source
    - object rotation toggled with keys not mouse

TODO:
    - fix object distortion
    - add multiple light sources
    - improve camera movement so more intuitive
*/

#include "viewer.hpp"


#define NUM_OBJS 2
#define ROTATION_CONSTANT 0.5f

// lists of buffers for each object
std::vector<GLuint> VAO(NUM_OBJS);
std::vector<GLuint> VBO(NUM_OBJS);
std::vector<GLuint> EBO(NUM_OBJS);

GLuint shaderProgram;

GLint modelLoc;
GLint viewLoc;
GLint projectionLoc;

// list of model matrices
glm::mat4 model;
glm::mat4 view;
glm::mat4 projection;



// list of 3d objects. obj i has verts = objVerts[i] and indices = objIdx[i]
// objVerts is a list of Vertex objects, containing position/tecture/normal data 
// in the order they appear in the original .obj file.
// objIdx stores pos/tex/norm triples for each object s.t. obj[i][j] = pos of vert j in obj j, obj[i][j + 1] = norm, etc 
std::vector<std::vector<Vertex>> objVerts(NUM_OBJS);
std::vector<std::vector<int>> objIdx(NUM_OBJS);

// holds the index of the corners of each face (used for element buffer)
std::vector<std::vector<unsigned int>> cornerIdx(NUM_OBJS);

// global variables pertaining to position of objects and camera
std::vector<float> rotationX(NUM_OBJS);
std::vector<float> rotationY(NUM_OBJS);

int lastMouseX;
int lastMouseY;

float cameraDistance = 4.0f;
glm::vec3 cameraPosition(0.0f, 0.0f, cameraDistance);
glm::vec3 cameraView(0.0f,0.0f,0.0f);

bool mousePressed = false;
std::vector<bool> rotateObjects(NUM_OBJS);

// shader files

// vertex shader (transforms vertices)
const char* vertexShaderSource = R"(
#version 450 core

layout (location = 0) in vec3 aPos; // position data
layout (location = 1) in vec3 aNormal; // normal data 
out vec3 FragNormal;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    FragNormal = mat3(model) * aNormal;
}
)";

// fragment shader (sets pixel value)
const char* fragmentShaderSource = R"(
#version 450 core

in vec3 FragNormal;
out vec4 FragColor;

void main() {
    vec3 N = normalize(FragNormal);

    // intensity of light sources
    vec3 brightness1 = normalize(vec3(4.0, 4.0, 4.0));
    vec3 brightness2 = normalize(vec3(-4.0, 4.0, 4.0));

    // colors of light sources
    vec3 color1 = vec3(0.0, 0.25, 0.5);
    vec3 color2 = vec3(0.25, 0.0, 0.5);

    // light sources
    vec3 light1 = color1 * max(dot(N, brightness1), 0.0);
    vec3 light2 = color2 * max(dot(N, brightness2), 0.0);
    vec3 ambience = vec3(0.15);

    // color of object
    vec3 color = vec3(1.0, 1.0, 1.0);

    FragColor = vec4(color * (ambience + light1 + light2), 1.0);
}
)";


// compile shader files
GLuint compileShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);

    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);

        std::cerr << "Shader compilation failed:\n"
                  << infoLog << std::endl;

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}


GLuint createShaderProgram(const char* vertexSource, const char* fragmentSource)
{
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (vertexShader == 0 || fragmentShader == 0)
    {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return 0;
    }

    GLuint program = glCreateProgram();

    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char infoLog[512];
        glGetProgramInfoLog(program, 512, nullptr, infoLog);

        std::cerr << "Shader linking failed:\n"
                  << infoLog << std::endl;

        glDeleteProgram(program);
        program = 0;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

void drawObject(int modelIdx) {
    glBindVertexArray(VAO[modelIdx]);

    // init transformation matrix as identity
    model= glm::mat4(1.0f);


    // rotate model by current change in x, y angle
    model = glm::rotate(
        model,
        glm::radians(rotationX[modelIdx]), // angle of rotation
        glm::vec3(1.0f, 0.0f, 0.0f) // axis of rotation (x-axis)
    );

    model = glm::rotate(
        model,
        glm::radians(rotationY[modelIdx]),
        glm::vec3(0.0f, 1.0f, 0.0f) // y-axis
    );

    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
    glDrawElements(GL_TRIANGLES, (GLsizei) cornerIdx[modelIdx].size(), GL_UNSIGNED_INT, 0);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


    view = glm::lookAt(
        cameraPosition, // position of camera
        cameraView, // where the camera looks
        glm::vec3(0.0f, 1.0f, 0.0f)// vector corresponding to the up direction
    );

    // Activate shader program
    glUseProgram(shaderProgram);

    // Upload transformation matrices
    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

    // Draw each object
    for (int i = 0; i < NUM_OBJS; i++) 
    {
        drawObject(i);
    }


    glutSwapBuffers();
}

void updateView() {
    view = glm::lookAt(cameraPosition, cameraView, glm::vec3(0.0f, 1.0f, 0.0f));
}


void keyboard(unsigned char key, int xf, int y) 
{
    const float step = 0.1f;
    switch (key) {
        case 'w': cameraPosition.z -= step; cameraView.z -= step; break; // closer
        case 's': cameraPosition.z += step; cameraView.z += step; break; // farther
        case 'a': cameraPosition.x -= step; cameraView.x -= step; break;
        case 'd': cameraPosition.x += step; cameraView.x += step; break;
        case '1': rotateObjects[0] = !rotateObjects[0]; break;
        case '2': rotateObjects[1] = !rotateObjects[1]; break;
        default: return;
    }
    cameraDistance = cameraPosition.z;
    updateView();
    glutPostRedisplay();
}


// save current x and y position of mouse when left mouse button pressed
void mouse(int button, int state, int x, int y)
{
    if((button == 3) || (button == 4))  // wheel event
    {
        // Each wheel event reports like a button click, GLUT_DOWN then GLUT_UP
        if (state == GLUT_DOWN)
        {
            
        cameraDistance += (button == 3) ? -0.25f : 0.25f;
        if (cameraDistance < 0.5f) cameraDistance = 0.5f; // distance should not be zero
        cameraPosition[2] = cameraDistance; // update camera z 

        updateView();
        glutPostRedisplay();

        }
    } 
    
    else if (button == GLUT_LEFT_BUTTON) // left button pressed
    {
        if (state == GLUT_DOWN)
        {
            // update global variables related to mouse state
            mousePressed = true;
            lastMouseX = x;
            lastMouseY = y;
            
        }

        else if (state == GLUT_UP) // button no longer pressed
        {
            mousePressed = false;
        }                
        

    }
}


// calculate x and y displacement of mouse while mouse button pressed
void mouseMotion(int x, int y)
{
    if (mousePressed)
    {
        // calculate change in roation
        int deltaX = (x - lastMouseX) * ROTATION_CONSTANT;
        int deltaY = (y - lastMouseY) * ROTATION_CONSTANT;

        // update the change rotation for all objects being rotated
        for (int i = 0; i < NUM_OBJS; i++) 
        { 
            if (rotateObjects[i])
            {
                rotationY[i] += deltaX;
                rotationX[i] += deltaY;

            }

        }

        // update mouse position
        lastMouseX = x;
        lastMouseY = y;
        
        glutPostRedisplay();
    }
}



// refactors projection matrix when window is resized
void reshape(int width, int height)
{
    if (height == 0)
    {
        height = 1;
    }

    glViewport(0, 0, width, height);

    float aspectRatio = static_cast<float>(width) /
                        static_cast<float>(height);

    projection = glm::perspective(
        glm::radians(45.0f),
        aspectRatio,
        0.1f,
        100.0f
    );

    glutPostRedisplay();
}



int main(int argc, char* argv[])
{

    lastMouseX = 0;
    lastMouseY = 0;

    // parse object data from "tetrahedron.obj"
    std::vector<std::string> filenames;
    filenames.push_back("tetrahedron0.obj");
    filenames.push_back("tetrahedron1.obj");

    int num_verts = 0;
    int total_verts = 0;
    for (int i = 0; i < NUM_OBJS; i++) 
    {
        // parse obj i
        num_verts = parseSingleObj(filenames[i], objVerts[i], objIdx[i]);
        if(num_verts < 1) { 
            std::cout << "failed to retrieve info from " << filenames[i] << "\n"; 
            return 0;
        }

        std::cout << "obj "<<i<<" has " << num_verts << " verts.\n"; 

        total_verts += num_verts;

        // init global vars pertaining to position etc
        rotationX[i] = 0.0f;
        rotationY[i] = 0.0f;

        rotateObjects[i] = false;

        // fill corners 
        // since the vertices in objVerts are in order, each elem in corners is in ascending order
        cornerIdx[i].resize(objVerts[i].size());
        for (unsigned int k = 0; k < cornerIdx[i].size(); k++)
            cornerIdx[i][k] = k;
        
    }


    // init glut
    glutInit(&argc, argv);

    glutInitContextVersion(4, 5);
    glutInitContextProfile(GLUT_CORE_PROFILE);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("MiniGLViewer");


    // Initialize GLEW
    glewExperimental = GL_TRUE;

    if (glewInit() != GLEW_OK)
    {
        std::cerr << "GLEW initialization failed." << std::endl;
        return 1;
    }


    // Enable depth testing
    glEnable(GL_DEPTH_TEST);
    // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // changes from solid color to wireframe


    // Create VAO and VBOs for each object
    for (int i = 0; i < NUM_OBJS; i++) 
    {
        glGenVertexArrays(1, &VAO[i]);
        glGenBuffers(1, &VBO[i]);
        glGenBuffers(1, &EBO[i]);

        glBindVertexArray(VAO[i]);

        glBindBuffer(GL_ARRAY_BUFFER, VBO[i]);
        glBufferData(GL_ARRAY_BUFFER, 
            objVerts[i].size() * sizeof(Vertex), 
            objVerts[i].data(), 
            GL_STATIC_DRAW
        );
        
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
            sizeof(Vertex),
            (void*)offsetof(Vertex, position)
        );
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
            sizeof(Vertex),
            (void*)offsetof(Vertex, normal)
        );
        glEnableVertexAttribArray(1);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO[i]);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
            cornerIdx[i].size() * sizeof(int),
            cornerIdx[i].data(),
            GL_STATIC_DRAW
        );

        glBindVertexArray(0);
    }

    

    // Create shader program
    shaderProgram = createShaderProgram(
        vertexShaderSource,
        fragmentShaderSource
    );

    if (shaderProgram == 0)
    {
        return 1;
    }

    // Get uniform locations
    modelLoc = glGetUniformLocation(shaderProgram, "model");
    viewLoc = glGetUniformLocation(shaderProgram, "view");
    projectionLoc = glGetUniformLocation(shaderProgram, "projection");

    // Initialize view matrix
    view = glm::lookAt(
        glm::vec3(0.0f, 0.0f, 3.0f),
        glm::vec3(0.0f, 0.0f, 0.0f),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    // Set background color to grey
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

    // Register callbacks
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutMotionFunc(mouseMotion);

    // Initialize projection matrix and viewport
    reshape(800, 600);

    // Start event loop
    glutMainLoop();

    return 0;
}