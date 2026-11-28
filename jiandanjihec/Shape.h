#pragma once
#include <iostream>
using namespace std;

class Shape
{
protected:
    int m_id;               // 题目编号
    int m_score;            // 本题分值（每题满分10分：面积5分 + 周长5分）
    double m_area;          // 正确答案：面积
    double m_perimeter;     // 正确答案：周长
    double m_userArea;      // 用户输入的面积
    double m_userPerimeter; // 用户输入的周长

public:
    Shape();
    virtual ~Shape();       // 虚析构函数

    // 纯虚函数
    virtual void randomGenerate() = 0;          // 随机生成图形参数
    virtual double calArea() const = 0;         // 计算面积
    virtual double calPerimeter() const = 0;    // 计算周长
    virtual void printInfo() const = 0;         // 打印题目描述
    virtual const char* getTypeName() const = 0;// 图形类型名称

    // 公共接口
    void setId(int id);
    int getId() const;
    void setScore(int score);
    int getScore() const;
    double getCorrectArea() const;
    double getCorrectPerimeter() const;
    void setUserAns(double area, double perimeter);
    double getUserArea() const;
    double getUserPerimeter() const;
};
