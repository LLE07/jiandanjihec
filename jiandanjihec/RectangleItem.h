#pragma once
#include "Shape.h"

// 长方形子类
class RectangleItem : public Shape
{
private:
    double m_length;   
    double m_width;    

public:
    RectangleItem();
    virtual ~RectangleItem();

    void randomGenerate();              // 随机生成长、宽
    double calArea() const;             
    double calPerimeter() const;        
    void printInfo() const;
    const char* getTypeName() const;

    // 文件存取
    void save(ofstream& out) const;
    void load(istream& in);

    // 子类特有接口
    double getLength() const;
    double getWidth() const;
};
