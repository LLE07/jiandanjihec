#pragma once
#include "Shape.h"

// 圆形子类
class CircleItem : public Shape
{
private:
    double m_radius;   // 半径

public:
    CircleItem();
    virtual ~CircleItem();

    void randomGenerate();              // 随机生成半径
    double calArea() const;             
    double calPerimeter() const;      
    void printInfo() const;
    const char* getTypeName() const;

    // 文件存取
    void save(ofstream& out) const;
    void load(istream& in);

    // 子类特有接口
    double getRadius() const;
};
