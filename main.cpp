// CityLandscape_GLUT.cpp
// Compile: g++ CityLandscape_GLUT.cpp -lGL -lGLU -lglut -o CityLandscape
// Minimal comments — main context only

#include <GL/glut.h>
#include <cmath>
#include <vector>

// Animation state
float carX = -500.0f;
float sunX = -380.0f, sunY = 220.0f;
float cloud1X = -200.0f, cloud2X = 50.0f;
const int WIN_W = 1000, WIN_H = 700;

// plot a single pixel
inline void drawPixel(int x, int y) {
    glVertex2i(x, y);
}

// Bresenham line algorithm (draws points between endpoints)
void bresenhamLinePoints(int x1, int y1, int x2, int y2, std::vector<GLint>& verts) {
    int dx = abs(x2 - x1), dy = abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;
    int err = dx - dy;

    while (true) {
        verts.push_back(x1);
        verts.push_back(y1);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 > -dy) { err -= dy; x1 += sx; }
        if (e2 < dx)  { err += dx; y1 += sy; }
    }
}

// Midpoint circle algorithm (8-way symmetry)
void midpointCirclePoints(int xc, int yc, int r, std::vector<GLint>& verts) {
    int x = 0, y = r;
    int d = 1 - r;
    while (x <= y) {
        verts.push_back(xc + x); verts.push_back(yc + y);
        verts.push_back(xc - x); verts.push_back(yc + y);
        verts.push_back(xc + x); verts.push_back(yc - y);
        verts.push_back(xc - x); verts.push_back(yc - y);
        verts.push_back(xc + y); verts.push_back(yc + x);
        verts.push_back(xc - y); verts.push_back(yc + x);
        verts.push_back(xc + y); verts.push_back(yc - x);
        verts.push_back(xc - y); verts.push_back(yc - x);

        if (d < 0) d += 2 * x + 3;
        else { d += 2 * (x - y) + 5; y--; }
        x++;
    }
}

// Draw filled rectangle by horizontal scanlines using Bresenham
void drawFilledRect(int x, int y, int w, int h) {
    glBegin(GL_POINTS);
    for (int yy = y; yy <= y + h; ++yy) {
        std::vector<GLint> line;
        bresenhamLinePoints(x, yy, x + w, yy, line);
        for (size_t i = 0; i < line.size(); i += 2) drawPixel(line[i], line[i+1]);
    }
    glEnd();
}

// Draw outline rectangle using Bresenham
void drawRectOutline(int x, int y, int w, int h) {
    std::vector<GLint> v;
    bresenhamLinePoints(x, y, x + w, y, v);
    bresenhamLinePoints(x + w, y, x + w, y + h, v);
    bresenhamLinePoints(x + w, y + h, x, y + h, v);
    bresenhamLinePoints(x, y + h, x, y, v);
    glBegin(GL_POINTS);
    for (size_t i = 0; i < v.size(); i += 2) drawPixel(v[i], v[i+1]);
    glEnd();
}

// Draw filled circle using midpoint circle (fill via horizontal spans)
void drawFilledCircle(int xc, int yc, int r) {
    glBegin(GL_POINTS);
    for (int yy = yc - r; yy <= yc + r; ++yy) {
        int dx = (int)floor(sqrt((double)r*r - (yy - yc)*(yy - yc)));
        std::vector<GLint> line;
        bresenhamLinePoints(xc - dx, yy, xc + dx, yy, line);
        for (size_t i = 0; i < line.size(); i += 2) drawPixel(line[i], line[i+1]);
    }
    glEnd();
}

// Draw circle outline using midpoint algorithm
void drawCircleOutline(int xc, int yc, int r) {
    std::vector<GLint> v;
    midpointCirclePoints(xc, yc, r, v);
    glBegin(GL_POINTS);
    for (size_t i = 0; i < v.size(); i += 2) drawPixel(v[i], v[i+1]);
    glEnd();
}

// Building with window grid — uses Bresenham for walls and windows outlines
void drawBuilding(int bx, int by, int bw, int bh, float r, float g, float b) {
    glColor3f(r, g, b);
    drawFilledRect(bx, by, bw, bh);

    glColor3f(0.05f, 0.05f, 0.05f);
    drawRectOutline(bx, by, bw, bh);

    // windows grid
    int cols = 4;
    int rows = std::max(1, bh / 40);
    int wx = bx + 10;
    int wy = by + 10;
    int ww = (bw - 20) / cols - 6;
    int wh = 20;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            int x = wx + j * ((bw - 20) / cols);
            int y = wy + i * (wh + 10);
            // window background (some lit, some dark)
            if (((i + j) % 3) == 0) glColor3f(1.0f, 0.9f, 0.4f);
            else glColor3f(0.1f, 0.12f, 0.15f);
            drawFilledRect(x, y, ww, wh);
            glColor3f(0.02f, 0.02f, 0.02f);
            drawRectOutline(x, y, ww, wh);
        }
    }
}

// Road and lane markings
void drawRoad() {
    // road base
    glColor3f(0.15f, 0.15f, 0.16f);
    drawFilledRect(-500, -300, 1000, 140);

    // sidewalk
    glColor3f(0.22f, 0.22f, 0.24f);
    drawFilledRect(-500, -160, 1000, 30);

    // lane dashed lines
    glColor3f(1.0f, 0.9f, 0.2f);
    for (int x = -480; x <= 480; x += 80) drawFilledRect(x, -240, 50, 4);
}

