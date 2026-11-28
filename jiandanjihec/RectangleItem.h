#pragma once
#include "Shape.h"

// 长方形子类（公有继承 Shape）
class RectangleItem : public Shape
{
private:
    double m_length;   // 长
    double m_width;    // 宽

public:
    RectangleItem();
    virtual ~RectangleItem();

    // 实现基类纯虚函数（多态）
    void randomGenerate();              // 随机生成长、宽(1~20)
    double calArea() const;             // 面积 = 长 x 宽
    double calPerimeter() const;        // 周长 = 2 x (长 + 宽)
    void printInfo() const;
    const char* getTypeName() const;

    // 子类特有接口
    double getLength() const;
    double getWidth() const;
};
