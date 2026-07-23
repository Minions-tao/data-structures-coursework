#include <iostream>
#include <fstream>
#include <vector>
#include <malloc.h>
#include <cmath>
using namespace std;

#include "B-Tree.h"
#include "Tree Node.h"

vector<int> Data_Array;

void Load_Data(string filename);
bool isPrime(int num);
void Question1(string filename, Tree_Node *root);
void Question2(string filename, Tree_Node *root);
void Question3(string filename, Tree_Node *root);

int main()
{
    Tree_Node *root(NULL);
  
    Load_Data("Test3.txt");
    root = new Tree_Node;

    Create_BT(root);
    PrintTreeLikeLinuxTree(root,1);

    cout << endl;
    cout << endl;

    BT_Delete(root, 45);
    PrintTreeLikeLinuxTree(root, 1);

    cout << endl;
    cout << endl;

    BT_Delete(root, 68);
    PrintTreeLikeLinuxTree(root, 1);

    cout << endl;
    cout << endl;

    BT_Delete(root, 86);
    PrintTreeLikeLinuxTree(root, 1);

    cout << endl;
    cout << endl;

    BT_Delete(root, 30);
    PrintTreeLikeLinuxTree(root, 1);

    cout << endl;
    cout << endl;

    BT_Delete(root, 57);
    PrintTreeLikeLinuxTree(root, 1);

    cout << endl;
    cout << endl;

    BT_Delete(root, 53);
    PrintTreeLikeLinuxTree(root, 1);
    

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
        Data_Array.push_back(temp);
    }
    file.close();
}