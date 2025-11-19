#ifndef __MATRIX
#define __MATRIX

#include <math.h>

typedef struct {
    float x, y;
} V2;

typedef struct {
    float x, y, z;
} V3;

typedef struct {
    float cols[3][3];
} M3;

V3 V3_from_V2_point(V2 v) {
    return (V3){ v.x, v.y, 1 };
}

V3 V3_from_V2_direction(V2 v) {
    return (V3){ v.x, v.y, 0 };
}

V2 V2_from_V3(V3 v) {
    return (V2){ v.x / v.z, v.y / v.z };
}

V3 multiply_M3_V3(M3 m, V3 v) {
    return (V3){
        .x = m.cols[0][0] * v.x + m.cols[1][0] * v.y + m.cols[2][0] * v.z,
        .y = m.cols[0][1] * v.x + m.cols[1][1] * v.y + m.cols[2][1] * v.z,
        .z = m.cols[0][2] * v.x + m.cols[1][2] * v.y + m.cols[2][2] * v.z,
    };
}

M3 multiply_M3_M3(M3 a, M3 b) {
    M3 m = {0};
    m.cols[0][0] = a.cols[0][0] * b.cols[0][0]
                 + a.cols[1][0] * b.cols[0][1]
                 + a.cols[2][0] * b.cols[0][2];
    m.cols[1][0] = a.cols[0][0] * b.cols[1][0]
                 + a.cols[1][0] * b.cols[1][1]
                 + a.cols[2][0] * b.cols[1][2];
    m.cols[2][0] = a.cols[0][0] * b.cols[2][0]
                 + a.cols[1][0] * b.cols[2][1]
                 + a.cols[2][0] * b.cols[2][2];
    m.cols[0][1] = a.cols[0][1] * b.cols[0][0]
                 + a.cols[1][1] * b.cols[0][1]
                 + a.cols[2][1] * b.cols[0][2];
    m.cols[1][1] = a.cols[0][1] * b.cols[1][0]
                 + a.cols[1][1] * b.cols[1][1]
                 + a.cols[2][1] * b.cols[1][2];
    m.cols[2][1] = a.cols[0][1] * b.cols[2][0]
                 + a.cols[1][1] * b.cols[2][1]
                 + a.cols[2][1] * b.cols[2][2];
    m.cols[0][2] = a.cols[0][2] * b.cols[0][0]
                 + a.cols[1][2] * b.cols[0][1]
                 + a.cols[2][2] * b.cols[0][2];
    m.cols[1][2] = a.cols[0][2] * b.cols[1][0]
                 + a.cols[1][2] * b.cols[1][1]
                 + a.cols[2][2] * b.cols[1][2];
    m.cols[2][2] = a.cols[0][2] * b.cols[2][0]
                 + a.cols[1][2] * b.cols[2][1]
                 + a.cols[2][2] * b.cols[2][2];
    return m;
}

M3 M3_id() {
    M3 m = {0};
    m.cols[0][0] = 1;
    m.cols[1][1] = 1;
    m.cols[2][2] = 1;
    return m;
}

M3 M3_from_translation(V2 v) {
    M3 m = M3_id();
    m.cols[2][0] = v.x;
    m.cols[2][1] = v.y;
    return m;
}

M3 M3_from_scale(V2 v) {
    M3 m = M3_id();
    m.cols[0][0] = v.x;
    m.cols[1][1] = v.y;
    return m;
}

M3 M3_from_rotation(float r) {
    M3 m = M3_id();
    m.cols[0][0] = cos(r);
    m.cols[1][0] = -sin(r);
    m.cols[0][1] = sin(r);
    m.cols[1][1] = cos(r);
    return m;
}

#endif // __MATRIX
