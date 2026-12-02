#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <string>
#include <chrono>
#include <iomanip>
#include <cstdio>
#include "QuestionBank.h"
#include "UserManager.h"
using namespace std;

// 读入一个整数
int readInt(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)          
            return value;
        if (cin.eof())             // 输入已经结束
        {
            cout << endl;
            return 0;
        }
        cin.clear();               
        cin.ignore(1024, '\n');    // 把这一行错误内容丢掉
        cout << "哎哟，输入的不是数字，请重新输入吧！" << endl;
    }
}

// 读入一个浮点数
double readDouble(const string& prompt)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
            return value;
        if (cin.eof())             // 输入结束，返回 0
        {
            cout << endl;
            return 0.0;
        }
        cin.clear();
        cin.ignore(1024, '\n');
        cout << "哎哟，输入的不是数字，请重新输入吧！" << endl;
    }
}

// 读入一个单词
string readWord(const string& prompt)
{
    cout << prompt;
    string s;
    if (!(cin >> s))        
        return string();    //返回一个新建的空字符串
    return s;
}

void showLoginMenu()
{
    cout << endl;
    cout << "==================================================" << endl;
    cout << "          【几何图形题库系统】用户登录            " << endl;
    cout << "==================================================" << endl;
    cout << "   1. 注册新用户                                  " << endl;
    cout << "   2. 登录                                        " << endl;
    cout << "   0. 退出程序                                    " << endl;
    cout << "==================================================" << endl;
}

void showMenu(const string& userName)
{
    cout << endl;
    cout << "==================================================" << endl;
    cout << "   当前用户：" << userName << endl;
    cout << "==================================================" << endl;
    cout << "   1. 开始练习                                    " << endl;
    cout << "   2. 回看题目（可以看上一题 / 下一题）           " << endl;
    cout << "   3. 查看我的成绩（得分和正确率）                " << endl;
    cout << "   4. 排行榜                                      " << endl;
    cout << "   5. 删除一道题（按题号把这道题删掉）            " << endl;
    cout << "   6. 清空题库                                    " << endl;
    cout << "   7. 保存题库到文件                              " << endl;
    cout << "   8. 从文件读取题库                              " << endl;
    cout << "   9. 登出（切换账号，题库和成绩都保留）          " << endl;
    cout << "  10. 注销（删除账号，连同题库一起删掉）          " << endl;
    cout << "  11. 错题集（查看 / 重做 / 移除错题）            " << endl;
    cout << "   0. 退出程序（退出时自动保存）                  " << endl;
    cout << "==================================================" << endl;
}

void showRankMenu(UserManager& um, const QuestionBank& bank)
{
    int r = readInt("1 图形面积榜  2 正确率榜  3 用时榜  0 返回：");
    if (r == 1)
        bank.showRankByArea();     
    else if (r == 2)
        um.showRateRank();          
    else if (r == 3)
        um.showTimeRank();          
    else if (r != 0)
        cout << "没有这个选项，请输入 0、1、2 或 3。" << endl;
}

// 重做错题
void redoWrongQuestions(QuestionBank& bank, int& sScore, int& sFull, int& sCount, double& sTime)
{
    vector<int> ids = bank.getWrongIds();      // 先拿一份题号快照
    if (ids.empty())
    {
        cout << "错题集是空的，先练几道题吧。" << endl;
        return;
    }

    cout << "错题集里共 " << ids.size() << " 道题，开始重做。" << endl;
    for (size_t i = 0; i < ids.size(); ++i)
    {
        int qid = ids[i];  //存题号
        cout << endl << "========== 错题重做 " << (i + 1) << " / " << ids.size()
             << "（题号 " << qid << "）==========" << endl;
        if (!bank.showQuestionById(qid))       // 题目可能在重做过程中被删掉了
        {
            cout << "这道题已经不在题库里了，跳过。" << endl;
            continue;
        }

        int scoreBefore = bank.getUserScore(); // 重做前的得分

		chrono::steady_clock::time_point t1 = chrono::steady_clock::now();// 计时开始
        double areaAns = readDouble("请你输入你算出的面积（可以是小数）：");
        double periAns = readDouble("请你输入你算出的周长（可以是小数）：");
		chrono::steady_clock::time_point t2 = chrono::steady_clock::now();
		double seconds = chrono::duration<double>(t2 - t1).count();// 计算用时（秒）

        bank.answerQuestion(qid, areaAns, periAns);

        sScore += bank.getUserScore() - scoreBefore;
        sFull += 10;                           
        sCount += 1;
        sTime += seconds;

        // 错题集由学生自己管
        if (bank.isQuestionAllRight(qid))
        {
            cout << "这道题这次全对了！要从错题集里移除吗？（y 移除 / 其他键保留）：";
            string yn;
            if (!(cin >> yn))
                return;                        // 输入结束就直接结束重做
            if (yn == "y" || yn == "Y")
            {
                bank.removeFromWrongBook(qid);
                cout << "已从错题集移除。" << endl;
            }
            else
            {
                cout << "保留在错题集里，方便以后再看。" << endl;
            }
        }
        else
        {
            cout << "还是没全对，留在错题集里，下次再来。" << endl;
        }
    }
    cout << endl << "错题重做结束。" << endl;
}

