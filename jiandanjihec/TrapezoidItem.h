#pragma once
#include "Shape.h"

// 梯形子类
class TrapezoidItem : public Shape
{
private:
    double m_top;      
    double m_bottom;   
    double m_height;   

public:
    TrapezoidItem();
    virtual ~TrapezoidItem();

    void randomGenerate();              // 随机生成上底、下底、高
    double calArea() const;             
    double calPerimeter() const;        
    void printInfo() const;
    const char* getTypeName() const;

    // 文件存取
    void save(ofstream& out) const;
    void load(istream& in);

    // 子类特有接口
    double getTop() const;
    double getBottom() const;
    double getHeight() const;
};
