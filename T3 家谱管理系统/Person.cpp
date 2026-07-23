#include "Person.h"

Person::Person()
{
    name = "";
    birthday = "";
    isMarried = false;
    spouse = "";
    address = "";
    isAlive = true;
    deathday = "";
}//默认均初始化为空字符

Person::Person(string name,string birthday,bool isMarried,string spouse,string address,bool isAlive,string deathday)
{
    this->name = name;
    this->birthday = birthday;
    this->isMarried = isMarried;
    this->spouse = spouse;
    this->address = address;
    this->isAlive = isAlive;
    this->deathday = deathday;
}

void Person::Print()
{
    SetColor("yellow");
    cout.setf(ios::left);
    cout << "姓名：" << setw(7) << name;
    cout << "出生日期：" << setw(11) << birthday;
    cout << "是否结婚：" << setw(4) << ((isMarried) == true?"是":"否");
    cout << "伴侣名称：" << setw(7) <<((spouse == "") ? "无" : spouse);
    cout << "家庭住址：" << setw(20) << address;
    cout << "是否健在：" << setw(4) << ((isAlive) == true?"是":"否");
    cout << "死亡日期：" << setw(10) << ((deathday == "") ? "无" :deathday);
    cout << endl;
    SetColor("white");
}