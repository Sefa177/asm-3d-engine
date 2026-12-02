#ifndef MATH3D_H
#define MATH3D_H

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int x, y;
} Vec2i;

typedef struct {
    int a, b;
    unsigned int color;
} Edge;

typedef struct {
    Vec3 *verts;
    int vert_count;
    Edge *edges;
    int edge_count;
    const char *name;
} Mesh3D;

Vec3 vec3_rotate(Vec3 v, float ax, float ay, float az);
Vec2i vec3_project(Vec3 v, int width, int height, float fov, float viewer_dist);

Mesh3D mesh_create_cube(void);
Mesh3D mesh_create_octahedron(void);
Mesh3D mesh_create_torus(void);
void   mesh_free(Mesh3D *m);

#endif
