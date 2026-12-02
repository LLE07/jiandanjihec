#include "QuestionBank.h"
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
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
}

QuestionBank::~QuestionBank()
{
    for (size_t i = 0; i < m_shapes.size(); ++i)
        delete m_shapes[i];     //释放题目对象本身
    m_shapes.clear();           //清空 vector 里的指针
}

void QuestionBank::setBankName(const char* name)
{
    strcpy_s(m_bankName, 50, name);
}
const char* QuestionBank::getBankName() const
{
    return m_bankName;
}

// 增加题目
bool QuestionBank::addQuestion(Shape* pShape)
{
    if (pShape == NULL)
        return false;
    m_shapes.push_back(pShape);   // push_back：尾部追加一个元素
    recalcStat();                 // 成绩统计重算
    return true;
}

bool QuestionBank::addRandomQuestion(int id)
{
    int type = rand() % 5;
    switch (type)
    {
    case 0: m_shapes.emplace_back(new SquareItem());    break;//emplace_back：在容器尾部添加一个元素
    case 1: m_shapes.emplace_back(new RectangleItem()); break;
    case 2: m_shapes.emplace_back(new CircleItem());    break;
    case 3: m_shapes.emplace_back(new TriangleItem());  break;
    case 4: m_shapes.emplace_back(new TrapezoidItem()); break;
    default: return false;
    }

    Shape* pNew = m_shapes.back();  
    pNew->setId(id);                 
    pNew->randomGenerate();          // 调用子类自己的随机生成

    recalcStat();                    // 重算满分等统计
    return true;
}

// 判完把结果写回题目对象
bool QuestionBank::answerQuestion(int id, double areaAns, double periAns)
{
    for (size_t i = 0; i < m_shapes.size(); ++i)
    {
        if (m_shapes[i]->getId() == id)
        {
            m_shapes[i]->setUserAns(areaAns, periAns);   // 保存学生答案

            bool areaRight = fabs(areaAns - m_shapes[i]->getCorrectArea()) < 0.01;
            bool periRight = fabs(periAns - m_shapes[i]->getCorrectPerimeter()) < 0.01;
            int got = (areaRight ? 5 : 0) + (periRight ? 5 : 0);

            if (areaRight)
                cout << "面积回答正确！+5 分" << endl;
            else
                cout << "面积回答错误，正确答案是 " << m_shapes[i]->getCorrectArea() << endl;

            if (periRight)
                cout << "周长回答正确！+5 分" << endl;
            else
                cout << "周长回答错误，正确答案是 " << m_shapes[i]->getCorrectPerimeter() << endl;

            cout << "本题得分：" << got << " 分" << endl;

            m_shapes[i]->setJudge(areaRight, periRight, got);  // 把判分结果存进题目
            recalcStat();                                     // 重算总分/正确率
            return true;
        }
    }
    cout << "没有找到编号为 " << id << " 的题目" << endl;
    return false;
}
bool QuestionBank::deleteQuestion(int id)
{
    for (vector<Shape*>::iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)//迭代器
    {
        if ((*it)->getId() == id)
        {
            delete *it;                
            m_shapes.erase(it);        // 从 vector 中移除这个指针
            recalcStat();              
            return true;
        }
    }
    return false;                      // 没找到该题号
}
bool QuestionBank::clearAllQuestions()
{
    if (m_shapes.empty())
        return false;
    for (size_t i = 0; i < m_shapes.size(); ++i)
        delete m_shapes[i];            
    m_shapes.clear();                 
    recalcStat();                     
    return true;
}

void QuestionBank::recalcStat()
{
    m_questionCount = (int)m_shapes.size();   // size()：容器里现有题数
    m_totalScore = 0;
    m_userScore = 0;
    m_correctAreaCount = 0;
    m_correctPeriCount = 0;

    for (size_t i = 0; i < m_shapes.size(); ++i)
    {
        m_totalScore += m_shapes[i]->getScore();      // 每题满分累加
        if (m_shapes[i]->isAnswered())               // 只统计做过的题
        {
            m_userScore += m_shapes[i]->getEarned();
            if (m_shapes[i]->isAreaRight())
                ++m_correctAreaCount;
            if (m_shapes[i]->isPeriRight())
                ++m_correctPeriCount;
        }
    }
}

