// UNIT-NOTE: one TU, PhCollDetectSub.cpp + PhCollData.cpp: .text 0x80124EB8-0x80128404
// (PhCollDetectSub, then PhCollData from its ctor at 0x80127F44 and the weak ~PhCollisionList at
// 0x80127FC8), .data 0x8024BA78-0x8024BAFB, .sdata 0x802A4E98-0x802A4EB7, .sbss
// 0x802A9848-0x802A9857, .sdata2 0x802AB5C0-0x802AB5EF. The .data/.sdata RTTI blocks list
// PhCollData, VoidPList and PhCollisionList before PhCollDetectSub (reverse key-function order),
// so the two provisional units are one file.

#define RMT_VECTOR_COPY_CTOR
#define RMT_VECTOR_ASSIGN
#include "game/PhCollDetectSub.h"
#include "game/PhCollData.h"

// TODO(header): the collision elements (game/PhCyl.cpp)
class PhCollEl {
public:
    virtual ~PhCollEl();
    rmt::Vector m_position;      // 0x4
    unsigned char m_pad10[0x30]; // 0x10
};

// oriented box
class PhOBBox : public PhCollEl {
public:
    rmt::Vector m_axis[3]; // 0x40
    float m_extent[3];     // 0x64 (half extents)
};

class PhCyl : public PhCollEl {
public:
    rmt::Vector m_axis;  // 0x40
    float m_halfLength;  // 0x4C
    float m_radius;      // 0x50
    bool m_unk54;        // 0x54
};

extern "C" float fn_8012A5B8(PhOBBox* box, rmt::Vector* axis);              // projected radius
extern "C" float fn_8012A6A4(PhOBBox* box, rmt::Vector* axis, int skip);    // projected radius
extern "C" void fn_8012A7B0(PhOBBox* box, rmt::Vector* out, int index);     // corner offset
extern "C" void fn_8012A874(PhOBBox* box, rmt::Vector* out, int axis, int index); // edge offset
// end TODO(header)

// TODO(header): PhSymMat (symmetric 3x3 matrix, vtable 0x8024D3B4, dtor 0x8013BE34)
#ifndef GAME_PHSYMMAT_TODO
#define GAME_PHSYMMAT_TODO
class PhSymMat {
public:
    virtual ~PhSymMat();
    float m_xx, m_yy, m_zz, m_xy, m_xz, m_yz; // 0x4
};
#endif
// @rename 0x8013BE34 __dt__8PhSymMatFv
// end TODO(header)

// TODO(header): PhContact (one contact between two PhCollEls, size 0x94)
struct PhContact {
    PhContact(PhCollEl* el0, rmt::Vector* point0, PhCollEl* el1, rmt::Vector* point1,
              rmt::Vector* normal, float depth);
    ~PhContact() {}
    PhCollEl* m_el0;               // 0x0
    PhCollEl* m_el1;               // 0x4
    rmt::Vector m_normal;          // 0x8
    float m_depth;                 // 0x14
    unsigned char m_unk18[0x10];   // 0x18
    PhSymMat m_mat0;               // 0x28
    PhSymMat m_mat1;               // 0x44
    PhSymMat m_mat2;               // 0x60
    float m_unk7C[6];              // 0x7C
};
extern "C" void fn_8012257C(PhContact* contact, PhCollEl* el0, rmt::Vector* point0, PhCollEl* el1,
                            rmt::Vector* point1, rmt::Vector* normal, float depth); // Set
// @rename 0x801224EC __ct__9PhContactFP8PhCollElPQ23rmt6VectorP8PhCollElPQ23rmt6VectorPQ23rmt6Vectorf
// end TODO(header)

// @rename 0x8013F83C __ct__9VoidPListFi
// @rename 0x8013F894 __dt__9VoidPListFv

extern "C" void fn_801A3E64(rmt::Vector* out, const rmt::Vector* a, const rmt::Vector* b); // CrossProduct
extern "C" rmt::Vector* fn_801A3EA0(rmt::Vector* v);                                     // Normalize

// @data 0x802A9848 s_allContacts__15PhCollDetectSub
// @data 0x802A9854 s_freeContacts__10PhCollData
bool PhCollDetectSub::s_allContacts;

inline float Sign(float f) {
    float s = f < 0.0f ? -1.0f : (f > 0.0f ? 1.0f : 0.0f);
    return s;
}

inline float Max(float a, float b) {
    return a < b ? b : a;
}

