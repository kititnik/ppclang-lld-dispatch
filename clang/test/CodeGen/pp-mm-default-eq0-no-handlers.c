// RUN: not %clang -no-pie -fuse-ld=lld %s -o %t 2>&1 | FileCheck %s

// "= 0" without any handler cannot be linked: every cell is empty

typedef struct Circle { int r; } Circle;
typedef struct Rectangle { int w, h; } Rectangle;
struct Figure { unsigned color; } < Circle; Rectangle; >;

void PrintFigure<Figure* f>() = 0;

// CHECK: error: no handlers for PrintFigure

int main() {
    struct Figure.Circle fc;
    PrintFigure<&fc>();
}
