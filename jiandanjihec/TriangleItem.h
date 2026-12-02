#pragma once
#include "Shape.h"

// 三角形子类
class TriangleItem : public Shape
{
private:
    double m_a;   
    double m_b;
    double m_c;

public:
    TriangleItem();
    virtual ~TriangleItem();

    void randomGenerate();              // 随机生成能构成三角形的三边
    double calArea() const;            
    double calPerimeter() const;        
    void printInfo() const;
    const char* getTypeName() const;

    // 文件存取
    void save(ofstream& out) const;
    void load(istream& in);

    // 子类特有功能
    bool isTriangle() const;            
    bool isRightTriangle() const;       

    double getA() const;
    double getB() const;
    double getC() const;
};
