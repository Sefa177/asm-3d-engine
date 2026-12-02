#include "math3d.h"
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

Vec3 vec3_rotate(Vec3 v, float ax, float ay, float az) {
    float cx = cosf(ax), sx = sinf(ax);
    float cy = cosf(ay), sy = sinf(ay);
    float cz = cosf(az), sz = sinf(az);

    // Rotate X
    float y1 = v.y * cx - v.z * sx;
    float z1 = v.y * sx + v.z * cx;
    v.y = y1; v.z = z1;

    // Rotate Y
    float x2 = v.x * cy + v.z * sy;
    float z2 = -v.x * sy + v.z * cy;
    v.x = x2; v.z = z2;

    // Rotate Z
    float x3 = v.x * cz - v.y * sz;
    float y3 = v.x * sz + v.y * cz;
    v.x = x3; v.y = y3;

    return v;
}

Vec2i vec3_project(Vec3 v, int width, int height, float fov, float viewer_dist) {
    float z = v.z + viewer_dist;
    if (z < 0.1f) z = 0.1f;
    float factor = fov / z;
    Vec2i p;
    p.x = (int)(v.x * factor + (width * 0.5f));
    p.y = (int)(-v.y * factor + (height * 0.5f));
    return p;
}

Mesh3D mesh_create_cube(void) {
    Mesh3D m;
    m.name = "3D Hyper-Cube (Tesseract)";
    m.vert_count = 16;
    m.edge_count = 32;
    m.verts = malloc(sizeof(Vec3) * m.vert_count);
    m.edges = malloc(sizeof(Edge) * m.edge_count);

    float sizes[2] = {1.35f, 0.65f};
    int idx = 0;
    for (int s = 0; s < 2; s++) {
        float d = sizes[s];
        for (int i = 0; i < 8; i++) {
            m.verts[idx++] = (Vec3){
                (i & 1) ? d : -d,
                (i & 2) ? d : -d,
                (i & 4) ? d : -d
            };
        }
    }

    int cube_e[12][2] = {
        {0,1},{1,3},{3,2},{2,0},
        {4,5},{5,7},{7,6},{6,4},
        {0,4},{1,5},{2,6},{3,7}
    };
    int e = 0;
    for (int i = 0; i < 12; i++) m.edges[e++] = (Edge){cube_e[i][0], cube_e[i][1], 0x0038BDF8};
    for (int i = 0; i < 12; i++) m.edges[e++] = (Edge){cube_e[i][0] + 8, cube_e[i][1] + 8, 0x00F43F5E};
    for (int i = 0; i < 8; i++)  m.edges[e++] = (Edge){i, i + 8, 0x004ADE80};
    return m;
}

Mesh3D mesh_create_octahedron(void) {
    Mesh3D m;
    m.name = "3D Diamond Octahedron";
    m.vert_count = 6;
    m.edge_count = 12;
    m.verts = malloc(sizeof(Vec3) * 6);
    m.edges = malloc(sizeof(Edge) * 12);

    m.verts[0] = (Vec3){ 0,  1.8f,  0};
    m.verts[1] = (Vec3){ 0, -1.8f,  0};
    m.verts[2] = (Vec3){ 1.5f, 0,   0};
    m.verts[3] = (Vec3){-1.5f, 0,   0};
    m.verts[4] = (Vec3){ 0,   0,  1.5f};
    m.verts[5] = (Vec3){ 0,   0, -1.5f};

    int list[12][2] = {
        {0,2},{0,3},{0,4},{0,5},
        {1,2},{1,3},{1,4},{1,5},
        {2,4},{4,3},{3,5},{5,2}
    };
    for (int i = 0; i < 12; i++) {
        m.edges[i] = (Edge){list[i][0], list[i][1], (i < 8) ? 0x00FACC15 : 0x00A855F7};
    }
    return m;
}

Mesh3D mesh_create_torus(void) {
    Mesh3D m;
    m.name = "3D Torus Ring";
    int rings = 24, segs = 12;
    m.vert_count = rings * segs;
    m.edge_count = rings * segs * 2;
    m.verts = malloc(sizeof(Vec3) * m.vert_count);
    m.edges = malloc(sizeof(Edge) * m.edge_count);

    float R = 1.25f, r = 0.45f;
    int v = 0;
for (int i = 0; i < rings; i++) {
float theta = (float)i / rings * 2.0f * (float)M_PI;
for (int j = 0; j < segs; j++) {
float phi = (float)j / segs * 2.0f * (float)M_PI;
m.verts[v++] = (Vec3){
(R + r * cosf(phi)) * cosf(theta),
r * sinf(phi),
(R + r * cosf(phi)) * sinf(theta)
};
}
}
int e = 0;
for (int i = 0; i < rings; i++) {
int next_i = (i + 1) % rings;
for (int j = 0; j < segs; j++) {
int next_j = (j + 1) % segs;
int curr = i * segs + j;
m.edges[e++] = (Edge){curr, next_i * segs + j, 0x0022D3EE};
m.edges[e++] = (Edge){curr, i * segs + next_j, 0x00818CF8};
}
}
return m;
}
void mesh_free(Mesh3D *m) {
free(m->verts);
free(m->edges);
}
