#ifndef AVL_H
#define AVL_H

#include <iostream>
using namespace std;

#include "BST.h"

void Create_AVL(Tree_Node *&root);
void Left_Rotate(Tree_Node *&node);// 左旋
void Right_Rotate(Tree_Node *&node);// 右旋
int Get_BalanceFactor(Tree_Node *node);//求节点的平衡因子
void Balancing_adjust(Tree_Node *&node);//对失衡节点进行平衡化调整
Tree_Node *Get_Position(Tree_Node *root, int data);//返回查询数据的位置
void AVL_Insert(Tree_Node *&root, int data);
bool AVL_Delete(Tree_Node *&root, int data);


#endif