void QuestionBank::showAllQuestions() const
{
    if (m_shapes.empty())
    {
        cout << "题库里还没有题目哦！" << endl;
        return;
    }
    cout << "========== " << m_bankName << "（回看） ==========" << endl;

    int order = 1;//题号显示
    for (vector<Shape*>::const_iterator it = m_shapes.begin(); it != m_shapes.end(); ++it, ++order)
    {
        cout << "第 " << order << " 题：" << endl;
        printQuestionDetail(order - 1);   // 下标从 0 开始
    }
}
// 单独抽出来，是因为“一次全看”和“逐题翻看”都要用它，避免写两遍
void QuestionBank::printQuestionDetail(int index) const
{
    if (index < 0 || index >= (int)m_shapes.size())
        return;

    const Shape* p = m_shapes[index];
    p->printInfo();      // 调子类打印函数

    cout << "正确答案：面积 " << p->getCorrectArea()
         << "，周长 " << p->getCorrectPerimeter() << endl;
    cout << "你的答案：面积 " << p->getUserArea()
         << "，周长 " << p->getUserPerimeter() << endl;

    if (!p->isAnswered())
        cout << "本题判定：还没作答" << endl;
    else if (p->isAreaRight() && p->isPeriRight())
        cout << "本题判定：全部正确 ★（得 " << p->getEarned() << " 分）" << endl;
    else if (p->isAreaRight() || p->isPeriRight())
        cout << "本题判定：对了一半（得 " << p->getEarned() << " 分）" << endl;
    else
        cout << "本题判定：有错误（得 " << p->getEarned() << " 分）" << endl;

    cout << "----------------------------------------" << endl;
}
void QuestionBank::reviewQuestions() const
{
    if (m_shapes.empty())
    {
        cout << "题库里还没有题目，请先开始练习。" << endl;
        return;
    }

    int index = 0;                     // 当前看到第几题（从 0 开始数）
    while (true)
    {
        cout << endl;
        cout << "========== 回看：第 " << (index + 1) << " / " << m_shapes.size()
             << " 题（题号 " << m_shapes[index]->getId() << "）==========" << endl;
        printQuestionDetail(index);

        cout << "【p 上一题 / n 下一题 / q 返回菜单】：";
        string cmd;
        if (!(cin >> cmd))            
            return;

        if (cmd == "p" || cmd == "P")
        {
            if (index > 0)
                --index;               // 往前翻一题
            else
                cout << "已经是第一题了。" << endl;
        }
        else if (cmd == "n" || cmd == "N")
        {
            if (index < (int)m_shapes.size() - 1)
                ++index;               // 往后翻一题
            else
                cout << "已经是最后一题了。" << endl;
        }
        else if (cmd == "q" || cmd == "Q")
        {
            return;                    // 回到菜单
        }
        else
        {
            cout << "只认识 p、n、q 三个字母，请重新输入。" << endl;
        }
    }
}

// 汇总成绩
void QuestionBank::showResult() const
{
    cout << "========== 成绩汇总 ==========" << endl;
    cout << "题库里现有题目：" << m_questionCount << " 题" << endl;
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
    if (m_userScore == m_totalScore && m_totalScore > 0)
        cout << "太棒了！全部答对，满分通关！" << endl;
}

// 打印第 index 题
void QuestionBank::showQuestionAt(int index) const
{
    if (index < 0 || index >= (int)m_shapes.size())
        return;
    m_shapes[index]->printInfo();
}

// 取第 index 题的编号
int QuestionBank::getQuestionIdAt(int index) const
{
    if (index < 0 || index >= (int)m_shapes.size())
        return -1;
    return m_shapes[index]->getId();
}

void QuestionBank::showRankByArea() const
{
    if (m_shapes.empty())
    {
        cout << "题库里还没有题目，请先开始练习。" << endl;
        return;
    }

    vector<Shape*> list = m_shapes;   // 复制指针，只复制地址不复制对象

    sort(list.begin(), list.end(),
        [](Shape* a, Shape* b) { return *a > *b; });   

    cout << "========== 题目面积排行榜（从大到小）==========" << endl;
    for (size_t i = 0; i < list.size(); ++i)
    {
        cout << "第 " << (i + 1) << " 名  " << *list[i] << endl;
    }
    cout << "（面积越大，这道题的图形就越大哦！）" << endl;
}

