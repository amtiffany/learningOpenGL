#define PI 3.141593f

#include "viewer.hpp"
#include <cmath>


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
void generateCylinder(int h, int x0, int y0, int z0, int n, std::vector<Vertex> &vertices, std::vector<int> &indices, std::vector<int> &corners)
{

    // center vert of bottom face (idx 0)
    vertices.push_back(
        Vertex(x0, y0, z0, 0, -1, 0)
    );
    // center vert for top face
    vertices.push_back(
        Vertex(x0, y0 + h, z0, 0, 1, 0)
    );
    
    float angle = (float)2*PI/(float)n;
    // edge vertices for bottom base circle (normals set to 0)
    for (int i = 0; i < n; i++) { 

        // bottom of cylinder
        vertices.push_back(
            Vertex(
                x0 + std::cos((float)i*angle), 
                y0, 
                z0 + std::sin((float)i*angle),
                
                std::cos((float)i*angle), 
                0, 
                std::sin((float)i*angle)
            )
        );

    }


    // edge vertices for top base circle
    float l;
    for (int i = 0; i < n; i++) {
        
        l = (std::cos((float)i*angle))*(std::cos((float)i*angle)) + (h)*(h) + (std::sin((float)i*angle))*(std::sin((float)i*angle));
        l = std::sqrt(l);

        // bottom of cylinder
        vertices.push_back(
            Vertex(
                x0 + std::cos((float)i*angle), 
                y0 + h, 
                z0 + std::sin((float)i*angle), 

                std::cos((float)i*angle)/l, 
                h/l, 
                std::cos((float)i*angle)/l
            )
     
     
        );
    }

    // populate indices
    // since we have no repeat vertices, the pos/norm of each vector is just its idx in indices
    for (int i = 0; i < 2*n + 2; i ++) {
        indices.push_back(i); // pos idx = 0
        indices.push_back(-1); // no tex
        indices.push_back(i); // norm idx = 0
    }


    // populate corners with bottom faces
    for (int i = 2; i < n + 1; i++) {
        // triangle between center of circle and two adjacent verts on edge of circle
        corners.push_back(0); // vert 1 (center)
        corners.push_back(i); // vert 2
        corners.push_back(i + 1);  // vert 3 (adjacent to vert 2)
    }
    // verts 1 and n should also have a triangle together
    corners.push_back(0); // center
    corners.push_back(n + 1);
    corners.push_back(2); 


    // populate corners with top faces
    for (int i = n + 2; i < 2*n + 1; i++) {
        // triangle between center of circle and two adjacent verts on edge of circle
        corners.push_back(1); // center
        corners.push_back(i);
        corners.push_back(i + 1);
    }
    corners.push_back(1); // center
    corners.push_back(2*n + 1); 
    corners.push_back(n + 2);



    // populate corners with body faces
    for (int i = 2; i < n + 1; i++) {
        // 2 triangles making a rectangle
        // connecting edge i in bottom circle to edge i in top circle

        // triangle 1
        corners.push_back(i);  // vert 1 (bottom circle)
        corners.push_back(n + i); // vert 2 (adjacent to vert 1, top circle)
        corners.push_back(i + 1); // vert 3 (adjacent to vert 1, bottom circle)


        // triangle 2
        corners.push_back(i + 1);  // vert 3 (bottom circle) 
        corners.push_back(n + i);  // vert 2 (adjacent to vert 1, top circle)
        corners.push_back(n + i + 1);  // vert 4 (adjacent to vert 2, top circle)


    }

    corners.push_back(n + 1);  // vert 1 (bottom circle)
    corners.push_back(2*n + 1); // vert 2 (adjacent to vert 1, top circle)
    corners.push_back(2); // vert 3 (adjacent to vert 1, bottom circle)


    // triangle 2
    corners.push_back(2);  // vert 3 (bottom circle) 
    corners.push_back(2*n + 1);  // vert 2 (adjacent to vert 1, top circle)
    corners.push_back(n + 2);  // vert 4 (adjacent to vert 2, top circle)

    
}