#ifndef TREE_NODE_H
#define TREE_NODE_H

#include "Person.h"

struct Tree_Node
{
    Person person;
    Tree_Node *lchild;//第一个孩子
    Tree_Node *rbrother;//右边第一个兄弟

    Tree_Node();
    Tree_Node(Person person, Tree_Node *lchild, Tree_Node *rbrother);
};

//本结构体封装树的节点信息
//由于并非二叉树，而是一般的多叉树存储，且题目有显示同代人全部信息等需求
//故选择孩子兄弟表示法

#endif