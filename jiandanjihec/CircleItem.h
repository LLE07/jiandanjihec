#pragma once
#include "Shape.h"

// 圆形子类（公有继承 Shape）
class CircleItem : public Shape
{
private:
    double m_radius;   // 半径

public:
    CircleItem();
    virtual ~CircleItem();

    // 实现基类纯虚函数（多态）
    void randomGenerate();              // 随机生成半径(1-10)
    double calArea() const;             // 面积 = 3.14 x 半径^2
    double calPerimeter() const;        // 周长 = 2 x 3.14 x 半径
    void printInfo() const;
    const char* getTypeName() const;

    // 子类特有接口
    double getRadius() const;
};
