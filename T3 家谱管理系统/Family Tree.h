#ifndef FAMILY_TREE_H
#define FAMILY_TREE_H

#include <iostream>
#include <vector>
#include <fstream>
#include <stack>
#include <sstream>
#include <queue>
using namespace std;

#include "Tree Node.h"
#include "Person.h"


class FamilyTree
{
    private:

        Tree_Node *root;//根节点


    public:
        FamilyTree() { root = NULL; }
        
        int CompareDate(string date1, string date2);
        //比较两个日期的大小，date1>date2返回1，date1<date2返回-1，date1=date2返回0

        int GetDateYearDifference(string date1, string date2);
        //计算两个日期之间的年数差
        
        bool isEmptyTree(){return root==nullptr;}

        pair<Tree_Node*,Tree_Node*> SearchByName(string searchname);
        //按姓名查询成员父亲、本人、孩子的信息,返回<父亲，本人>

        void SearchByBirthdate(string, string);
        //按出生日期范围查询人员名单

        void GetChildInfo(Tree_Node *);
        // 获取打印孩子信息

        void GetPersonRelation(string name1, string name2);
        //获取两个人的关系

        void Create_Tree(string filename);
        //从文件中读取数据创建家谱树

        void InsertChild(string namefa, Person p, pair<Tree_Node *, Tree_Node *> fap);

        void ModifyPersonInfo(string chname);

        Person CreatePersonByUser();//手动创建成员

        void Delete_Person_And_Child(string name);
        //删除此成员和他的后代

        void PrintTree();
        //打印家谱树

        void PrintTreeOfPerson(Tree_Node *p);

        void PrintTreeLevelOrder(int level);
        //层次遍历打印家谱树

        void Delete_Tree(Tree_Node* &p);
        //删除家谱树

        ~FamilyTree(){Delete_Tree(root);delete root;}
};

//将家谱系统封装成一个类

#endif