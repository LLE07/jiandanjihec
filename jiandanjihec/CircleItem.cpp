#include "CircleItem.h"
#include <cstdlib>
using namespace std;

// 本实验统一取圆周率 = 3.14
const double PI = 3.14;

CircleItem::CircleItem() : Shape(), m_radius(0.0)
{
}

CircleItem::~CircleItem()
{
}

void CircleItem::randomGenerate()
{
    m_radius = rand() % 10 + 1;     // 半径 1~10
    m_area = calArea();
    m_perimeter = calPerimeter();
}

double CircleItem::calArea() const
{
    return PI * m_radius * m_radius;
}

double CircleItem::calPerimeter() const
{
    return 2 * PI * m_radius;
}

void CircleItem::printInfo() const
{
    cout << "【圆形】半径 = " << m_radius << "（圆周率取 3.14 计算）" << endl;
    cout << "请你计算这个圆形的面积和周长：" << endl;
}

const char* CircleItem::getTypeName() const
{
    return "圆形";
}

double CircleItem::getRadius() const
{
    return m_radius;
}
