#include "Shape.h"

Shape::Shape()
{
    m_id = 0;
    m_score = 10;          // 默认每题 10 分
    m_area = 0.0;
    m_perimeter = 0.0;
    m_userArea = 0.0;
    m_userPerimeter = 0.0;
}

Shape::~Shape()
{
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
