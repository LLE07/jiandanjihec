#include "RectangleItem.h"
#include <cstdlib>
using namespace std;

RectangleItem::RectangleItem() : Shape(), m_length(0.0), m_width(0.0)
{
}

RectangleItem::~RectangleItem()
{
}

void RectangleItem::randomGenerate()
{
    m_length = rand() % 20 + 1;     // 长 1-20
    m_width = rand() % 20 + 1;      // 宽 1-20
    m_area = calArea();
    m_perimeter = calPerimeter();
}

double RectangleItem::calArea() const
{
    return m_length * m_width;
}

double RectangleItem::calPerimeter() const
{
    return 2 * (m_length + m_width);
}

void RectangleItem::printInfo() const
{
    cout << "【长方形】长 = " << m_length << "，宽 = " << m_width << endl;
    cout << "请你计算这个长方形的面积和周长：" << endl;
}

const char* RectangleItem::getTypeName() const
{
    return "长方形";
}

double RectangleItem::getLength() const
{
    return m_length;
}
double RectangleItem::getWidth() const
{
    return m_width;
}