inline float Min(float a, float b) {
    return a < b ? a : b;
}

// Normalizes v; returns its former length (0 for a null vector).
inline float Normalize(rmt::Vector& v) {
    float len = v.x * v.x + v.y * v.y + v.z * v.z;
    if (len > 1e-7f) {
        len = sqrtf(len);
        float inv = 1.0f / len;
        v.x *= inv;
        v.y *= inv;
        v.z *= inv;
    } else {
        v.x = v.y = v.z = len = 0.0f;
    }
    return len;
}

// out = a + b * s
inline void ScaleAdd(rmt::Vector& out, const rmt::Vector& a, float s, const rmt::Vector& b) {
    out.x = a.x + b.x * s;
    out.y = a.y + b.y * s;
    out.z = a.z + b.z * s;
}

// MSL math.h's inline sqrtf
inline float PhSqrt(float x) {
    static const double _half = .5;
    static const double _three = 3.0;
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte((double)x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        guess = _half * guess * (_three - guess * guess * x);
        y = (float)(x * guess);
        return y;
    }
    return x;
}

inline bool IsMax(float a, float b, float c) {
    return a >= b && a >= c;
}

inline bool IsMin(float a, float b, float c) {
    return a < b && a < c;
}

inline bool IsNeither(int a, int b, int value) {
    return a != value && b != value;
}

inline int NextAxis(int axis) {
    return axis >= 2 ? 0 : axis + 1;
}

// 0x80124EB8
PhCollDetectSub::PhCollDetectSub() {
    m_unk4 = 0;
    m_data = 0;
    m_unk10 = 10000;
    m_tolerance = 0.0f;
}

// 0x80124EE4
PhCollDetectSub::~PhCollDetectSub() {}

// 0x80124F30
// NONMATCHING: frame 0x1e0 vs 0x1c8, one fewer saved FPR; target keeps &proj in a register and allocates arrays differently (94.8% under 1.2.5n)
void PhCollDetectSub::fn_80124F30(PhOBBox* a, PhOBBox* b) {
    float proj[3];
    float dots[4][3];
    float sep[4][3];
    int order[3];
    rmt::Vector corner;
    rmt::Vector point;
    rmt::Vector normal;
    int i;

    m_delta.Sub(b->m_position, a->m_position);
    proj[0] = m_delta.DotProduct(a->m_axis[0]);
    proj[1] = m_delta.DotProduct(a->m_axis[1]);
    proj[2] = m_delta.DotProduct(a->m_axis[2]);
    for (i = 0; i < 4; i++) {
        fn_8012A7B0(b, &corner, i);
        for (int k = 0; k < 3; k++) {
            dots[i][k] = corner.DotProduct(a->m_axis[k]);
            sep[i][k] = rmt::Abs(proj[k]) - (a->m_extent[k] + rmt::Abs(dots[i][k]));
        }
    }
    for (i = 0; i < 4; i++) {
        fn_801264C0(sep[i][0], sep[i][1], sep[i][2], order);
        for (int j = 0; j < 3; j++) {
            int k = order[j];
            if (rmt::Abs(proj[k]) > a->m_extent[k]) {
                float s = sep[i][k];
                if (s <= m_tolerance && s > -a->m_extent[k]) {
                    float sign = Sign(-proj[k] * dots[i][k]);
                    int k1 = NextAxis(k);
                    float e1 = rmt::Abs(proj[k1] + sign * dots[i][k1]) - a->m_extent[k1];
                    if (e1 <= (s > 0.0f ? m_tolerance : 0.0f)) {
                        int k2 = NextAxis(k1);
                        float e2 = rmt::Abs(proj[k2] + sign * dots[i][k2]) - a->m_extent[k2];
                        if (e2 <= (s > 0.0f ? m_tolerance : 0.0f)) {
                            fn_8012A7B0(b, &corner, i);
                            corner.x = b->m_position.x + corner.x * sign;
                            corner.y = b->m_position.y + corner.y * sign;
                            corner.z = b->m_position.z + corner.z * sign;
                            float t = s * -Sign(proj[k]);
                            ScaleAdd(point, corner, t, a->m_axis[k]);
                            if (s > 0.0f && (e1 > 0.0f || e2 > 0.0f)) {
                                fn_8012561C(a, &point, k, e1, e2);
                                normal.Sub(point, corner);
                                s = Normalize(normal) * Sign(s);
                                if (s < 0.0f) {
                                    normal.Scale(-1.0f);
                                }
                            } else {
                                normal = a->m_axis[k];
                                normal.Scale(-Sign(proj[k]));
                            }
                            fn_80127E44(a, &point, b, &corner, &normal, s);
                            break;
                        }
                    }
                }
            }
        }
    }
}

