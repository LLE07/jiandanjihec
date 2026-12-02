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

// 打印题目
void RectangleItem::printInfo() const
{
    cout << endl;
    cout << "   +------------------+" << endl;
    cout << "   |                  |" << endl;
    cout << "   |                  |" << endl;
    cout << "   +------------------+" << endl;
    cout << "【长方形】长 = " << m_length << "，宽 = " << m_width << endl;
    cout << "请你算一算：这个长方形的面积是多少？周长是多少？" << endl;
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

// 文件存取
void RectangleItem::save(ofstream& out) const
{
    out << "RECTANGLE " << m_length << ' ' << m_width << ' ';
    saveBase(out);
}

void RectangleItem::load(istream& in)
{
    in >> m_length >> m_width;   // 读回长和宽
    loadBase(in);
}
