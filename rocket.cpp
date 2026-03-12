#if defined(__APPLE__)
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <cmath>
#include <cstdlib>
#include <iostream>

float rocketX = 0.0f;
float rocketY = 0.0f;
float speed = 0.05f;

void drawCircle(float cx, float cy, float r, int segments = 100) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; i++) {
        float angle = 2.0f * 3.1415926f * i / segments;
        float x = r * std::cos(angle);
        float y = r * std::sin(angle);
        glVertex2f(cx + x, cy + y);
    }
    glEnd();
}

void drawRocket() {
    // Body
    glColor3f(1.0f, 0.8f, 0.0f); // yellow
    glBegin(GL_POLYGON);
    glVertex2f(-0.08f, -0.25f);
    glVertex2f(0.08f, -0.25f);
    glVertex2f(0.08f, 0.15f);
    glVertex2f(-0.08f, 0.15f);
    glEnd();

    // Nose
    glColor3f(1.0f, 0.0f, 0.0f); // red
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.08f, 0.15f);
    glVertex2f(0.08f, 0.15f);
    glVertex2f(0.0f, 0.35f);
    glEnd();

    // Window
    glColor3f(0.1f, 0.45f, 0.8f); // blue
    drawCircle(0.0f, 0.03f, 0.045f);

    // Door
    glBegin(GL_POLYGON);
    glVertex2f(-0.03f, -0.25f);
    glVertex2f(0.03f, -0.25f);
    glVertex2f(0.03f, -0.05f);
    glVertex2f(-0.03f, -0.05f);
    glEnd();

    // Left wing
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.08f, -0.25f);
    glVertex2f(-0.08f, -0.12f);
    glVertex2f(-0.18f, -0.35f);
    glEnd();

    // Right wing
    glBegin(GL_TRIANGLES);
    glVertex2f(0.08f, -0.25f);
    glVertex2f(0.08f, -0.12f);
    glVertex2f(0.18f, -0.35f);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glTranslatef(rocketX, rocketY, 0.0f);
    drawRocket();

    glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y) {
    (void)x;
    (void)y;

    switch (key) {
    case 'w':
    case 'W':
        rocketY += speed;
        break;
    case 's':
    case 'S':
        rocketY -= speed;
        break;
    case 'a':
    case 'A':
        rocketX -= speed;
        break;
    case 'd':
    case 'D':
        rocketX += speed;
        break;
    case 27: // ESC
        std::exit(0);
    }

    // Keep rocket inside screen
    if (rocketX < -0.8f)
        rocketX = -0.8f;
    if (rocketX > 0.8f)
        rocketX = 0.8f;
    if (rocketY < -0.6f)
        rocketY = -0.6f;
    if (rocketY > 0.6f)
        rocketY = 0.6f;

    glutPostRedisplay();
}

void init() {
    glClearColor(0.05f, 0.02f, 0.2f, 1.0f); // dark background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}

void printUsage() {
    std::cout << "Rocket Control\n"
              << "Controls: W/A/S/D to move, ESC to quit\n"
              << "If no window appears on Linux, make sure DISPLAY is set and an X/Wayland session is running.\n";
}

int main(int argc, char **argv) {
#if !defined(__APPLE__)
    if (std::getenv("DISPLAY") == nullptr) {
        std::cerr << "Error: DISPLAY is not set, so GLUT cannot open a window.\n"
                  << "Run this program from a desktop session, or use X11 forwarding (ssh -X).\n";
        return 1;
    }
#endif

    printUsage();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 700);
    glutCreateWindow("Rocket Control - W S A D");

    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
