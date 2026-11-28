#include "QuestionBank.h"
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include "SquareItem.h"
#include "RectangleItem.h"
#include "CircleItem.h"
#include "TriangleItem.h"
#include "TrapezoidItem.h"
using namespace std;

QuestionBank::QuestionBank()
{
    strcpy_s(m_bankName, 50, "简单几何图形题库");
    m_questionCount = 0;
    m_userScore = 0;
    m_totalScore = 0;
    m_correctAreaCount = 0;
    m_correctPeriCount = 0;
    for (int i = 0; i < 100; ++i)
        m_shapes[i] = NULL;
}

// 析构函数：释放所有 new 出来的图形对象（体现 new / delete 配对使用）
QuestionBank::~QuestionBank()
{
    for (int i = 0; i < m_questionCount; ++i)
    {
        delete m_shapes[i];   // 用基类指针 delete 派生类对象，虚析构保证正确释放
        m_shapes[i] = NULL;
    }
}

void QuestionBank::setBankName(const char* name)
{
    strcpy_s(m_bankName, 50, name);
}
const char* QuestionBank::getBankName() const
{
    return m_bankName;
}

// 添加一道图形题（多态：基类指针接收任意子类对象）
bool QuestionBank::addQuestion(Shape* pShape)
{
    if (m_questionCount >= 100)
        return false;
    m_shapes[m_questionCount] = pShape;
    ++m_questionCount;
    m_totalScore += pShape->getScore();
    return true;
}

// 随机生成一道几何图形题（随机类型：正方形/长方形/圆形/三角形/梯形）
bool QuestionBank::addRandomQuestion(int id)
{
    int type = rand() % 5;   // 0~4
    Shape* pNew = NULL;
    switch (type)
    {
    case 0: pNew = new SquareItem(); break;
    case 1: pNew = new RectangleItem(); break;
    case 2: pNew = new CircleItem(); break;
    case 3: pNew = new TriangleItem(); break;
    case 4: pNew = new TrapezoidItem(); break;
    default: return false;
    }
    pNew->setId(id);
    pNew->randomGenerate();   // 多态：调用对应子类的随机生成
    return addQuestion(pNew);
}

// 作答并判分：每题满分10分（面积答对+5分，周长答对+5分），浮点容差 0.01
bool QuestionBank::answerQuestion(int id, double areaAns, double periAns)
{
    for (int i = 0; i < m_questionCount; ++i)
    {
        if (m_shapes[i]->getId() == id)
        {
            m_shapes[i]->setUserAns(areaAns, periAns);
            int got = 0;
            if (fabs(areaAns - m_shapes[i]->getCorrectArea()) < 0.01)
            {
                ++m_correctAreaCount;
                got += 5;
                cout << "面积回答正确！+5 分" << endl;
            }
            else
            {
                cout << "面积回答错误，正确答案是 " << m_shapes[i]->getCorrectArea() << endl;
            }
            if (fabs(periAns - m_shapes[i]->getCorrectPerimeter()) < 0.01)
            {
                ++m_correctPeriCount;
                got += 5;
                cout << "周长回答正确！+5 分" << endl;
            }
            else
            {
                cout << "周长回答错误，正确答案是 " << m_shapes[i]->getCorrectPerimeter() << endl;
            }
            cout << "本题得分：" << got << " 分" << endl;
            m_userScore += got;
            return true;
        }
    }
    cout << "没有找到编号为 " << id << " 的题目" << endl;
    return false;
}

// 回看所有题目（含正确答案、用户答案、对错判定）
void QuestionBank::showAllQuestions() const
{
    if (m_questionCount == 0)
    {
        cout << "还没有做任何题目哦！" << endl;
        return;
    }
    cout << "========== " << m_bankName << "（回看） ==========" << endl;
    for (int i = 0; i < m_questionCount; ++i)
    {
        cout << "第 " << (i + 1) << " 题：" << endl;
        m_shapes[i]->printInfo();   // 多态：打印对应图形的题目描述
        cout << "正确答案：面积 " << m_shapes[i]->getCorrectArea()
             << "，周长 " << m_shapes[i]->getCorrectPerimeter() << endl;
        cout << "你的答案：面积 " << m_shapes[i]->getUserArea()
             << "，周长 " << m_shapes[i]->getUserPerimeter() << endl;
        if (fabs(m_shapes[i]->getUserArea() - m_shapes[i]->getCorrectArea()) < 0.01
            && fabs(m_shapes[i]->getUserPerimeter() - m_shapes[i]->getCorrectPerimeter()) < 0.01)
            cout << "本题判定：全部正确" << endl;
        else
            cout << "本题判定：有错误" << endl;
        cout << "----------------------------------------" << endl;
    }
}

// 汇总成绩
void QuestionBank::showResult() const
{
    cout << "========== 成绩汇总 ==========" << endl;
    cout << "共练习题目：" << m_questionCount << " 题" << endl;
    cout << "满分：" << m_totalScore << " 分" << endl;
    cout << "你的得分：" << m_userScore << " 分" << endl;
    cout << "面积答对：" << m_correctAreaCount << " 题" << endl;
    cout << "周长答对：" << m_correctPeriCount << " 题" << endl;
    if (m_questionCount > 0)
    {
        double rate = (double)(m_correctAreaCount + m_correctPeriCount)
                      / (m_questionCount * 2) * 100;
        cout << "正确率：" << rate << "%" << endl;
    }
}

// 打印第 index 题的题目描述（做题时使用，不含答案）
void QuestionBank::showQuestionAt(int index) const
{
    if (index < 0 || index >= m_questionCount)
        return;
    m_shapes[index]->printInfo();
}

// 获取第 index 题的编号
int QuestionBank::getQuestionIdAt(int index) const
{
    if (index < 0 || index >= m_questionCount)
        return -1;
    return m_shapes[index]->getId();
}

int QuestionBank::getQuestionCount() const
{
    return m_questionCount;
}
int QuestionBank::getUserScore() const
{
    return m_userScore;
}
int QuestionBank::getTotalScore() const
{
    return m_totalScore;
}
