#include "TrapezoidItem.h"
#include <cstdlib>
#include <cmath>
using namespace std;

TrapezoidItem::TrapezoidItem() : Shape(), m_top(0.0), m_bottom(0.0), m_height(0.0)
{
}

TrapezoidItem::~TrapezoidItem()
{
}

void TrapezoidItem::randomGenerate()
{
    m_top = rand() % 8 + 1;                // 上底 1~8
    m_bottom = m_top + rand() % 8 + 1;     // 下底比上底大（保证是合法梯形）
    m_height = rand() % 10 + 1;            // 高 1~10
    m_area = calArea();
    m_perimeter = calPerimeter();
}

double TrapezoidItem::calArea() const
{
    return (m_top + m_bottom) * m_height / 2.0;
}

double TrapezoidItem::calPerimeter() const
{
    // 按等腰梯形处理：腰长 = 根号( ((下底-上底)/2)^2 + 高^2 )
    double halfDiff = (m_bottom - m_top) / 2.0;
    double leg = sqrt(halfDiff * halfDiff + m_height * m_height);
    return m_top + m_bottom + 2 * leg;
}

void TrapezoidItem::printInfo() const
{
    cout << "【梯形】（等腰）上底 = " << m_top << "，下底 = " << m_bottom
         << "，高 = " << m_height << endl;
    cout << "请你计算这个梯形的面积和周长：" << endl;
}

const char* TrapezoidItem::getTypeName() const
{
    return "梯形";
}

double TrapezoidItem::getTop() const
{
    return m_top;
}
double TrapezoidItem::getBottom() const
{
    return m_bottom;
}
double TrapezoidItem::getHeight() const
{
    return m_height;
}
