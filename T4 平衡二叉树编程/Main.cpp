#include <iostream>
#include <fstream>
#include <vector>
#include <malloc.h>
#include <cmath>
using namespace std;

#include "BST.h"
#include "AVL.h"

vector<int> data;

void Load_Data(string filename);
bool isPrime(int num);
void Question1(string filename, Tree_Node *root);
void Question2(string filename, Tree_Node *root);
void Question3(string filename, Tree_Node *root);

int main()
{
    Tree_Node *root(NULL);

    for (int i = 2; i <= 10000;i++)
    {
        if (isPrime(i)) 
            data.push_back(i);
    }//生成置数序列
    
    //Load_Data("Test8.txt");
    root = (Tree_Node *)malloc(NODE_LEN);
    root->data = data[0];
    root->lchild = root->rchild = NULL;
    root->parent = root;//根节点初始化

    Create_AVL(root);

    Question1("tree1.txt", root);
    Question2("tree2.txt", root);
    Question3("tree3.txt", root);

    getchar();
    return 0;
}

void Load_Data(string filename)
{
    fstream file;
    int temp(0);

    file.open(filename, ios::in);
    if (file.fail())
    {
        cout << filename << " open error in main!" << endl;
        getchar();
        exit(0);
    }
    while (!file.eof())
    {
        file >> temp;
        data.push_back(temp);
    }
    file.close();
}

bool isPrime(int num)
{//判断是否是质数
    if (num <= 1) return false;
    if (num == 2) return true;
    if (num % 2 == 0) return false;
    for (int i = 3; i <= sqrt(num); i += 2) 
    {
        if (num % i == 0) 
            return false;
    }
    return true;
}

void Question1(string filename,Tree_Node* root)
{
    fstream file;
    file.open(filename, ios::out);
    if (file.fail())
    {
        cout << filename << " open error in main!" << endl;
        getchar();
        exit(0);
    }

    for (int i = 200; i <= 300;i++)
    {
        file << i << " ";
        if(!Search_Node(root,i))
            file << "no" << endl;
        else
            file << "yes" << endl;
    }

    file.close();
}

void Question2(string filename,Tree_Node* root)
{
    fstream file;
    file.open(filename, ios::out);
    if (file.fail())
    {
        cout << filename << " open error in main!" << endl;
        getchar();
        exit(0);
    }

    for (int i = 500; i <= 2000;i++)
    {
        if (isPrime(i)) 
            AVL_Delete(root,i);
    }

    for (int i = 600; i <= 700;i++)
    {
        if (isPrime(i)) 
        {
            file << i << " ";
            if(!Search_Node(root,i))
                file << "no" << endl;
            else
                file << "yes" << endl;
        }
    }

    file.close();
}

void Question3(string filename,Tree_Node* root)
{
    fstream file;
    file.open(filename, ios::out);
    if (file.fail())
    {
        cout << filename << " open error in main!" << endl;
        getchar();
        exit(0);
    }

    for (int i = 1; i <= 1000;i++)
    {
        if(i%2==0)//偶数判断
            AVL_Insert(root, i);
    }

    for (int i = 100; i <= 200;i++)
    {
        if (i%2==0) 
        {
            file << i << " ";
            if(!Search_Node(root,i))
                file << "no" << endl;
            else
                file << "yes" << endl;
        }
    }

    file.close();
}

