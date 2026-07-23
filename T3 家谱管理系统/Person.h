#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <iomanip>
using namespace std;

#include "Display.h"

struct Person
{
    string name;//姓名
    string birthday;//出生日期
    bool isMarried;//是否结婚
    string spouse;//(若结婚)配偶姓名
    string address;//地址
    bool isAlive;//是否健在
    string deathday;//(若死亡)死亡日期

    Person();
    Person(string name, string birthday, bool isMarried, string spouse, string address, bool isAlive, string deathday);
    void Print();
};

//本结构体封装各种个人信息
//PS:辈分在函数里单独统计，不在结构体里单独声明变量 
//PS:函数返回值大部分是pair类型，目的就是为了同时返回一个节点的父亲节点是谁，从而不需要在节点里记录

#endif