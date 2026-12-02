#include "UserManager.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <iomanip>
using namespace std;

UserManager::UserManager()
    : m_fileName("users.txt")
{
}

bool UserManager::load()
{
    ifstream in(m_fileName);
    if (!in)
        return false;

	m_users.clear();    //清空容器
    UserInfo u;         //临时记录
    while (in >> u.name >> u.password >> u.totalScore >> u.totalFull
              >> u.totalTime >> u.answeredCount)   //in
    {
        m_users.push_back(u);
    }
    in.close();
    return true;
}

// 把当前所有用户写回文件
bool UserManager::save() const
{
    ofstream out(m_fileName);
    if (!out)
        return false;

    for (size_t i = 0; i < m_users.size(); ++i)
    {
        const UserInfo& u = m_users[i];
        out << u.name << ' ' << u.password << ' '
            << u.totalScore << ' ' << u.totalFull << ' '
            << u.totalTime << ' ' << u.answeredCount << '\n';
    }
    out.close();
    return true;
}

// 按用户名查找
UserInfo* UserManager::find(const string& name)
{
    for (size_t i = 0; i < m_users.size(); ++i)
    {
        if (m_users[i].name == name)
            return &m_users[i];     
    }
    return NULL;
}
//注册
bool UserManager::registerUser(const string& name, const string& pwd)
{
    if (name.empty() || pwd.empty())
    {
        cout << "用户名和密码都不能为空！" << endl;
        return false;
    }
    if (find(name) != NULL)
    {
        cout << "这个用户名已经有人用了，换一个吧。" << endl;
        return false;
    }

    UserInfo u;
    u.name = name;
    u.password = pwd;
    u.totalScore = 0;
    u.totalFull = 0;
    u.totalTime = 0.0;
    u.answeredCount = 0;

    m_users.push_back(u);
    save();
    cout << "注册成功！现在可以用它登录了。" << endl;
    return true;
}

// 登录
UserInfo* UserManager::login(const string& name, const string& pwd)
{
    UserInfo* p = find(name);
    if (p == NULL)
    {
        cout << "没有这个用户，请先注册。" << endl;
        return NULL;
    }
    if (p->password != pwd)        // 密码不对
    {
        cout << "密码不正确，请重新登录。" << endl;
        return NULL;
    }
    cout << "登录成功，欢迎回来，" << p->name << "！" << endl;
    return p;
}

// 注销
bool UserManager::removeUser(const string& name)
{
    for (size_t i = 0; i < m_users.size(); ++i)
    {
        if (m_users[i].name == name)
        {
            m_users.erase(m_users.begin() + i);   // 删除第i个用户
            save();                               
            return true;
        }
    }
    return false;                                 // 没有这个用户
}

// 累计本次练习的成绩
void UserManager::addRecord(UserInfo& user, int score, int full, double seconds, int count)
{
    user.totalScore += score;
    user.totalFull += full;
    user.totalTime += seconds;
    user.answeredCount += count;
}

// 正确率
static double calcRate(const UserInfo& u)
{
    if (u.totalFull <= 0)
        return 0.0;
    return (double)u.totalScore / u.totalFull * 100.0;
}

// 平均每题用时
static double calcAvgTime(const UserInfo& u)
{
    if (u.answeredCount <= 0)
        return 1e9;
    return u.totalTime / u.answeredCount;
}

// 排行榜一：按正确率从高到低
void UserManager::showRateRank() const
{
    cout << fixed << setprecision(2);      // 保留 2 位小数
    if (m_users.empty())
    {
        cout << "还没有任何用户，先注册一个吧。" << endl;
        return;
    }

    vector<UserInfo> list = m_users;   // 复制一份
    sort(list.begin(), list.end(), [](const UserInfo& a, const UserInfo& b)
        {
            double ra = calcRate(a), rb = calcRate(b);
            if (ra != rb)
                return ra > rb;
            return a.totalScore > b.totalScore;
        });

    cout << "========== 正确率排行榜（从高到低）==========" << endl;
    for (size_t i = 0; i < list.size(); ++i)
    {
        cout << "第 " << (i + 1) << " 名  " << list[i].name
             << "  正确率 " << calcRate(list[i]) << "%"
             << "（累计 " << list[i].totalScore << "/" << list[i].totalFull << " 分）" << endl;
    }
    cout << "（正确率 = 累计得分 ÷ 累计满分）" << endl;
}

// 排行榜二：按平均每题用时从少到多
void UserManager::showTimeRank() const
{
    cout << fixed << setprecision(2);
    if (m_users.empty())
    {
        cout << "还没有任何用户，先注册一个吧。" << endl;
        return;
    }

    vector<UserInfo> list = m_users;
    sort(list.begin(), list.end(), [](const UserInfo& a, const UserInfo& b)
        {
            return calcAvgTime(a) < calcAvgTime(b);
        });

    cout << "========== 用时排行榜（每题平均用时从少到多）==========" << endl;
    for (size_t i = 0; i < list.size(); ++i)
    {
        if (list[i].answeredCount <= 0)
            cout << "第 " << (i + 1) << " 名  " << list[i].name << "  还没有作答记录" << endl;
        else
            cout << "第 " << (i + 1) << " 名  " << list[i].name
                 << "  平均每题 " << calcAvgTime(list[i]) << " 秒"
                 << "（共做 " << list[i].answeredCount << " 题）" << endl;
    }
    cout << "（用时越少，说明算得越快哦）" << endl;
}

int UserManager::getUserCount() const
{
    return (int)m_users.size();
}