void QuestionBank::showIdList() const
{
    if (m_shapes.empty())
    {
        cout << "题库里还没有题目。" << endl;
        return;
    }
    cout << "题库里现有 " << m_shapes.size() << " 道题，题号分别是：";
    for (vector<Shape*>::const_iterator it = m_shapes.begin(); it != m_shapes.end(); ++it)
        cout << (*it)->getId() << " ";
    cout << endl;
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

// 保存题库到文件
bool QuestionBank::saveToFile(const char* filename) const
{
    ofstream out(filename);            // 默认以“写”方式打开
    if (!out)                          // 打开失败
    {
        cout << "保存失败：无法打开文件 " << filename << endl;
        return false;
    }

    out << m_shapes.size() << '\n';    
    for (size_t i = 0; i < m_shapes.size(); ++i)
        m_shapes[i]->save(out);

    out.close();       
    return true;
}

bool QuestionBank::loadFromFile(const char* filename)
{
    ifstream in(filename);             
    if (!in)
        return false;                  

    clearAllQuestions();               

    string line;
    while (getline(in, line))
    {
        istringstream lineStream(line);
        string type;
        if (!(lineStream >> type))     // 空行，或第一行的题目数量，跳过
            continue;

        Shape* p = NULL;
        if (type == "SQUARE")          p = new SquareItem();
        else if (type == "RECTANGLE")  p = new RectangleItem();
        else if (type == "CIRCLE")     p = new CircleItem();
        else if (type == "TRIANGLE")   p = new TriangleItem();
        else if (type == "TRAPEZOID")  p = new TrapezoidItem();

        if (p == NULL)                 // 类型名不认识，跳过这一行
            continue;

        p->load(lineStream);           // 让对象自己读参数和公共字段
        m_shapes.push_back(p);         // 放进容器
    }

    in.close();
    recalcStat();                   
    return true;
}

int QuestionBank::getMaxId() const
{
    int maxId = 0;
    for (size_t i = 0; i < m_shapes.size(); ++i)
    {
        if (m_shapes[i]->getId() > maxId)
            maxId = m_shapes[i]->getId();
    }
    return maxId;
}

// 错题集
// 按题号找下标，找不到返回 -1
static int findShapeIndex(const vector<Shape*>& shapes, int id)
{
    for (size_t i = 0; i < shapes.size(); ++i)
    {
        if (shapes[i]->getId() == id)
            return (int)i;
    }
    return -1;
}

bool QuestionBank::addToWrongBook(int id)
{
    int index = findShapeIndex(m_shapes, id);
    if (index < 0)
        return false;                  // 没有这道题
    m_shapes[index]->setInWrongBook(true);
    return true;
}

bool QuestionBank::removeFromWrongBook(int id)
{
    int index = findShapeIndex(m_shapes, id);
    if (index < 0)
        return false;
    m_shapes[index]->setInWrongBook(false);
    return true;
}

int QuestionBank::getWrongCount() const
{
    int count = 0;
    for (size_t i = 0; i < m_shapes.size(); ++i)
    {
        if (m_shapes[i]->isInWrongBook())
            ++count;
    }
    return count;
}

vector<int> QuestionBank::getWrongIds() const
{
    vector<int> ids;
    for (size_t i = 0; i < m_shapes.size(); ++i)
    {
        if (m_shapes[i]->isInWrongBook())
            ids.push_back(m_shapes[i]->getId());
    }
    return ids;
}

void QuestionBank::showWrongBook() const
{
    int count = getWrongCount();
    if (count == 0)
    {
        cout << "错题集是空的。做错的题可以在做题时选择加入。" << endl;
        return;
    }

    cout << "========== 我的错题集（共 " << count << " 道）==========" << endl;
    int order = 1;
    for (size_t i = 0; i < m_shapes.size(); ++i)
    {
        if (!m_shapes[i]->isInWrongBook())
            continue;

        const Shape* p = m_shapes[i];
        cout << order << ". 题号 " << p->getId() << "【" << p->getTypeName() << "】"
             << " 正确答案：面积 " << p->getCorrectArea()
             << "，周长 " << p->getCorrectPerimeter()
             << "；你的答案：面积 " << p->getUserArea()
             << "，周长 " << p->getUserPerimeter();
        if (p->isAreaRight() && p->isPeriRight())
            cout << "（已做对，可以移除）" << endl;
        else
            cout << endl;
        ++order;
    }
}

// 按题号打印题目
bool QuestionBank::showQuestionById(int id) const
{
    int index = findShapeIndex(m_shapes, id);
    if (index < 0)
        return false;
    m_shapes[index]->printInfo();
    return true;
}

// 这道题面积和周长是否全对
bool QuestionBank::isQuestionAllRight(int id) const
{
    int index = findShapeIndex(m_shapes, id);
    if (index < 0)
        return false;
    return m_shapes[index]->isAreaRight() && m_shapes[index]->isPeriRight();
}
