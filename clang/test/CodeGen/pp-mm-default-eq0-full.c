// RUN: %clang -no-pie -fuse-ld=lld %s -o %t
// RUN: %t 2>&1 | FileCheck %s

// "= 0" links when every cell has a handler, including void

#include <stdio.h>

typedef struct Circle { int r; } Circle;
typedef struct Rectangle { int w, h; } Rectangle;
typedef struct Triangle { int a, b, c; } Triangle;
struct Figure { unsigned color; } < Circle; Rectangle; Triangle; >;

void PrintFigure<Figure* f>() = 0;

void PrintFigure<Figure.void* f>() { printf("void\n"); }
void PrintFigure<Figure.Circle* f>() { printf("Circle\n"); }
void PrintFigure<Figure.Rectangle* f>() { printf("Rectangle\n"); }
void PrintFigure<Figure.Triangle* f>() { printf("Triangle\n"); }

void Pair<Figure* a, Figure* b>() = 0;

void Pair<Figure.void* a, Figure.void* b>() { printf("void + void\n"); }
void Pair<Figure.void* a, Figure.Circle* b>() { printf("void + Circle\n"); }
void Pair<Figure.void* a, Figure.Rectangle* b>() { printf("void + Rectangle\n"); }
void Pair<Figure.void* a, Figure.Triangle* b>() { printf("void + Triangle\n"); }
void Pair<Figure.Circle* a, Figure.void* b>() { printf("Circle + void\n"); }
void Pair<Figure.Circle* a, Figure.Circle* b>() { printf("Circle + Circle\n"); }
void Pair<Figure.Circle* a, Figure.Rectangle* b>() { printf("Circle + Rectangle\n"); }
void Pair<Figure.Circle* a, Figure.Triangle* b>() { printf("Circle + Triangle\n"); }
void Pair<Figure.Rectangle* a, Figure.void* b>() { printf("Rectangle + void\n"); }
void Pair<Figure.Rectangle* a, Figure.Circle* b>() { printf("Rectangle + Circle\n"); }
void Pair<Figure.Rectangle* a, Figure.Rectangle* b>() { printf("Rectangle + Rectangle\n"); }
void Pair<Figure.Rectangle* a, Figure.Triangle* b>() { printf("Rectangle + Triangle\n"); }
void Pair<Figure.Triangle* a, Figure.void* b>() { printf("Triangle + void\n"); }
void Pair<Figure.Triangle* a, Figure.Circle* b>() { printf("Triangle + Circle\n"); }
void Pair<Figure.Triangle* a, Figure.Rectangle* b>() { printf("Triangle + Rectangle\n"); }
void Pair<Figure.Triangle* a, Figure.Triangle* b>() { printf("Triangle + Triangle\n"); }

int main() {
    struct Figure g;
    struct Figure.Circle c;
    struct Figure.Rectangle r;
    struct Figure.Triangle t;

    // CHECK: void
    PrintFigure<&g>();
    // CHECK: Circle
    PrintFigure<&c>();
    // CHECK: Rectangle
    PrintFigure<&r>();
    // CHECK: Triangle
    PrintFigure<&t>();
    // CHECK: void + Circle
    Pair<&g, &c>();
    // CHECK: Rectangle + void
    Pair<&r, &g>();
    // CHECK: Circle + Triangle
    Pair<&c, &t>();
    // CHECK: Triangle + Rectangle
    Pair<&t, &r>();
    // CHECK: void + void
    Pair<&g, &g>();
    return 0;
}