// 错题集子菜单
void handleWrongBook(QuestionBank& bank, int& sScore, int& sFull, int& sCount, double& sTime)
{
    while (true)
    {
        cout << endl;
        int r = readInt("1 查看错题集  2 重做错题  3 从错题集移除  0 返回：");

        if (r == 0)
            return;
        else if (r == 1)
        {
            bank.showWrongBook();
        }
        else if (r == 2)
        {
            redoWrongQuestions(bank, sScore, sFull, sCount, sTime);
        }
        else if (r == 3)
        {
            vector<int> ids = bank.getWrongIds();
            if (ids.empty())
            {
                cout << "错题集是空的，没有可以移除的题。" << endl;
                continue;
            }
            cout << "错题集里的题号：";
            for (size_t i = 0; i < ids.size(); ++i)
                cout << ids[i] << " ";
            cout << endl;

            int id = readInt("请输入要移除的题号：");
            if (bank.removeFromWrongBook(id))
                cout << "题号 " << id << " 已从错题集移除（题目本身还在题库里）。" << endl;
            else
                cout << "错题集里没有题号 " << id << "，请核对后再试。" << endl;
        }
        else
        {
            cout << "没有这个选项，请输入 0、1、2 或 3。" << endl;
        }
    }
}

// 一个用户登录后的全部操作
int runSession(UserManager& um, UserInfo& user)
{
    cout << fixed << setprecision(2);

    // 每个用户一个题库文件
    string fileName = string("geometry_") + user.name + ".txt";

    QuestionBank bank;
    bank.setBankName("简单几何图形题库");

    // 登录后自动读这个用户上次的题库
    if (bank.loadFromFile(fileName.c_str()))
        cout << "已读回你自己的题库：" << bank.getQuestionCount() << " 道题。" << endl;
    else
        cout << "你还没有历史题库，开始第一次练习吧。" << endl;

    int nextId = bank.getMaxId() + 1;      

    // 本次登录期间的累计
    int    sScore = 0;     
    int    sFull = 0;      
    int    sCount = 0;     
    double sTime = 0.0;    

    int choice = -1;
    bool deleted = false;      // 标记“注销账号”
    while (choice != 0 && choice != 9 && choice != 10)
    {
        showMenu(user.name);
        choice = readInt("请输入你的选择（0 ~ 11）：");

        if (choice == 1)
        {
            int n = readInt("请输入本次练习的题目数（1 ~ 10）：");
            if (n < 1 || n > 10)
            {
                cout << "题目数要在 1 ~ 10 之间，已经自动帮你改成 5 题。" << endl;
                n = 5;
            }

            for (int i = 0; i < n; ++i)
            {
                cout << endl << "========== 第 " << (i + 1) << " 题 ==========" << endl;
                bank.addRandomQuestion(nextId);

                int idx = bank.getQuestionCount() - 1;  // 新题在容器末尾
                bank.showQuestionAt(idx);

                int scoreBefore = bank.getUserScore(); 

                //计时开始
                chrono::steady_clock::time_point t1 = chrono::steady_clock::now();

                double areaAns = readDouble("请你输入你算出的面积（可以是小数）：");
                double periAns = readDouble("请你输入你算出的周长（可以是小数）：");

                chrono::steady_clock::time_point t2 = chrono::steady_clock::now();
                double seconds = chrono::duration<double>(t2 - t1).count();   // 这道题花了多少秒
                cout << "（这道题你用了 " << seconds << " 秒）" << endl;

                int qid = bank.getQuestionIdAt(idx);          // 这道题的题号
                bank.answerQuestion(qid, areaAns, periAns);
                ++nextId;

                sScore += bank.getUserScore() - scoreBefore; 
                sFull += 10;                                 
                sCount += 1;
                sTime += seconds;

                // 错题集
                if (!bank.isQuestionAllRight(qid))
                {
                    cout << "这道题没做全对，要加入错题集吗？（y 加入 / 其他键不加）：";
                    string yn;
                    if (!(cin >> yn))
                        break;                 // 输入结束，直接结束练习
                    if (yn == "y" || yn == "Y")
                    {
                        bank.addToWrongBook(qid);
                        cout << "已加入错题集，之后按 11 可以随时重做。" << endl;
                    }
                    else
                    {
                        cout << "那就不加，这道题只留在题库里。" << endl;
                    }
                }
            }
            cout << endl << "本次练习完成！可以按 3 看成绩，或按 2 回看题目。" << endl;
        }
        else if (choice == 2)
        {
            bank.reviewQuestions();          // 逐题回看
        }
        else if (choice == 3)
        {
            bank.showResult();
        }
        else if (choice == 4)
        {
            showRankMenu(um, bank);
        }
        else if (choice == 5)
        {
            bank.showIdList();
            if (bank.getQuestionCount() == 0)
                continue;

            int id = readInt("请输入要删除的题号：");
            if (bank.deleteQuestion(id))
            {
                cout << "题号 " << id << " 已经删除（这道题得过的分也一起扣回了）。" << endl;
                // 删除同样只改内存，立刻写回文件
                bank.saveToFile(fileName.c_str());
            }
            else
                cout << "没有找到题号 " << id << " 的题目，请按 2 回看后再试。" << endl;
        }
        else if (choice == 6)
        {
            if (bank.getQuestionCount() == 0)
            {
                cout << "题库本来就是空的，不用清空啦。" << endl;
                continue;
            }
            cout << "注意：清空会把所有题目和成绩一起删掉，确定请输入 y（其他任意键取消）：";
            string confirm;
            cin >> confirm;
            if (confirm == "y" || confirm == "Y")
            {
                bank.clearAllQuestions();
                nextId = 1;
                bank.saveToFile(fileName.c_str());
                cout << "题库已清空，文件也一起清空了，可以重新开始练习啦！" << endl;
            }
            else
            {
                cout << "已经取消清空，题库还是原来的样子。" << endl;
            }
        }
        else if (choice == 7)
        {
            if (bank.saveToFile(fileName.c_str()))
                cout << "保存成功！你的题库已经写入 " << fileName << endl;
            else
                cout << "保存失败，请检查程序所在目录是否有写入权限。" << endl;
        }
        else if (choice == 8)
        {
            if (bank.loadFromFile(fileName.c_str()))
            {
                nextId = bank.getMaxId() + 1;
                cout << "读取成功！现在题库里有 " << bank.getQuestionCount() << " 道题。" << endl;
            }
            else
            {
                cout << "读取失败：没有找到 " << fileName << "，或者文件内容不完整。" << endl;
            }
        }
        else if (choice == 0)
        {
            cout << "准备退出程序……" << endl;
        }
        else if (choice == 9)
        {
            cout << "已登出，换一个账号登录吧。" << endl;
        }
        else if (choice == 10)
        {
            // 注销
            cout << "警告：注销会把账号【" << user.name << "】和它保存的题库、成绩一起删掉，无法恢复！" << endl;
            cout << "确定要注销请输入 yes（其他任意内容取消）：";
            string confirm;
            cin >> confirm;
            if (confirm == "yes")
            {
                std::remove(fileName.c_str());
                string tempName = user.name;       // 复制名字
                um.removeUser(tempName);
                deleted = true;                    
                cout << "账号【" << tempName << "】已注销，题库文件也删除了。" << endl;
            }
            else
            {
                cout << "已经取消注销，账号还在。" << endl;
            }
        }
        else if (choice == 11)
        {
            handleWrongBook(bank, sScore, sFull, sCount, sTime);
        }
        else
        {
            cout << "输入有误，请输入 0 ~ 11 之间的数字。" << endl;
        }
    }

    if (!deleted)
    {
        bank.saveToFile(fileName.c_str());
        um.addRecord(user, sScore, sFull, sTime, sCount);
        um.save();    //保存用户表

        cout << "本次：做 " << sCount << " 题，得 " << sScore << "/" << sFull
             << " 分，用时 " << sTime << " 秒。题库已保存。" << endl;
        cout << "累计：得分 " << user.totalScore << "/" << user.totalFull
             << "，共做 " << user.answeredCount << " 题。" << endl;
    }

    if (choice == 0)
        return 1;      // 退出程序
    return 0;          
}

