#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_OBJECTS 100

// ANSI Color Codes
#define COLOR_RESET   "\033[0m"
#define COLOR_FRAME   "\033[1;34m" // Bright Blue
#define COLOR_BG      "\033[2;37m" // Dim Gray
#define COLOR_RECT    "\033[1;36m" // Bright Cyan
#define COLOR_LINE    "\033[1;33m" // Bright Yellow
#define COLOR_CIRCLE  "\033[1;35m" // Bright Magenta
#define COLOR_TRI     "\033[1;32m" // Bright Green

typedef enum {
    RECTANGLE,
    LINE,
    CIRCLE,
    TRIANGLE
} ShapeType;

typedef struct {
    int id;
    ShapeType type;

    union {
        struct {
            int x, y, w, h;
        } rect;

        struct {
            int x1, y1, x2, y2;
        } line;

        struct {
            int xc, yc, r;
        } circle;

        struct {
            int x1, y1, x2, y2, x3, y3;
        } triangle;
    } data;

} Shape;

char canvas[HEIGHT][WIDTH];
const char* colorCanvas[HEIGHT][WIDTH]; // Tracks color per cell
Shape objects[MAX_OBJECTS];
int objectCount = 0;
int nextId = 1;

void clearCanvas() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = '_';
            colorCanvas[i][j] = COLOR_BG;
        }
    }
}

void putPixel(int x, int y, const char* color) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = '*';
        colorCanvas[y][x] = color;
    }
}

void drawLinePrimitive(int x1, int y1, int x2, int y2, const char* color) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int err = dx - dy;

    while (1) {
        putPixel(x1, y1, color);

        if (x1 == x2 && y1 == y2)
            break;

        int e2 = 2 * err;

        if (e2 > -dy) {
            err -= dy;
            x1 += sx;
        }

        if (e2 < dx) {
            err += dx;
            y1 += sy;
        }
    }
}

void drawRectanglePrimitive(int x, int y, int w, int h, const char* color) {
    for (int i = x; i < x + w; i++) {
        putPixel(i, y, color);
        putPixel(i, y + h - 1, color);
    }

    for (int i = y; i < y + h; i++) {
        putPixel(x, i, color);
        putPixel(x + w - 1, i, color);
    }
}

void drawCirclePrimitive(int xc, int yc, int r, const char* color) {
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    while (y >= x) {
        putPixel(xc + x, yc + y, color);
        putPixel(xc - x, yc + y, color);
        putPixel(xc + x, yc - y, color);
        putPixel(xc - x, yc - y, color);

        putPixel(xc + y, yc + x, color);
        putPixel(xc - y, yc + x, color);
        putPixel(xc + y, yc - x, color);
        putPixel(xc - y, yc - x, color);

        x++;

        if (d > 0) {
            y--;
            d += 4 * (x - y) + 10;
        } else {
            d += 4 * x + 6;
        }
    }
}

void drawTrianglePrimitive(int x1, int y1, int x2, int y2, int x3, int y3, const char* color) {
    drawLinePrimitive(x1, y1, x2, y2, color);
    drawLinePrimitive(x2, y2, x3, y3, color);
    drawLinePrimitive(x3, y3, x1, y1, color);
}

void redrawCanvas() {
    clearCanvas();

    for (int i = 0; i < objectCount; i++) {
        Shape *s = &objects[i];

        switch (s->type) {
            case RECTANGLE:
                drawRectanglePrimitive(s->data.rect.x, s->data.rect.y, s->data.rect.w, s->data.rect.h, COLOR_RECT);
                break;

            case LINE:
                drawLinePrimitive(s->data.line.x1, s->data.line.y1, s->data.line.x2, s->data.line.y2, COLOR_LINE);
                break;

            case CIRCLE:
                drawCirclePrimitive(s->data.circle.xc, s->data.circle.yc, s->data.circle.r, COLOR_CIRCLE);
                break;

            case TRIANGLE:
                drawTrianglePrimitive(s->data.triangle.x1, s->data.triangle.y1, s->data.triangle.x2, s->data.triangle.y2, s->data.triangle.x3, s->data.triangle.y3, COLOR_TRI);
                break;
        }
    }
}

void displayCanvas() {
    redrawCanvas();

    printf("\033[H\033[J"); // Wipes terminal clean

    // Top Border
    printf("%s+", COLOR_FRAME); 
    for(int j = 0; j < WIDTH; j++) printf("-");
    printf("+%s\n", COLOR_RESET); 

    for (int i = 0; i < HEIGHT; i++) {
        printf("%s|%s", COLOR_FRAME, COLOR_RESET); // Left Border

        for (int j = 0; j < WIDTH; j++) {
            printf("%s%c%s", colorCanvas[i][j], canvas[i][j], COLOR_RESET);
        }
        printf("%s|%s\n", COLOR_FRAME, COLOR_RESET); // Right Border
    }

    // Bottom Border
    printf("%s+", COLOR_FRAME);
    for(int j = 0; j < WIDTH; j++) printf("-");
    printf("+%s\n", COLOR_RESET);
}

