#include <iostream>
#include <string>
#include <vector>

#include <GL/glew.h>
#include <GL/freeglut.h>

#include <../glm/glm.hpp>
#include <../glm/gtc/matrix_transform.hpp>
#include <../glm/gtc/type_ptr.hpp>

#define PI 3.141593f

// for use with tiny_obj_loader
// to convert from attrib.vertices
struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    // we are not using texture so we are not including texture coords

    Vertex(float x, float y, float z, float nx, float ny, float nz){
        position = {x, y, z};
        normal = {nx, ny, nz};
        
    }
};


/*
parse a single obj from .obj file
PARAMS:
    inputfile:  path to file to parse
    vertices:   empty vector of type Vertex, stores the position/texture/normal of each vertex in the .obj
    indices:    empty vector of type int, stores the indices of the p/t/n for the verts in each face 
                    indices[i] -> index of position in vertices array
                    indices[i + 1] -> index of texture in vertices array (left as -1 if no texture)
                    indices[i + 2] -> index of normals in vertices array
RETURN: number of vertices
*/
int parseSingleObj(std::string inputfile, std::vector<Vertex> &vertices, std::vector<int> &indices);


/*
generates the coordinates of cylinder st the circular cross-section (base circle) is parallel to the x-z plane
PRAMS:
    h:          height in pixels of cylider
    x0:         x-coord corresponding to center of base circle
    y0:         y-coord corresponding to bottom of cylinder
    z0:         z-coord corresponding to center of base circle
    n:          number of triangles subdividing base circle
    vertices:   vector to put verts into
    indices:    vector to put vert indices into 
    corners:    vector to put face corner indices into

*/
void generateCylinder(int h, int x0, int y0, int z0, int n, std::vector<Vertex> &vertices, std::vector<int> &indices, std::vector<int> &corners);


/*
generates the coordinates of cone st the base circle is parallel to the x-z plane
PRAMS:
    h:          height in pixels of cylider
    x0:         x-coord corresponding to center of base circle
    y0:         y-coord corresponding to bottom of cone
    z0:         z-coord corresponding to center of base circle
    n:          number of triangles subdividing base circle
    vertices:   vector to put verts into
    indices:    vector to put vert indices into 
    corners:    vector to put face corner indices into

*/
void generateCone(int h, int x0, int y0, int z0, int n, std::vector<Vertex> &vertices, std::vector<int> &indices, std::vector<int> &corners);