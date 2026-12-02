#include "CircleItem.h"
#include <cstdlib>
using namespace std;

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
    cout << endl;
    cout << "          .-------." << endl;
    cout << "        /           \\" << endl;
    cout << "       |             |" << endl;
    cout << "       |             |" << endl;
    cout << "        \\           /" << endl;
    cout << "          '-------'" << endl;
    cout << "【圆形】半径 = " << m_radius << "（圆周率 π 取 3.14 来算）" << endl;
    cout << "请你算一算：这个圆形的面积是多少？周长是多少？" << endl;
}

const char* CircleItem::getTypeName() const
{
    return "圆形";
}

double CircleItem::getRadius() const
{
    return m_radius;
}

// 文件存取
void CircleItem::save(ofstream& out) const
{
    out << "CIRCLE " << m_radius << ' ';
    saveBase(out);
}

void CircleItem::load(istream& in)
{
    in >> m_radius;    // 读回半径
    loadBase(in);
}
