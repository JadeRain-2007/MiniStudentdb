#ifndef STUDENT_H
#define STUDENT_H

#include <string>

class Student {
public:
    // 默认构造函数
    Student();
    // 带参数的构造函数
    Student(int id, const std::string& name, int age, double score);

    // 成员变量（为简化，可以设为public或提供getter/setter，这里先设为public便于直接访问）
    int id;
    std::string name;
    int age;
    double score;
};

#endif // STUDENT_H
