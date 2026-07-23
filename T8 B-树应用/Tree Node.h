#ifndef Tree_NODE_H
#define Tree_NODE_H

#include <iostream>
#include <vector>
using namespace std;

#include "B-Tree.h"

struct Tree_Node
{
    int keynum;//记录节点内元素数量
    Tree_Node *parent;//指向父亲节点
    vector<int> key;//关键字
    vector<Tree_Node *> child;//指向各个孩子
    int record;//记录下这个节点是它父亲节点的第几个孩子（child数组的索引值）

    Tree_Node();
};

extern const int NODE_LEN;

void Key_Insert(Tree_Node *node,int data);//插入关键字
Tree_Node* Key_Delete(Tree_Node *node,int data,bool direction);//删除关键字，把脱离的子树的指针返回
//删除关键字势必会让它左右的其中一棵子树脱离，需要传递参数direction区分脱离哪一棵子树
//下移有两种，向左下移和向右下移，需要传递参数direction区分向左下移和向右下移(0向左下移，1向右下移)
void Break(Tree_Node *&node);//节点分裂

int Find_Index(Tree_Node *node, int data);//返回data在key数组中的索引位置（偏移量）
void Key_Replace(Tree_Node* node,int target,int data);//替换关键字
//PS：替换key与删除key的区别就在于，删除key要同步调整子树，而替代不需要
void Borrow();//向兄弟节点借Key
void Merge();//和兄弟节点合并

bool is_Leaf(Tree_Node* node);//判断是否是叶子节点(认为失败节点上面一层是叶子节点)

#endif