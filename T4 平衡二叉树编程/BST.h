#ifndef BST_H
#define BST_H

#include <iostream>
#include <vector>
#include <malloc.h>
#include <queue>
using namespace std;

struct Tree_Node
{
    Tree_Node *lchild;
    int data;
    Tree_Node *parent;
    Tree_Node *rchild;
};

extern vector<int> data;
extern const int NODE_LEN;

void Create_BST(Tree_Node *root);
void BST_Insert(Tree_Node *root, int data);
bool BST_Delete(Tree_Node *&root, int data);
Tree_Node* Search_Node(Tree_Node *root, int data);
int Get_Height(Tree_Node *root);
void LeverOrderTraverse(Tree_Node *root);

#endif