// Lamp post
void drawLamp(int x, int y) {
    glColor3f(0.2f, 0.2f, 0.25f);
    drawFilledRect(x, y, 6, 60);             // post
    drawRectOutline(x, y, 6, 60);
    glColor3f(1.0f, 0.95f, 0.6f);
    drawFilledCircle(x + 3, y + 70, 10);     // lamp globe
}

// Simple tree (trunk + leaves as circles)
void drawTree(int x, int y) {
    glColor3f(0.45f, 0.25f, 0.07f);
    drawFilledRect(x, y, 12, 40); // trunk
    glColor3f(0.0f, 0.5f, 0.08f);
    drawFilledCircle(x + 6, y + 60, 30);
    drawFilledCircle(x - 10, y + 40, 22);
    drawFilledCircle(x + 22, y + 40, 22);
}

// Car body (uses lines and filled rects) with two wheels (circles)
void drawCar(float cx, float cy) {
    int x = (int)cx, y = (int)cy;
    // car base
    glColor3f(0.9f, 0.12f, 0.16f);
    drawFilledRect(x, y, 120, 30);

    // car top
    glColor3f(0.85f, 0.15f, 0.18f);
    // draw top as a polygon via small filled rectangles (approx using lines)
    drawFilledRect(x + 20, y + 30, 80, 24);

    // windows (dark)
    glColor3f(0.08f, 0.12f, 0.18f);
    drawFilledRect(x + 30, y + 35, 32, 14);
    drawFilledRect(x + 66, y + 35, 24, 14);

    // wheels
    glColor3f(0.06f, 0.06f, 0.06f);
    drawFilledCircle(x + 25, y - 10, 18);
    drawFilledCircle(x + 95, y - 10, 18);

    // wheel rims (outline)
    glColor3f(0.6f, 0.6f, 0.6f);
    drawCircleOutline(x + 25, y - 10, 10);
    drawCircleOutline(x + 95, y - 10, 10);
}

// Sun (filled circle)
void drawSun(float sx, float sy) {
    glColor3f(1.0f, 0.9f, 0.2f);
    drawFilledCircle((int)sx, (int)sy, 36);
}

// Cloud (group of circles)
void drawCloud(float cx, float cy, float scale = 1.0f) {
    glColor3f(1.0f, 1.0f, 1.0f);
    drawFilledCircle((int)(cx), (int)(cy), (int)(28 * scale));
    drawFilledCircle((int)(cx + 30 * scale), (int)(cy + 8 * scale), (int)(22 * scale));
    drawFilledCircle((int)(cx + 60 * scale), (int)(cy), (int)(24 * scale));
    drawFilledCircle((int)(cx + 35 * scale), (int)(cy - 12 * scale), (int)(20 * scale));
}

// skyline background (distant buildings)
void drawSkyline() {
    drawBuilding(-480, -60, 120, 160, 0.2f, 0.25f, 0.35f);
    drawBuilding(-320, -60, 100, 210, 0.18f, 0.2f, 0.28f);
    drawBuilding(-190, -60, 140, 180, 0.22f, 0.18f, 0.28f);
    drawBuilding(-20, -60, 110, 240, 0.25f, 0.22f, 0.3f);
    drawBuilding(110, -60, 150, 200, 0.15f, 0.18f, 0.22f);
    drawBuilding(290, -60, 120, 170, 0.19f, 0.23f, 0.27f);
}

// ground decorations: lamps and trees
void drawStreetFurniture() {
    for (int x = -420; x <= 420; x += 140) {
        drawLamp(x, -150);
        drawTree(x + 40, -150);
    }
}

// top-layer city (foreground buildings)
void drawForegroundBuildings() {
    drawBuilding(-420, -140, 160, 160, 0.35f, 0.15f, 0.18f);
    drawBuilding(-200, -140, 180, 160, 0.3f, 0.3f, 0.12f);
    drawBuilding(20, -140, 160, 160, 0.14f, 0.18f, 0.32f);
    drawBuilding(220, -140, 160, 160, 0.2f, 0.13f, 0.25f);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // sky color rectangle (clear already sets color) but fill to be safe
    glColor3f(0.35f, 0.7f, 0.95f);
    drawFilledRect(-500, -300, 1000, 600);

    // sun & clouds
    drawSun(sunX, sunY);
    drawCloud(cloud1X, 190, 1.0f);
    drawCloud(cloud1X + 160, 210, 0.8f);
    drawCloud(cloud2X, 150, 0.9f);

    // skyline far
    drawSkyline();

    // foreground buildings and street
    drawForegroundBuildings();

    drawRoad();
    drawStreetFurniture();

    // moving car on the road
    drawCar(carX, -200);

    glutSwapBuffers();
}

void update(int value) {
    // animate car
    carX += 3.4f;
    if (carX > 600) carX = -650.0f;

    // animate sun (simple parabolic arc)
    sunX += 0.6f;
    sunY = 120.0f + 140.0f * sin((sunX + 380.0f) * 3.14159f / 760.0f);
    if (sunX > 500) { sunX = -480; }

    // clouds drift
    cloud1X += 0.5f;
    cloud2X += 0.35f;
    if (cloud1X > 520) cloud1X = -520;
    if (cloud2X > 520) cloud2X = -520;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void init() {
    glClearColor(0.35f, 0.7f, 0.95f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-500, 500, -300, 300);
    glPointSize(1.0f);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutCreateWindow("City Landscape - Bresenham & Midpoint Circle (Advanced)");

    init();
    glutDisplayFunc(display);
    glutTimerFunc(0, update, 0);
    glutMainLoop();
    return 0;
}
