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
    m_bottom = m_top + rand() % 8 + 1;     // 下底比上底大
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
    // 按等腰梯形处理
    double halfDiff = (m_bottom - m_top) / 2.0;
    double leg = sqrt(halfDiff * halfDiff + m_height * m_height);
    return m_top + m_bottom + 2 * leg;
}

// 打印题目
void TrapezoidItem::printInfo() const
{
    cout << endl;
    cout << "            /--------\\" << endl;
    cout << "           /          \\" << endl;
    cout << "          /____________\\" << endl;
    cout << "【梯形】（等腰梯形）上底 = " << m_top << "，下底 = " << m_bottom
         << "，高 = " << m_height << endl;
    cout << "请你算一算：这个梯形的面积是多少？周长是多少？（两条腰一样长）" << endl;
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

// 文件存取
void TrapezoidItem::save(ofstream& out) const
{
    out << "TRAPEZOID " << m_top << ' ' << m_bottom << ' ' << m_height << ' ';
    saveBase(out);
}

void TrapezoidItem::load(istream& in)
{
    in >> m_top >> m_bottom >> m_height;   // 读回上底、下底、高
    loadBase(in);
}
