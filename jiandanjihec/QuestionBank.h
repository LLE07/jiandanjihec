#pragma once
#include "Shape.h"
#include <vector>

class QuestionBank
{
private:
    char m_bankName[50];  
    vector<Shape*> m_shapes;   
    int m_questionCount;        
    int m_userScore;            
    int m_totalScore;           
    int m_correctAreaCount;     
    int m_correctPeriCount;    

public:
    QuestionBank();
    ~QuestionBank();            

    void        setBankName(const char* name);
    const char* getBankName() const;

    bool addQuestion(Shape* pShape);
    bool addRandomQuestion(int id);
    bool answerQuestion(int id, double areaAns, double periAns); // 作答并判分
    bool deleteQuestion(int id);
    bool clearAllQuestions();
    void recalcStat();                          // 汇总成绩

    void showQuestionAt(int index) const;       // 打印第 index 题
    int  getQuestionIdAt(int index) const;
    void showAllQuestions() const;
    void reviewQuestions() const;               // 逐题回看
    void printQuestionDetail(int index) const;
    void showResult() const;                    // 汇总成绩
    void showRankByArea() const;
    void showIdList() const;                    // 列出题号

    // 错题集
    bool addToWrongBook(int id);
    bool removeFromWrongBook(int id);
    int  getWrongCount() const;
    vector<int> getWrongIds() const;            // 错题集里所有题号
    void showWrongBook() const;                 
    bool showQuestionById(int id) const;        
    bool isQuestionAllRight(int id) const;      

    // 文件存取
    bool saveToFile(const char* filename) const;  
    bool loadFromFile(const char* filename);      
    int  getMaxId() const;                        

    int getQuestionCount() const;
    int getUserScore() const;
    int getTotalScore() const;
};
