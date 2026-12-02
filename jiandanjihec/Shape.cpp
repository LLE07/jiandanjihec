#include "Shape.h"
#include <cmath>

Shape::Shape()
{
    m_id = 0;
    m_score = 10;
    m_area = 0.0;
    m_perimeter = 0.0;
    m_userArea = 0.0;
    m_userPerimeter = 0.0;
    m_answered = false;     // 新出的题还没做过
    m_areaRight = false;
    m_periRight = false;
    m_earned = 0;
    m_inWrongBook = false;
}

Shape::~Shape()
{
}
//比较运算符重载
bool Shape::operator>(const Shape& other) const
{
    return m_area > other.m_area + 0.01;
}

bool Shape::operator<(const Shape& other) const
{
    return m_area + 0.01 < other.m_area;
}

bool Shape::operator==(const Shape& other) const
{
    return fabs(m_area - other.m_area) < 0.01;
}

// 输出运算符重载
// getTypeName() 是纯虚函数，这里自动调用到“当前对象所属子类”的版本
ostream& operator<<(ostream& os, const Shape& s)
{
    os << "[" << s.getTypeName() << " #" << s.getId() << "] "
       << "面积 = " << s.getCorrectArea()
       << "，周长 = " << s.getCorrectPerimeter();
    return os;
}

void Shape::setId(int id)
{
    m_id = id;
}
int Shape::getId() const
{
    return m_id;
}

void Shape::setScore(int score)
{
    m_score = score;
}
int Shape::getScore() const
{
    return m_score;
}

double Shape::getCorrectArea() const
{
    return m_area;
}
double Shape::getCorrectPerimeter() const
{
    return m_perimeter;
}

void Shape::setUserAns(double area, double perimeter)
{
    m_userArea = area;
    m_userPerimeter = perimeter;
}
double Shape::getUserArea() const
{
    return m_userArea;
}
double Shape::getUserPerimeter() const
{
    return m_userPerimeter;
}

// 记录判分结果
void Shape::setJudge(bool areaRight, bool periRight, int earned)
{
    m_answered = true;        // 标记题已做
    m_areaRight = areaRight;
    m_periRight = periRight;
    m_earned = earned;
}

bool Shape::isAnswered() const
{
    return m_answered;
}
bool Shape::isAreaRight() const
{
    return m_areaRight;
}
bool Shape::isPeriRight() const
{
    return m_periRight;
}
int Shape::getEarned() const
{
    return m_earned;
}

// 错题集标记
void Shape::setInWrongBook(bool in) //写
{
    m_inWrongBook = in;
}

bool Shape::isInWrongBook() const   //读
{
    return m_inWrongBook;
}

// 文件存取
void Shape::saveBase(ofstream& out) const
{
    out << m_id << ' ' << m_score << ' '
        << m_area << ' ' << m_perimeter << ' '
        << m_userArea << ' ' << m_userPerimeter << ' '
        << m_answered << ' ' << m_areaRight << ' ' << m_periRight << ' '
        << m_earned << ' ' << m_inWrongBook << '\n';      
}

void Shape::loadBase(istream& in)
{
    in >> m_id >> m_score
       >> m_area >> m_perimeter
       >> m_userArea >> m_userPerimeter
       >> m_answered >> m_areaRight >> m_periRight
       >> m_earned;

    m_inWrongBook = false;
    in >> m_inWrongBook;
}
