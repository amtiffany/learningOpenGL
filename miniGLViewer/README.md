# learningOpenGL
### parseSimpleObj.cpp
#### program that uses tinyobjloader to parse a mesh from a .obj file. heavily based on  tinyobjloader's sample code

### tetrahedron (folder)
#### contains sample .obj files containing various transformations of a basic tetrahedron

### drawSingleObj.cpp
#### program that draws a tetrahedron from the tetrahedron folder using parseSimpleObj.cpp to parse. controls:
- wasd: change position of camera and where it looks (x/y)
- mousewheel: change the distance of camera from the eye
- left mouse button: rotate the object (x/y/z)

### drawMultipleObjs.cpp
#### modification of drawSingleObj.cpp that draws multiple objects at once. objects can be parsed from .obj using parseSimpleObj.cpp, or generated using cone.cpp or cylinder.cpp

### multiple
#### sample executable from drawMultipleObj.cpp
#### takes 0, 2, 3, or 4 command line args depending on use case
`./multiple type num_objects`
#### if using generateCylinder or generateCone:
`./multiple type num_objects height num_faces`
#### type cane be 0, 1, or 2 corresponding to tetrahedrons, cone, cylinder

### cone.cpp
#### contains generateCone(), which generates a unit cone of height h centered at (x0,y0,z0) with n faces in the base circle and n faces composing the tip

### cylinder.cpp
#### contains generateCylinder(), which generates a unit cylinder of height h centered at (x0,y0,z0) with n faces in the top and bottom base circles and the body being made up of n vertical rectangles