#include "SquareItem.h"
#include <cstdlib>
using namespace std;

SquareItem::SquareItem() : Shape(), m_side(0.0)
{
}

SquareItem::~SquareItem()
{
}

void SquareItem::randomGenerate()
{
    m_side = rand() % 20 + 1;       // 边长随机取 1-20
    m_area = calArea();             // 生成后立即算出正确答案
    m_perimeter = calPerimeter();
}

double SquareItem::calArea() const
{
    return m_side * m_side;
}

double SquareItem::calPerimeter() const
{
    return 4 * m_side;
}

void SquareItem::printInfo() const
{
    cout << "【正方形】边长 = " << m_side << endl;
    cout << "请你计算这个正方形的面积和周长：" << endl;
}

const char* SquareItem::getTypeName() const
{
    return "正方形";
}

double SquareItem::getSide() const
{
    return m_side;
}
