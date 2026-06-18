#include <math.h>
#include <stdio.h>

#define IMAGE_HEIGHT 1080
#define IMAGE_WIDTH 1920

struct point_f
{
    float x_;
    float y_;
};

struct color { 
    float r_, g_, b_; 
};

struct cube_bezier_curve
{
    struct color curve_color_;
    struct point_f point_[4];
};


int main()
{
    int SEGMENTS = 100;
    struct point_f bezier_curve_point_segments[SEGMENTS];

    // --- ИЗМЕНЕННЫЙ БЛОК ---
    struct cube_bezier_curve curve = {
        {0.4f, 0.8f, 0.1f}, // Цвет изменен на светло-зеленый
        {{0.1f, 0.9f},      // Новая форма кривой
         {0.3f, 0.2f},
         {0.7f, 0.8f},
         {0.9f, 0.1f}}
    };
    /* Предварительно вычисляем точки новой кривой. */
    for (int i = 0; i < SEGMENTS; ++i) {
        float t = (float)i / (SEGMENTS - 1);
        bezier_curve_point_segments[i] = get_bezier_point(t, &curve);
    }

    printf("P3\n%d %d\n255\n", IMAGE_WIDTH, IMAGE_HEIGHT);
    for (int j = 0; j < IMAGE_HEIGHT; ++j) {
        for (int i = 0; i < IMAGE_WIDTH; ++i) {
            struct point_f point = { (float)i / IMAGE_WIDTH, (float)j / IMAGE_HEIGHT };
            struct color pixel_color = get_color(&point, bezier_curve_point_segments, &curve.curve_color_, SEGMENTS);

            int ri = (int)(pixel_color.r_ * 255.999f);
            int gi = (int)(pixel_color.g_ * 255.999f);
            int bi = (int)(pixel_color.b_ * 255.999f);

            printf("%d %d %d\n", ri, gi, bi);
        }
    }
    return 0;
}

