#ifndef B_TREE_H
#define B_TREE_H

#include <iostream>
#include <vector>
#include <cmath>
#include <climits>
#include <queue>
using namespace std;

#include "Tree Node.h"

extern vector<int> Data_Array;

extern const int m;//B-树的阶数
extern const int upper_bound;//节点数量上界
extern const int lower_bound;//节点数量下界

void Create_BT(struct Tree_Node *&root);
Tree_Node* Search(Tree_Node *node, int data);
void BT_Insert(Tree_Node *&node, int data);
bool BT_Delete(Tree_Node *&root, int data);
void printBTreeLevels(Tree_Node *root);//输出B树每层的所有Key(层次遍历)
void PrintTreeLikeLinuxTree(Tree_Node *root, int level);

#endif