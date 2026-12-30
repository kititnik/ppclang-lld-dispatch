// RUN: not %clang -no-pie -fuse-ld=lld %s -o %t 2>&1 | FileCheck %s

// "= 0" has no default handler, so the linker reports every specialization
// without a handler, including the generalization itself (void)

#include <stdio.h>
#include <stdlib.h>

typedef struct Circle { int r; } Circle;
typedef struct Rectangle { int w, h; } Rectangle;
typedef struct Triangle { int a, b, c; } Triangle;
struct Figure { unsigned color; } < Circle; Rectangle; Triangle; >;

double CalculatePerimeter<Figure* f>() = 0;

double CalculatePerimeter<Figure.Rectangle* f>() {
    printf("Rectangle\n");
    return 2 * (f->@w + f->@h);
}

double CalculatePerimeter<Figure.Triangle* f>() {
    printf("Triangle");
    return f->@a + f->@b + f->@c;  
}

// CHECK-DAG: error: no handler for CalculatePerimeter<void>
// CHECK-DAG: error: no handler for CalculatePerimeter<Circle>

int main() {
    struct Figure.Rectangle fr;
    double pr = CalculatePerimeter<&fr>();

    struct Figure.Circle fc;
    double pc = CalculatePerimeter<&fc>();

    struct Figure.Triangle ft;
    double pt = CalculatePerimeter<&ft>();

    printf("Perimeters: %f %f %f\n", pr, pc, pt);
}
