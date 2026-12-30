// RUN: not %clang -no-pie -fuse-ld=lld %s -o %t 2>&1 | FileCheck %s

// "= 0" has no default handler, so the linker reports every specialization
// without a handler, including the generalization itself (void)

#include <stdio.h>
#include <stdlib.h>

typedef struct Circle { int r; } Circle;
typedef struct Rectangle { int w, h; } Rectangle;
typedef struct Triangle { int a, b, c; } Triangle;
struct Figure { unsigned color; } < Circle; Rectangle; Triangle; >;

void PrintFigure<Figure* f>() = 0;

void PrintFigure<Figure.Rectangle* f>() {
    printf("Rectangle\n");
}

void PrintFigure<Figure.Triangle* f>() {
    printf("Triangle\n");
}

// CHECK-DAG: error: no handler for PrintFigure<void>
// CHECK-DAG: error: no handler for PrintFigure<Circle>

int main() {
    struct Figure.Rectangle fr;
    PrintFigure<&fr>();

    struct Figure.Circle fc;
    PrintFigure<&fc>();

    struct Figure.Triangle ft;
    PrintFigure<&ft>();
}
