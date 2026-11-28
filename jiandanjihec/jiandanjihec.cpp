#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include "QuestionBank.h"
using namespace std;

// 显示主菜单
void showMenu()
{
    cout << endl;
    cout << "============================================" << endl;
    cout << "     欢迎来到【简单几何图形题库系统】       " << endl;
    cout << "============================================" << endl;
    cout << "  1. 开始练习（自动出题，你来算面积和周长）" << endl;
    cout << "  2. 回看所有做过的题目                    " << endl;
    cout << "  3. 查看我的成绩                          " << endl;
    cout << "  0. 退出程序                              " << endl;
    cout << "============================================" << endl;
    cout << "请输入你的选择（输入 0、1、2 或 3）：";
}

int main()
{
    SetConsoleOutputCP(65001);              // 控制台输出代码页改为 UTF-8，解决中文乱码
    srand((unsigned)time(NULL));            // 随机种子：每次运行题目都不一样

    QuestionBank bank;
    bank.setBankName("简单几何图形题库");
    int nextId = 1;                         // 题目编号，从 1 开始

    int choice = -1;
    while (choice != 0)
    {
        showMenu();
        cin >> choice;

        if (choice == 1)
        {
            // ---------- 开始练习 ----------
            cout << "请输入本次练习的题目数（1~10）：";
            int n;
            cin >> n;
            if (n < 1 || n > 10)
            {
                cout << "输入的题目数不合法，自动设置为 5 题。" << endl;
                n = 5;
            }
            for (int i = 0; i < n; ++i)
            {
                cout << endl << "===== 第 " << i + 1 << " 题 =====" << endl;
                bank.addRandomQuestion(nextId);        // 随机生成一道图形题
                bank.showQuestionAt(i);                // 打印题目描述（不含答案）

                double areaAns, periAns;
                cout << "请你输入你算出的面积：";
                cin >> areaAns;
                cout << "请你输入你算出的周长：";
                cin >> periAns;

                bank.answerQuestion(bank.getQuestionIdAt(i), areaAns, periAns);
                ++nextId;
            }
            cout << endl << "本次练习完成！你可以选择 3 查看成绩，或选择 2 回看题目。" << endl;
        }
        else if (choice == 2)
        {
            // ---------- 回看题目 ----------
            bank.showAllQuestions();
        }
        else if (choice == 3)
        {
            // ---------- 查看成绩 ----------
            bank.showResult();
        }
        else if (choice == 0)
        {
            cout << "谢谢使用，再见！" << endl;
        }
        else
        {
            cout << "输入有误，请重新输入（0、1、2 或 3）。" << endl;
        }
    }
    return 0;
}
