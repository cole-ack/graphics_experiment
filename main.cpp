#include "vec3.h"
#include "draw.h"
#include <filesystem>

namespace fs = std::filesystem;


bool insideSquare(int x, int y, int cx, int cy, int halfsize) {
    return (x >= cx - halfsize && x <= cx + halfsize &&
            y >= cy - halfsize && y <= cy + halfsize);
}

int main() {

    fs::remove("output.mp4");
    std::string folder = "frames";
    if (!fs::exists(folder)) {
        fs::create_directory(folder);
    }

    for (const auto& entry : fs::directory_iterator(folder)) {
        fs::remove(entry);
    }

    char buf[256];

    // Image
    int image_width = 400;
    int image_height = 400;

    // Camera
    double dz = 50;

    // Colors
    vec3 green(0, 255, 0);
    vec3 black(0, 0, 0);

    double depth = 0.0;


    for (int i = 0; i < 100; i++) {
        depth += 15;
        snprintf(buf, sizeof(buf), "frames/output-%02d.ppm", i);
        const char *output_path = buf;
        FILE *f = fopen(output_path, "wb");
        fprintf(f, "P3\n");
        fprintf(f, "%d %d\n", image_width, image_height);
        fprintf(f, "255\n");
        int radius = 2;

        double scale = double(dz) / double(dz + depth);

        int xtl = image_width/2 - int(50 * scale);
        int ytl = image_height/2 - int(50 * scale);

        int xtr = image_width/2 + int(50 * scale);
        int ytr = image_height/2 - int(50 * scale);

        int xbl = image_width/2 - int(50 * scale);
        int ybl = image_height/2 + int(50 * scale);

        int xbr = image_width/2 + int(50 * scale);
        int ybr = image_height/2 + int(50 * scale);

        
        for (int y = 0; y < image_height; y++){
            for (int x = 0; x < image_width; x++) {
                if (insideSquare(x, y, xtl, ytl, radius) || insideSquare(x, y, xtr, ytr, radius) ||
                    insideSquare(x, y, xbl, ybl, radius) || insideSquare(x, y, xbr, ybr, radius)) {

                    drawcolor(f, green);
                } else {
                    drawcolor(f, black);
                }
            }
        }
        fclose(f);
        printf("Generated %s\n", output_path);
    }   
}