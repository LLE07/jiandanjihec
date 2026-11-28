#pragma once
#include "Shape.h"
class QuestionBank
{
private:
    char m_bankName[50];      // 题库名称
    Shape* m_shapes[100];     // 基类指针数组：可存放任意图形子类对象（new 动态创建）
    int m_questionCount;      // 题目总数
    int m_userScore;          // 用户实际得分
    int m_totalScore;         // 题库满分
    int m_correctAreaCount;   // 面积答对题数
    int m_correctPeriCount;   // 周长答对题数

public:
    QuestionBank();
    ~QuestionBank();          // 释放所有 new 出来的图形对象

    void setBankName(const char* name);
    const char* getBankName() const;

    bool addQuestion(Shape* pShape);          // 添加一道图形题
    bool addRandomQuestion(int id);           // 随机生成一道题
    bool answerQuestion(int id, double areaAns, double periAns); // 作答并判分
    void showAllQuestions() const;            // 回看所有题目（含正确答案与用户答案）
    void showResult() const;                  // 汇总成绩
    void showQuestionAt(int index) const;     // 打印第 index 题的题目描述（不含答案）
    int getQuestionIdAt(int index) const;     // 获取第 index 题的编号

    int getQuestionCount() const;
    int getUserScore() const;
    int getTotalScore() const;
};
