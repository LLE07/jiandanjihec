#pragma once
#include "Shape.h"

// 正方形子类
class SquareItem : public Shape
{
private:
    double m_side;   

public:
    SquareItem();
    virtual ~SquareItem();

    void randomGenerate();              // 随机生成边长
    double calArea() const;             
    double calPerimeter() const;        
    void printInfo() const;             
    const char* getTypeName() const;

    // 文件存取
    void save(ofstream& out) const;
    void load(istream& in);

    // 子类特有接口
    double getSide() const;
};