// 0x8012561C
void PhCollDetectSub::fn_8012561C(PhOBBox* box, rmt::Vector* point, int axis, float e1, float e2) {}

// 0x80125620
// NONMATCHING: register/stack-slot allocation differences (99.1% under 1.2.5n)
void PhCollDetectSub::fn_80125620(PhOBBox* a, PhOBBox* b) {
    rmt::Vector cross;
    rmt::Vector edgeA;
    rmt::Vector edgeB;

    m_delta.Sub(b->m_position, a->m_position);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            fn_801A3E64(&cross, &a->m_axis[i], &b->m_axis[j]);
            cross.Scale(a->m_extent[i] * b->m_extent[j]);
            float len = cross.MagnitudeSqr();
            if (len > 1e-6f) {
                float d = m_delta.DotProduct(cross);
                if (rmt::Abs(d) > 1e-6f) {
                    len = PhSqrt(len);
                    float inv = 1.0f / len;
                    float dist = d * inv;
                    for (int k = 0; k < 2; k++) {
                        fn_8012A874(a, &edgeA, i, k);
                        float pa = inv * edgeA.DotProduct(cross);
                        for (int l = 0; l < 2; l++) {
                            fn_8012A874(b, &edgeB, j, l);
                            float pb = inv * edgeB.DotProduct(cross);
                            float sep = rmt::Abs(dist) - (rmt::Abs(pa) + rmt::Abs(pb));
                            float m = Max(rmt::Abs(pa), rmt::Abs(pb));
                            if (rmt::Abs(pa) > 1e-6f && rmt::Abs(pb) > 1e-6f &&
                                sep < m_tolerance && sep > -m) {
                                if (dist * pa < 0.0f) {
                                    edgeA.Scale(-1.0f);
                                }
                                if (-dist * pb < 0.0f) {
                                    edgeB.Scale(-1.0f);
                                }
                                fn_80125C8C(&edgeA, &a->m_axis[i], &edgeB, &b->m_axis[j], &cross,
                                            a->m_extent[i], b->m_extent[j], len, sep, a, b);
                            }
                        }
                    }
                }
            }
        }
    }
}

// 0x80125A58
// NONMATCHING: register allocation / scheduling in the separating-axis loop (92.8% under 1.2.5n)
bool PhCollDetectSub::fn_80125A58(PhOBBox* a, PhOBBox* b) {
    rmt::Vector cross;
    int i;

    for (i = 0; i < 3; i++) {
        float r = fn_8012A5B8(b, &a->m_axis[i]);
        if (rmt::Abs(m_delta.DotProduct(a->m_axis[i])) > m_tolerance + (a->m_extent[i] + r)) {
            return true;
        }
        r = fn_8012A5B8(a, &b->m_axis[i]);
        if (rmt::Abs(m_delta.DotProduct(b->m_axis[i])) > m_tolerance + (b->m_extent[i] + r)) {
            return true;
        }
    }
    for (i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            fn_801A3E64(&cross, &a->m_axis[i], &b->m_axis[j]);
            if (m_tolerance > 0.0f) {
                fn_801A3EA0(&cross);
            }
            float rb = fn_8012A6A4(b, &cross, j);
            float ra = fn_8012A6A4(a, &cross, i);
            if (rmt::Abs(m_delta.DotProduct(cross)) > m_tolerance + (ra + rb)) {
                return true;
            }
        }
    }
    return false;
}