void addRectangle() {
    Shape s;
    s.id = nextId++;
    s.type = RECTANGLE;

    printf("x y width height: ");
    if (scanf("%d %d %d %d", &s.data.rect.x, &s.data.rect.y, &s.data.rect.w, &s.data.rect.h) != 4) {
        printf("Invalid input parameters.\n");
    }
    while (getchar() != '\n');

    objects[objectCount++] = s;
    printf("Rectangle ID = %d\n", s.id);
}

void addLine() {
    Shape s;
    s.id = nextId++;
    s.type = LINE;

    printf("x1 y1 x2 y2: ");
    if (scanf("%d %d %d %d", &s.data.line.x1, &s.data.line.y1, &s.data.line.x2, &s.data.line.y2) != 4) {
        printf("Invalid input parameters.\n");
    }
    while (getchar() != '\n');

    objects[objectCount++] = s;
    printf("Line ID = %d\n", s.id);
}

void addCircle() {
    Shape s;
    s.id = nextId++;
    s.type = CIRCLE;

    printf("centerX centerY radius: ");
    if (scanf("%d %d %d", &s.data.circle.xc, &s.data.circle.yc, &s.data.circle.r) != 3) {
        printf("Invalid input parameters.\n");
    }
    while (getchar() != '\n');

    objects[objectCount++] = s;
    printf("Circle ID = %d\n", s.id);
}

void addTriangle() {
    Shape s;
    s.id = nextId++;
    s.type = TRIANGLE;

    printf("x1 y1 x2 y2 x3 y3: ");
    if (scanf("%d %d %d %d %d %d", &s.data.triangle.x1, &s.data.triangle.y1, &s.data.triangle.x2, &s.data.triangle.y2, &s.data.triangle.x3, &s.data.triangle.y3) != 6) {
        printf("Invalid input parameters.\n");
    }
    while (getchar() != '\n');

    objects[objectCount++] = s;
    printf("Triangle ID = %d\n", s.id);
}

void loadDemoScene() {
    objectCount = 0; // Reset objects
    nextId = 1;

    // Big Center Outer Circle
    Shape c1 = {nextId++, CIRCLE, .data.circle = {40, 12, 10}};
    // Inner Hub Circle
    Shape c2 = {nextId++, CIRCLE, .data.circle = {40, 12, 4}};
    // Outer Bounding Box
    Shape r1 = {nextId++, RECTANGLE, .data.rect = {15, 3, 50, 18}};
    // Top Framing Line
    Shape l1 = {nextId++, LINE, .data.line = {5, 1, 74, 1}};
    // Bottom Framing Line
    Shape l2 = {nextId++, LINE, .data.line = {5, 23, 74, 23}};
    // Accent Triangle Left
    Shape t1 = {nextId++, TRIANGLE, .data.triangle = {3, 12, 12, 5, 12, 19}};
    // Accent Triangle Right
    Shape t2 = {nextId++, TRIANGLE, .data.triangle = {76, 12, 67, 5, 67, 19}};

    objects[objectCount++] = c1;
    objects[objectCount++] = c2;
    objects[objectCount++] = r1;
    objects[objectCount++] = l1;
    objects[objectCount++] = l2;
    objects[objectCount++] = t1;
    objects[objectCount++] = t2;

    printf("Demo complex scene loaded successfully!\n");
}

int main() {
    int choice;
    clearCanvas();

    while (1) {
        printf("\n===== 2D MULTI-COLOR GRAPHICS ENGINE =====\n");
        printf("1. Add Rectangle (Cyan)\n");
        printf("2. Add Line (Yellow)\n");
        printf("3. Add Circle (Magenta)\n");
        printf("4. Add Triangle (Green)\n");
        printf("5. Load Demo Scene (Instant Blueprint Visual)\n");
        printf("6. Display Picture\n");
        printf("7. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice input\n");
            while (getchar() != '\n'); 
            continue;
        }
        while (getchar() != '\n'); 

        switch (choice) {
            case 1: addRectangle(); break;
            case 2: addLine(); break;
            case 3: addCircle(); break;
            case 4: addTriangle(); break;
            case 5: loadDemoScene(); break;
            case 6: displayCanvas(); break;
            case 7: return 0;
            default: printf("Invalid choice\n");
        }
    }

    return 0;
}