#pragma once
#include "Shape.h"

// 梯形子类（公有继承 Shape，按等腰梯形简化处理）
class TrapezoidItem : public Shape
{
private:
    double m_top;      // 上底
    double m_bottom;   // 下底
    double m_height;   // 高

public:
    TrapezoidItem();
    virtual ~TrapezoidItem();

    // 实现基类纯虚函数（多态）
    void randomGenerate();              // 随机生成上底、下底、高
    double calArea() const;             // 面积 = (上底+下底) x 高 / 2
    double calPerimeter() const;        // 等腰梯形周长 = 上底+下底+2x腰长
    void printInfo() const;
    const char* getTypeName() const;

    // 子类特有接口
    double getTop() const;
    double getBottom() const;
    double getHeight() const;
};
