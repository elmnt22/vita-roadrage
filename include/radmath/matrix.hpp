#ifndef RADMATH_MATRIX_HPP
#define RADMATH_MATRIX_HPP

// radmath rmt::Matrix: 4x4 row-major, rows 0-2 = orientation, row 3 = translation.
// Out-of-line code in game/pddiObject.cpp (0x801A1EEC-0x801A2E08, Mult 0x801A3D30 is
// paired-single asm); names are from behaviour. Matrix() is an inline user-declared ctor (weak
// copy at 0x80095094, TrafficManager).

#include "radmath/vector.hpp"

namespace rmt {

class Matrix {
public:
    Matrix() {}

    Vector& Row(int i) { return *(Vector*)m[i]; }
    const Vector& Row(int i) const { return *(const Vector*)m[i]; }

    void Identity();                                             // 0x801A1F58 (copy of a static identity)
    void IdentityTranslation();                                  // 0x801A1FE4 (row 3 xyz = 0)
    void IdentityProjection();                                   // 0x801A1FF8 (column 3 = 0,0,0,1)
    void FillRotateX(float angle);                               // 0x801A2014
    void FillRotateY(float angle);                               // 0x801A2094
    void FillRotateZ(float angle);                               // 0x801A2114
    void FillRotateXYZ(float x, float y, float z);               // 0x801A22A4 (Rx * Ry * Rz)
    void FillRotateYZX(float x, float y, float z);               // 0x801A23BC (Ry * Rz * Rx)
    void FillTranslate(const Vector& v);                         // 0x801A24CC
    void FillScale(float x, float y, float z);                   // 0x801A24E8
    void FillHeadingXZ(const Vector& heading);                   // 0x801A2514 (yaw from x/z)
    void FillHeadingXY(const Vector& heading);                   // 0x801A25BC (roll from x/y)
    void FillHeading(const Vector& heading, const Vector& up);   // 0x801A2664
    void Transpose();                                            // 0x801A2700
    void InvertOrtho();                                          // 0x801A2764
    void Invert();                                               // 0x801A2848
    void Transform(const Vector& in, Vector* out) const;         // 0x801A2CC0 (rotate + translate)
    void Rotate(const Vector& in, Vector* out) const;            // 0x801A2D70 (rotate only)
    Matrix& Mult(const Matrix& a, const Matrix& b);              // 0x801A3D30 (*this = a * b; returns *this)
    void Mult(const Matrix& b) {
        Matrix t;
        t.Mult(*this, b);
        *this = t;
    }

    float m[4][4];
};

} // namespace rmt

#endif
