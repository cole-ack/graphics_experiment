#ifndef DRAW_H
#define DRAW_H

#include <cstdio>

#include "vec3.h"

void drawcolor(FILE* f, const vec3& color) {
    auto r = static_cast<int>(color.x());
    auto g = static_cast<int>(color.y());
    auto b = static_cast<int>(color.z());
    
   

    fprintf(f, "%d %d %d\n", r, g, b);
}

#endif