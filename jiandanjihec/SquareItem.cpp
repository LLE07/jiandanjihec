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
    m_area = calArea();             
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

// 打印题目
void SquareItem::printInfo() const
{
    cout << endl;
    cout << "      +----------+" << endl;
    cout << "      |          |" << endl;
    cout << "      |          |" << endl;
    cout << "      |          |" << endl;
    cout << "      +----------+" << endl;
    cout << "【正方形】边长 = " << m_side << endl;
    cout << "请你算一算：这个正方形的面积是多少？周长是多少？" << endl;
}

const char* SquareItem::getTypeName() const
{
    return "正方形";
}

double SquareItem::getSide() const
{
    return m_side;
}

// 文件存取
void SquareItem::save(ofstream& out) const
{
    out << "SQUARE " << m_side << ' ';
    saveBase(out);
}

void SquareItem::load(istream& in)
{
    in >> m_side;      
    loadBase(in);      
}
