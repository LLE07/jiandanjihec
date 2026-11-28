#pragma once
#include "Shape.h"

// 正方形子类（公有继承 Shape）
class SquareItem : public Shape
{
private:
    double m_side;   // 边长

public:
    SquareItem();
    virtual ~SquareItem();

    // 实现基类纯虚函数（多态）
    void randomGenerate();              // 随机生成边长(1~20)
    double calArea() const;             // 面积 = 边长 x 边长
    double calPerimeter() const;        // 周长 = 4 x 边长
    void printInfo() const;             // 打印题目描述
    const char* getTypeName() const;

    // 子类特有接口
    double getSide() const;
};
