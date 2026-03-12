#include <GL/freeglut.h>
#include <cmath>
#include <vector>
#include <cstdlib>

float angleOffset = 0.0f;

void drawLineBresenham(int x1, int y1, int x2, int y2)
{
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int err = dx - dy;

    while (true)
    {
        glVertex2i(x1, y1);

        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * err;

        if (e2 > -dy)
        {
            err -= dy;
            x1 += sx;
        }

        if (e2 < dx)
        {
            err += dx;
            y1 += sy;
        }
    }
}

void drawLineDDA(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;

    float steps = fmax(abs(dx), abs(dy));

    float xIncrement = dx / steps;
    float yIncrement = dy / steps;

    float x = x1;
    float y = y1;

    for (int i = 0; i <= steps; i++)
    {
        glVertex2i(round(x), round(y));
        x += xIncrement;
        y += yIncrement;
    }
}

void drawStars()
{
    glBegin(GL_POINTS);

    for (int i = 0; i < 120; i++)
    {
        int x = rand() % 1600 - 800;
        int y = rand() % 1600 - 800;

        drawLineDDA(x, y, x + 1, y + 1);
    }

    glEnd();
}

void drawSpiral()
{
    std::vector<std::pair<int, int>> points;

    float radius = 10;
    float angle = angleOffset;

    for (int i = 0; i < 400; i++)
    {
        int x = radius * cos(angle);
        int y = radius * sin(angle);

        points.push_back({ x, y });

        radius += 1.5;
        angle += 0.15;
    }

    glBegin(GL_POINTS);

    for (int i = 0; i < points.size() - 1; i++)
    {
        float t = (float)i / points.size();

        float r = 0.6 * (1 - t);
        float g = 0.3 * t;
        float b = 1.0;

        glColor3f(r, g, b);

        drawLineBresenham(
            points[i].first,
            points[i].second,
            points[i + 1].first,
            points[i + 1].second
        );
    }

    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawStars();
    drawSpiral();

    glutSwapBuffers();
}

void timer(int value)
{
    angleOffset += 0.02;

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void init()
{
    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-800, 800, -800, 800);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(900, 900);

    glutCreateWindow("DDA and Bresenham Spiral");

    init();

    glutDisplayFunc(display);

    glutTimerFunc(0, timer, 0);

    glutMainLoop();

    return 0;
}