// 0x80125C8C
// NONMATCHING: fneg order, Normalize load order and Abs slot offsets (98.7% under 1.2.5n)
bool PhCollDetectSub::fn_80125C8C(rmt::Vector* pointA, rmt::Vector* dirA, rmt::Vector* pointB,
                                  rmt::Vector* dirB, rmt::Vector* axis, float extentA,
                                  float extentB, float length, float separation, PhCollEl* elA,
                                  PhCollEl* elB) {
    rmt::Vector w;
    rmt::Vector c;

    w.Sub(*pointB, *pointA);
    w.x += m_delta.x;
    w.y += m_delta.y;
    w.z += m_delta.z;
    fn_801A3E64(&c, &w, axis);
    length = 1.0f / (length * length);
    float ta = length * (extentA * c.DotProduct(*dirA));
    if (rmt::Abs(ta) <= 1.0f) {
        float tb = length * (extentB * c.DotProduct(*dirB));
        if (rmt::Abs(tb) <= 1.0f) {
            if (elA != 0 && elB != 0) {
                pointA->x += elA->m_position.x;
                pointA->y += elA->m_position.y;
                pointA->z += elA->m_position.z;
                pointB->x += elB->m_position.x;
                pointB->y += elB->m_position.y;
                pointB->z += elB->m_position.z;
                float sa = -tb * extentA;
                float sb = -ta * extentB;
                pointA->x += dirA->x * sa;
                pointA->y += dirA->y * sa;
                pointA->z += dirA->z * sa;
                pointB->x += dirB->x * sb;
                pointB->y += dirB->y * sb;
                pointB->z += dirB->z * sb;
                w.Sub(*pointA, *pointB);
                float depth = Normalize(w) * Sign(separation);
                static float s_scale = 50.0f;
                if (rmt::Abs(depth) > m_tolerance * s_scale) {
                    return false;
                }
                if (separation < 0.0f) {
                    w.Scale(-1.0f);
                }
                fn_80127E44(elA, pointA, elB, pointB, &w, depth);
            }
            return true;
        }
    }
    return false;
}

