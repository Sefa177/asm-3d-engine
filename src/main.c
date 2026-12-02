#define _POSIX_C_SOURCE 199309L
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/keysym.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include "raster.h"
#include "math3d.h"
#define WIDTH  960
#define HEIGHT 640
static double now_sec(void) {
struct timespec ts;
clock_gettime(CLOCK_MONOTONIC, &ts);
return ts.tv_sec + ts.tv_nsec * 1e-9;
}
int main(void) {
Display *dpy = XOpenDisplay(NULL);
if (!dpy) {
fprintf(stderr, "Error: Cannot open X11 display.\n");
return 1;
}
int screen = DefaultScreen(dpy);
Window win = XCreateSimpleWindow(dpy, RootWindow(dpy, screen), 100, 100,
WIDTH, HEIGHT, 1,
BlackPixel(dpy, screen), BlackPixel(dpy, screen));
XSelectInput(dpy, win, ExposureMask | KeyPressMask | StructureNotifyMask);
XMapWindow(dpy, win);
Atom wm_delete = XInternAtom(dpy, "WM_DELETE_WINDOW", False);
XSetWMProtocols(dpy, win, &wm_delete, 1);
GC gc = XCreateGC(dpy, win, 0, NULL);
uint32_t *framebuffer = aligned_alloc(64, WIDTH * HEIGHT * sizeof(uint32_t));
XImage *ximg = XCreateImage(dpy, DefaultVisual(dpy, screen), DefaultDepth(dpy, screen),
ZPixmap, 0, (char *)framebuffer, WIDTH, HEIGHT, 32, 0);
Mesh3D meshes[3] = {
mesh_create_cube(),
mesh_create_octahedron(),
mesh_create_torus()
};
int cur_mesh = 0;
float ax = 0.0f, ay = 0.0f, az = 0.0f;
float speed = 1.2f;
bool paused = false;
bool running = true;
double last_t = now_sec();
double fps_timer = last_t;
int frames = 0;
while (running) {
while (XPending(dpy)) {
XEvent ev;
XNextEvent(dpy, &ev);
if (ev.type == ClientMessage && (Atom)ev.xclient.data.l[0] == wm_delete) {
running = false;
} else if (ev.type == KeyPress) {
KeySym ks = XLookupKeysym(&ev.xkey, 0);
if (ks == XK_Escape || ks == XK_q) running = false;
else if (ks == XK_1) cur_mesh = 0;
else if (ks == XK_2) cur_mesh = 1;
else if (ks == XK_3) cur_mesh = 2;
else if (ks == XK_space) paused = !paused;
else if (ks == XK_w || ks == XK_Up) speed += 0.3f;
else if (ks == XK_s || ks == XK_Down) speed = (speed > 0.3f) ? speed - 0.3f : 0.1f;
}
}
double cur_t = now_sec();
float dt = (float)(cur_t - last_t);
last_t = cur_t;
if (!paused) {
ax += 0.9f * speed * dt;
ay += 1.3f * speed * dt;
az += 0.5f * speed * dt;
}
// 1. Clear framebuffer using x86-64 NASM rep stosq
asm_clear_buffer(framebuffer, WIDTH * HEIGHT, 0x000B0F17);
// 2. Project 3D vertices and rasterize lines in x86-64 NASM
Mesh3D *m = &meshes[cur_mesh];
Vec2i proj[512];
for (int i = 0; i < m->vert_count; i++) {
Vec3 r = vec3_rotate(m->verts[i], ax, ay, az);
proj[i] = vec3_project(r, WIDTH, HEIGHT, 480.0f, 4.5f);
}
for (int i = 0; i < m->edge_count; i++) {
Vec2i p0 = proj[m->edges[i].a];
Vec2i p1 = proj[m->edges[i].b];
asm_draw_line(framebuffer, WIDTH, HEIGHT, p0.x, p0.y, p1.x, p1.y, m->edges[i].color);
}
XPutImage(dpy, win, gc, ximg, 0, 0, 0, 0, WIDTH, HEIGHT);
frames++;
if (cur_t - fps_timer >= 0.5) {
double fps = frames / (cur_t - fps_timer);
char title[160];
snprintf(title, sizeof(title),
"ASM-3D-Engine | %s | %.1f FPS | [1/2/3] Mesh [W/S] Speed [Space] Pause",
m->name, fps);
XStoreName(dpy, win, title);
frames = 0;
fps_timer = cur_t;
}
struct timespec req = {0, 8000000L}; // ~120 FPS cap
nanosleep(&req, NULL);
}
for (int i = 0; i < 3; i++) mesh_free(&meshes[i]);
ximg->data = NULL;
XDestroyImage(ximg);
free(framebuffer);
XFreeGC(dpy, gc);
XDestroyWindow(dpy, win);
XCloseDisplay(dpy);
return 0;
}
