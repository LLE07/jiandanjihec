#pragma once
#include "Shape.h"

// 三角形子类（公有继承 Shape）
class TriangleItem : public Shape
{
private:
    double m_a;   // 三边长
    double m_b;
    double m_c;

public:
    TriangleItem();
    virtual ~TriangleItem();

    // 实现基类纯虚函数（多态）
    void randomGenerate();              // 随机生成能构成三角形的三边
    double calArea() const;             // 海伦公式计算面积
    double calPerimeter() const;        // 周长 = a + b + c
    void printInfo() const;
    const char* getTypeName() const;

    // 子类特有功能
    bool isTriangle() const;            // 三边能否构成三角形
    bool isRightTriangle() const;       // 是否直角三角形

    double getA() const;
    double getB() const;
    double getC() const;
};
