#pragma once
#include <iostream>
#include <fstream>
using namespace std;

class Shape
{
protected:
    int    m_id;            
    int    m_score;         
    double m_area;          
    double m_perimeter;     
    double m_userArea;     
    double m_userPerimeter; 
    bool   m_answered;      // 这题做过没有
    bool   m_areaRight;     
    bool   m_periRight;     
    int    m_earned;        
    bool   m_inWrongBook;  

protected:
    void saveBase(ofstream& out) const;   // 往文件里写公共字段
    void loadBase(istream& in);           // 从文件里读回公共字段

public:
    Shape();
    virtual ~Shape();       
    virtual void randomGenerate() = 0;            
    virtual double calArea() const = 0;           
    virtual double calPerimeter() const = 0;      
    virtual void printInfo() const = 0;           // 打印题目描述
    virtual const char* getTypeName() const = 0;
    //比较运算符重载,面积
    bool operator>(const Shape& other) const;     
    bool operator<(const Shape& other) const;     
    bool operator==(const Shape& other) const;
    friend ostream& operator<<(ostream& os, const Shape& s); // 输出：支持 cout << 图形对象,`os` 是左操作数，`s` 是右操作数

    void   setId(int id);
    int    getId() const;
    void   setScore(int score);
    int    getScore() const;
    double getCorrectArea() const;       
    double getCorrectPerimeter() const; 
    void   setUserAns(double area, double perimeter); 
    double getUserArea() const;
    double getUserPerimeter() const;

    // 记录这道题的判分结果
    void setJudge(bool areaRight, bool periRight, int earned);
    bool isAnswered() const;      // 做过没有
    bool isAreaRight() const;     
    bool isPeriRight() const;     
    int  getEarned() const;       

    // 错题集标记
    void setInWrongBook(bool in);
    bool isInWrongBook() const;

    // 文件存取
    virtual void save(ofstream& out) const = 0;   
    virtual void load(istream& in) = 0;           
};