// 0x80126074
// NONMATCHING: stack-slot / scheduling differences (98.5% under 1.2.5n)
bool PhCollDetectSub::fn_80126074(PhOBBox* box, rmt::Vector* point, float* depth, bool push,
                                  float radius) {
    float proj[3];
    float sep[3];
    int order[3];

    float limit = radius + m_tolerance;
    rmt::Vector d = *point - box->m_position;
    for (int k = 0; k < 3; k++) {
        proj[k] = d.DotProduct(box->m_axis[k]);
        sep[k] = rmt::Abs(proj[k]) - radius - box->m_extent[k];
    }
    fn_801264C0(sep[0], sep[1], sep[2], order);
    float m = Min(radius, box->m_extent[order[0]]);
    if (sep[order[0]] < m_tolerance && sep[order[0]] < -m) {
        if (push) {
            float t = (radius + sep[order[0]]) * -Sign(proj[order[0]]);
            point->x += box->m_axis[order[0]].x * t;
            point->y += box->m_axis[order[0]].y * t;
            point->z += box->m_axis[order[0]].z * t;
        }
        return true;
    }
    for (int j = 0; j < 3; j++) {
        int k = order[j];
        *depth = sep[k];
        m = Min(radius, box->m_extent[k]);
        if (*depth < m_tolerance && *depth > -m) {
            int k1 = NextAxis(k);
            float e1 = Max(0.0f, rmt::Abs(proj[k1]) - box->m_extent[k1]);
            if (e1 <= limit) {
                int k2 = NextAxis(k1);
                float e2 = Max(0.0f, rmt::Abs(proj[k2]) - box->m_extent[k2]);
                if (e2 <= limit) {
                    if (e1 > 0.0f || e2 > 0.0f) {
                        float a = *depth + radius;
                        *depth = sqrtf(a * a + e1 * e1 + e2 * e2) - radius;
                    }
                    if (*depth < m_tolerance) {
                        if (push) {
                            float t = (radius + sep[k]) * -Sign(proj[k]);
                            point->x += box->m_axis[k].x * t;
                            point->y += box->m_axis[k].y * t;
                            point->z += box->m_axis[k].z * t;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// 0x801264C0
// NONMATCHING: branch layout of the compare chain (96.0%)
void PhCollDetectSub::fn_801264C0(float a, float b, float c, int* order) {
    if (a == b && a == c) {
        order[0] = 0;
        order[1] = 1;
        order[2] = 2;
        return;
    }
    order[0] = IsMax(a, b, c) ? 0 : (IsMax(b, c, a) ? 1 : 2);
    order[2] = IsMin(a, b, c) ? 0 : (IsMin(b, c, a) ? 1 : 2);
    order[1] = IsNeither(order[0], order[2], 0) ? 0 : (IsNeither(order[0], order[2], 1) ? 1 : 2);
}

// 0x80126614
// NONMATCHING: target hoists cyl->m_radius and three copies of 0.0f into FPRs (3 more saved FPRs) and has an unused 12-byte slot (94.6% under 1.2.5n)
void PhCollDetectSub::fn_80126614(PhOBBox* box, PhCyl* cyl) {
    rmt::Vector corner;
    rmt::Vector point;
    bool found = false;

    for (int i = 0; i < 4; i++) {
        fn_8012A7B0(box, &corner, i);
        float d = corner.DotProduct(m_delta);
        if (rmt::Abs(d) > 1e-6f) {
            if (d > 0.0f) {
                corner.Scale(-1.0f);
            }
            float qx = m_delta.x + corner.x;
            float qy = m_delta.y + corner.y;
            float qz = m_delta.z + corner.z;
            float h = qx * cyl->m_axis.x + qy * cyl->m_axis.y + qz * cyl->m_axis.z;
            float over = rmt::Abs(h) - cyl->m_halfLength;
            if (over - cyl->m_radius <= m_tolerance) {
                float t = -h;
                m_normal.x = cyl->m_axis.x * t;
                m_normal.y = cyl->m_axis.y * t;
                m_normal.z = cyl->m_axis.z * t;
                m_normal.x += qx;
                m_normal.y += qy;
                m_normal.z += qz;
                float depth = m_normal.Magnitude() - cyl->m_radius;
                if (depth <= m_tolerance) {
                    if (rmt::Abs(h) >= cyl->m_halfLength) {
                        t = cyl->m_halfLength * -Sign(h);
                        m_normal.x = cyl->m_axis.x * t;
                        m_normal.y = cyl->m_axis.y * t;
                        m_normal.z = cyl->m_axis.z * t;
                        m_normal.x += qx;
                        m_normal.y += qy;
                        m_normal.z += qz;
                        depth = Normalize(m_normal) - cyl->m_radius;
                        if (depth <= m_tolerance) {
                            found = true;
                            corner.x += box->m_position.x;
                            corner.y += box->m_position.y;
                            corner.z += box->m_position.z;
                            point.x = m_normal.x * depth;
                            point.y = m_normal.y * depth;
                            point.z = m_normal.z * depth;
                            point.x += corner.x;
                            point.y += corner.y;
                            point.z += corner.z;
                        }
                    } else {
                        corner.x += box->m_position.x;
                        corner.y += box->m_position.y;
                        corner.z += box->m_position.z;
                        if (depth != -cyl->m_radius) {
                            found = true;
                            m_normal.Scale(-1.0f / (depth + cyl->m_radius));
                            point.x = m_normal.x * depth;
                            point.y = m_normal.y * depth;
                            point.z = m_normal.z * depth;
                            point.x += corner.x;
                            point.y += corner.y;
                            point.z += corner.z;
                            if (over > 0.0f) {
                                ScaleAdd(point, point, over * -Sign(h), cyl->m_axis);
                                m_normal.Sub(corner, point);
                                depth = Normalize(m_normal);
                            } else {
                                m_normal.Scale(-1.0f);
                            }
                        }
                    }
                    if (found) {
                        fn_80127E44(box, &corner, cyl, &point, &m_normal, depth);
                        found = false;
                    }
                }
            }
        }
    }
}

// 0x80126C14
// NONMATCHING: register allocation (97.7% under 1.2.5n)
void PhCollDetectSub::fn_80126C14(PhOBBox* box, PhCyl* cyl) {
    rmt::Vector cross;
    rmt::Vector edge;

    m_delta.Sub(cyl->m_position, box->m_position);
    for (int i = 0; i < 3; i++) {
        fn_801A3E64(&cross, &box->m_axis[i], &cyl->m_axis);
        cross.Scale(box->m_extent[i] * cyl->m_halfLength);
        float len = cross.MagnitudeSqr();
        if (len > 1e-6f) {
            float d = m_delta.DotProduct(cross);
            if (rmt::Abs(d) > 1e-6f) {
                len = PhSqrt(len);
                float inv = 1.0f / len;
                float dist = d * inv;
                for (int k = 0; k < 2; k++) {
                    fn_8012A874(box, &edge, i, k);
                    float pa = inv * edge.DotProduct(cross);
                    float sep = rmt::Abs(dist) - (cyl->m_radius + rmt::Abs(pa));
                    float m = Max(rmt::Abs(pa), cyl->m_radius);
                    if (rmt::Abs(pa) > 1e-6f && sep < m_tolerance && sep > -m) {
                        if (dist * pa < 0.0f) {
                            edge.Scale(-1.0f);
                        }
                        float t;
                        if (dist > 0.0f) {
                            t = -cyl->m_radius * inv;
                        } else {
                            t = cyl->m_radius * inv;
                        }
                        rmt::Vector p = cross * t;
                        fn_80125C8C(&edge, &box->m_axis[i], &p, &cyl->m_axis, &cross,
                                    box->m_extent[i], cyl->m_halfLength, len, sep, box, cyl);
                    }
                }
            }
        }
    }
}

// 0x80126F84
// NONMATCHING: stack-slot layout only: p sits 4 bytes higher in target (99.8% under 1.2.5n)
bool PhCollDetectSub::fn_80126F84(PhOBBox* box, PhCyl* cyl) {
    rmt::Vector p;
    float depth;
    float h;
    rmt::Vector cross;
    int i;

    h = cyl->m_halfLength;
    p.x = cyl->m_axis.x * h;
    p.y = cyl->m_axis.y * h;
    p.z = cyl->m_axis.z * h;
    p.x += cyl->m_position.x;
    p.y += cyl->m_position.y;
    p.z += cyl->m_position.z;
    if (fn_80126074(box, &p, &depth, false, cyl->m_radius)) {
        return false;
    }
    h = -cyl->m_halfLength;
    p.x = cyl->m_axis.x * h;
    p.y = cyl->m_axis.y * h;
    p.z = cyl->m_axis.z * h;
    p.x += cyl->m_position.x;
    p.y += cyl->m_position.y;
    p.z += cyl->m_position.z;
    if (fn_80126074(box, &p, &depth, false, cyl->m_radius)) {
        return false;
    }
    float r = fn_8012A5B8(box, &cyl->m_axis);
    float d = m_delta.DotProduct(cyl->m_axis);
    r = cyl->m_halfLength + r;
    if (rmt::Abs(d) > m_tolerance + r) {
        return true;
    }
    for (i = 0; i < 3; i++) {
        float c = rmt::Abs(box->m_axis[i].DotProduct(cyl->m_axis));
        float s = rmt::Sqrt(1.0f - c * c);
        d = m_delta.DotProduct(box->m_axis[i]);
        r = box->m_extent[i] + (c * cyl->m_halfLength + cyl->m_radius * s);
        if (rmt::Abs(d) > m_tolerance + r) {
            return true;
        }
    }
    for (i = 0; i < 3; i++) {
        fn_801A3E64(&cross, &box->m_axis[i], &cyl->m_axis);
        if (m_tolerance > 0.0f) {
            fn_801A3EA0(&cross);
        }
        float rb = fn_8012A6A4(box, &cross, i);
        d = m_delta.DotProduct(cross);
        r = cyl->m_radius + rb;
        if (rmt::Abs(d) > m_tolerance + r) {
            return true;
        }
    }
    return false;
}

// 0x801272D0
// NONMATCHING: only .sdata2 constant label names differ (100% code under 1.2.5n)
void PhCollDetectSub::fn_801272D0(PhOBBox* box, PhCollEl* sphere, rmt::Vector* centre,
                                  float radius) {
    rmt::Vector p(*centre);
    float depth;

    if (fn_80126074(box, &p, &depth, true, radius)) {
        rmt::Vector n;
        n.Sub(p, *centre);
        float len = Normalize(n);
        depth = len - radius;
        rmt::Vector q;
        ScaleAdd(q, *centre, radius, n);
        fn_80127E10(m_data->fn_8012830C(box, &p, sphere, &q, &n, depth));
    }
}

// 0x80127468
// NONMATCHING: stack-slot layout only: Abs temps 4 bytes lower, frame 8 bytes larger in target (99.8% under 1.2.5n)
bool PhCollDetectSub::fn_80127468(PhCyl* a, PhCyl* b) {
    rmt::Vector cross;

    if (fn_801276CC(a, b, true, false)) {
        return false;
    }
    if (fn_801276CC(b, a, false, false)) {
        return false;
    }
    float c = rmt::Abs(a->m_axis.DotProduct(b->m_axis));
    float s = sqrtf(1.0f - c * c);
    float d = m_delta.DotProduct(a->m_axis);
    float r = a->m_halfLength + (c * b->m_halfLength + s * b->m_radius);
    if (rmt::Abs(d) > m_tolerance + r) {
        return true;
    }
    d = m_delta.DotProduct(b->m_axis);
    r = b->m_halfLength + (c * a->m_halfLength + s * a->m_radius);
    if (rmt::Abs(d) > m_tolerance + r) {
        return true;
    }
    fn_801A3E64(&cross, &a->m_axis, &b->m_axis);
    float len = cross.Magnitude();
    d = m_delta.DotProduct(cross);
    r = a->m_radius + b->m_radius;
    if (rmt::Abs(d) > len * (m_tolerance + r)) {
        return true;
    }
    return false;
}

// 0x801276CC
bool PhCollDetectSub::fn_801276CC(PhCyl* a, PhCyl* b, bool flag, bool add) {
    rmt::Vector point1;
    rmt::Vector point0;
    rmt::Vector* p0;
    rmt::Vector* p1;
    rmt::Vector end;
    float distSq;
    bool found = false;

    if (add) {
        p0 = &point0;
        p1 = &point1;
    } else {
        p1 = 0;
        p0 = 0;
    }
    ScaleAdd(end, b->m_position, b->m_halfLength, b->m_axis);
    m_delta.Sub(a->m_position, end);
    distSq = m_delta.MagnitudeSqr();
    if (fn_8012793C(a, &end, &m_normal, &distSq, p0, p1, flag, b->m_radius)) {
        found = true;
        if (add) {
            fn_80127E10(m_data->fn_8012830C(a, &point0, b, &point1, &m_normal, distSq));
        } else {
            return true;
        }
    }
    ScaleAdd(end, b->m_position, -b->m_halfLength, b->m_axis);
    m_delta.Sub(a->m_position, end);
    distSq = m_delta.MagnitudeSqr();
    if (fn_8012793C(a, &end, &m_normal, &distSq, p0, p1, flag, b->m_radius)) {
        found = true;
        if (add) {
            fn_80127E10(m_data->fn_8012830C(a, &point0, b, &point1, &m_normal, distSq));
        } else {
            return true;
        }
    }
    return found;
}

// 0x8012793C
// NONMATCHING: frame 8 bytes larger in target, cyl->m_radius cached early, *normal Normalize loads x,y,z (93.4% under 1.2.5n)
bool PhCollDetectSub::fn_8012793C(PhCyl* cyl, rmt::Vector* centre, rmt::Vector* normal,
                                  float* depth, rmt::Vector* point0, rmt::Vector* point1,
                                  bool flag, float radius) {
    bool result = false;
    float h = m_delta.DotProduct(cyl->m_axis);
    float r = *depth - h * h;
    if (rmt::Abs(h) < m_tolerance + (cyl->m_halfLength + radius) + cyl->m_radius &&
        r < (m_tolerance + (cyl->m_radius + radius)) * (m_tolerance + (cyl->m_radius + radius))) {
        if (point0 == 0 || point1 == 0) {
            return true;
        }
        r = PhSqrt(r);
        if (!cyl->m_unk54 && rmt::Abs(h) >= cyl->m_halfLength) {
            if (!flag) {
                return false;
            }
            float t = -cyl->m_halfLength * Sign(h);
            ScaleAdd(*point0, cyl->m_position, t, cyl->m_axis);
            normal->Sub(*point0, *centre);
            *depth = Normalize(*normal) - cyl->m_radius - radius;
            if (*depth < m_tolerance) {
                result = true;
                ScaleAdd(*point0, *point0, -cyl->m_radius, *normal);
                ScaleAdd(*point1, *point0, -*depth, *normal);
            }
        } else if (r > 1e-6f) {
            float s = -h;
            float ax = cyl->m_axis.x * s;
            float ay = cyl->m_axis.y * s;
            float az = cyl->m_axis.z * s;
            float d = r - cyl->m_radius - radius;
            normal->x = m_delta.x + ax;
            normal->y = m_delta.y + ay;
            normal->z = m_delta.z + az;
            *depth = d;
            normal->Scale(1.0f / r);
            if (rmt::Abs(h) > cyl->m_halfLength) {
                float scale = cyl->m_halfLength / rmt::Abs(h);
                ax *= scale;
                ay *= scale;
                az *= scale;
            }
            float m = -cyl->m_radius;
            point0->x = ax + normal->x * m;
            point0->y = ay + normal->y * m;
            point0->z = az + normal->z * m;
            *point0 += cyl->m_position;
            if (rmt::Abs(h) <= cyl->m_halfLength) {
                result = true;
                ScaleAdd(*point1, *centre, radius, *normal);
            }
        }
    }
    return result;
}

// 0x80127E10
void PhCollDetectSub::fn_80127E10(PhContact* contact) {
    m_contactCount++;
    fn_8013F9B4(&m_data->m_list4, contact);
}

// 0x80127E44
void PhCollDetectSub::fn_80127E44(PhCollEl* el0, rmt::Vector* point0, PhCollEl* el1,
                                  rmt::Vector* point1, rmt::Vector* normal, float depth) {
    if (s_allContacts) {
        fn_80127E10(m_data->fn_8012830C(el0, point0, el1, point1, normal, depth));
    } else if (m_contact == 0) {
        m_contact = m_data->fn_8012830C(el0, point0, el1, point1, normal, depth);
    } else if (rmt::Abs(m_contact->m_normal.DotProduct(*normal)) < 0.7f) {
        if (m_contact->m_depth < depth) {
            fn_8012257C(m_contact, el0, point0, el1, point1, normal, depth);
        }
    } else {
        fn_80127E10(m_data->fn_8012830C(el0, point0, el1, point1, normal, depth));
    }
}

PhCollisionList* PhCollData::s_freeContacts;

// 0x80127F44
PhCollData::PhCollData() : m_list4(2), m_list18(2) {}

// @rename 0x80127FC8 __dt__15PhCollisionListFv

// 0x8012802C
// NONMATCHING: frame 0x60 vs 0x70 (code otherwise identical; accessor inlines change the frame)
PhCollData::~PhCollData() {
    if (m_list18.GetCount() > 0) {
        for (int i = 0; i < m_list18.GetCount(); i++) {
            delete m_list18.Get(i);
        }
        m_list18.Clear();
    }
    if (m_list4.GetCount() > 0) {
        for (int i = 0; i < m_list4.GetCount(); i++) {
            delete m_list4.Get(i);
        }
        m_list4.Clear();
    }
    if (s_freeContacts != 0 && s_freeContacts->GetCount() > 0) {
        for (int i = 0; i < s_freeContacts->GetCount(); i++) {
            delete s_freeContacts->Get(i);
        }
        s_freeContacts->Clear();
        delete s_freeContacts;
        s_freeContacts = 0;
    }
}

// 0x80128240
void PhCollData::fn_80128240() {
    fn_8013FB98(&m_list18, &m_list4);
    fn_8013FAC4(&m_list4);
}

// 0x8012827C
void PhCollData::fn_8012827C() {
    if (m_list18.m_count > 0) {
        fn_8013FB98(s_freeContacts, &m_list18);
        fn_8013FAC4(&m_list18);
    }
}

// 0x801282C4
void PhCollData::fn_801282C4() {
    if (m_list4.m_count > 0) {
        fn_8013FB98(s_freeContacts, &m_list4);
        fn_8013FAC4(&m_list4);
    }
}

// 0x8012830C
// NONMATCHING: frame 0x48 vs 0x78 (code otherwise identical)
PhContact* PhCollData::fn_8012830C(PhCollEl* el0, rmt::Vector* point0, PhCollEl* el1,
                                   rmt::Vector* point1, rmt::Vector* normal, float depth) {
    PhContact* contact;
    if (s_freeContacts == 0) {
        s_freeContacts = new PhCollisionList(10);
    }
    if (s_freeContacts->m_count > 0) {
        int last = s_freeContacts->m_count - 1;
        contact = (PhContact*)s_freeContacts->m_items[last];
        fn_8013FAD0(s_freeContacts, last);
        fn_8012257C(contact, el0, point0, el1, point1, normal, depth);
    } else {
        contact = new PhContact(el0, point0, el1, point1, normal, depth);
    }
    return contact;
}

// (merged from game/PhCollData.cpp)
// @rename 0x8012802C __dt__10PhCollDataFv
// @rename 0x80128240 fn_80128240__10PhCollDataFv
// @rename 0x8012827C fn_8012827C__10PhCollDataFv
// @rename 0x801282C4 fn_801282C4__10PhCollDataFv
// @rename 0x8012830C fn_8012830C__10PhCollDataFP8PhCollElPQ23rmt6VectorP8PhCollElPQ23rmt6VectorPQ23rmt6Vectorf
// @rename 0x8013BE34 __dt__8PhSymMatFv
// @rename 0x8013F83C __ct__9VoidPListFi
// @rename 0x8013F894 __dt__9VoidPListFv
// @data 0x802A9854 s_freeContacts__10PhCollData
