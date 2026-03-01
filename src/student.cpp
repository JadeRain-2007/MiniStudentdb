#include "student.h"

// 默认构造函数：给成员赋默认值
Student::Student() : id(0), name(""), age(0), score(0.0) {}

// 带参数的构造函数
Student::Student(int id, const std::string& name, int age, double score)
    : id(id), name(name), age(age), score(score) {}
