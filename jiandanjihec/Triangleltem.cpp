#include "TriangleItem.h"
#include <cstdlib>
#include <cmath>
using namespace std;

TriangleItem::TriangleItem() : Shape(), m_a(0.0), m_b(0.0), m_c(0.0)
{
}

TriangleItem::~TriangleItem()
{
}

void TriangleItem::randomGenerate()
{
    // 随机生成三边，直到能构成三角形为止（保证题目合法）
    do
    {
        m_a = rand() % 15 + 1;
        m_b = rand() % 15 + 1;
        m_c = rand() % 15 + 1;
    } while (!isTriangle());

    m_area = calArea();
    m_perimeter = calPerimeter();
}

double TriangleItem::calArea() const
{
    if (!isTriangle())
        return 0.0;
    // 海伦公式：S = 根号(p(p-a)(p-b)(p-c))，p = 半周长
    double p = calPerimeter() / 2.0;
    return sqrt(p * (p - m_a) * (p - m_b) * (p - m_c));
}

double TriangleItem::calPerimeter() const
{
    if (!isTriangle())
        return 0.0;
    return m_a + m_b + m_c;
}

void TriangleItem::printInfo() const
{
    cout << "【三角形】三边长 = " << m_a << "、" << m_b << "、" << m_c << endl;
    cout << "请你计算这个三角形的面积和周长：" << endl;
}

const char* TriangleItem::getTypeName() const
{
    return "三角形";
}

bool TriangleItem::isTriangle() const
{
    if (m_a <= 0 || m_b <= 0 || m_c <= 0)
        return false;
    return (m_a + m_b > m_c) && (m_a + m_c > m_b) && (m_b + m_c > m_a);
}

bool TriangleItem::isRightTriangle() const
{
    if (!isTriangle())
        return false;
    double a2 = m_a * m_a;
    double b2 = m_b * m_b;
    double c2 = m_c * m_c;
    return (a2 + b2 == c2) || (a2 + c2 == b2) || (b2 + c2 == a2);
}

double TriangleItem::getA() const
{
    return m_a;
}
double TriangleItem::getB() const
{
    return m_b;
}
double TriangleItem::getC() const
{
    return m_c;
}
