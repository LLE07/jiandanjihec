#pragma once
#include <string>
#include <vector>
using namespace std;

struct UserInfo
{
    string name;           
    string password;       
    int    totalScore;     
    int    totalFull;      //累计满分
    double totalTime;      
    int    answeredCount;  
};

class UserManager
{
private:
    vector<UserInfo> m_users;      // 所有注册用户
    const char*      m_fileName;   // 用户信息文件名

public:
    UserManager();

    bool load();                   
    bool save() const;            

    UserInfo* find(const string& name);                        
    bool registerUser(const string& name, const string& pwd);   // 注册
    UserInfo* login(const string& name, const string& pwd);     // 登录
    bool removeUser(const string& name);

    // 退出登录时累计本次练习的成绩
    void addRecord(UserInfo& user, int score, int full, double seconds, int count);

    void showRateRank() const;     
    void showTimeRank() const;     

    int getUserCount() const;
};