int main()
{
    SetConsoleOutputCP(65001);              // 控制台输出改为 UTF-8，避免中文乱码
    srand((unsigned)time(NULL));            // 随机种子：每次运行题目都不一样

    UserManager um;                         // 用户管理对象
    if (um.load())
        cout << "已读入 " << um.getUserCount() << " 个注册用户。" << endl;

    // 外层循环：登录 / 注册 / 退出；登录成功后进入 runSession
    while (true)
    {
        showLoginMenu();
        int choice = readInt("请输入你的选择（0 ~ 2）：");

        if (choice == 0)
        {
            um.save();                     
            cout << "谢谢使用，下次再来玩几何吧，再见！" << endl;
            break;
        }
        else if (choice == 1)
        {
            string name = readWord("请设置用户名（不能有空格）：");
            string pwd = readWord("请设置密码（不能有空格）：");
            um.registerUser(name, pwd);
        }
        else if (choice == 2)
        {
            string name = readWord("请输入用户名：");
            string pwd = readWord("请输入密码：");
            UserInfo* user = um.login(name, pwd);
            if (user != NULL)
            {
                int r = runSession(um, *user);   // 进入登录后的功能界面
                if (r == 1)
                    break;                       // 用户在界面里选了 0，退出整个程序
            }
        }
        else
        {
            cout << "输入有误，请输入 0、1 或 2。" << endl;
        }
    }
    return 0;   
}
