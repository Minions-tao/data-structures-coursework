#include <iostream>
#include <fstream>
#include <vector>
#include <stack>
#include <climits>
using namespace std;

#include "Graph.h"
#include "Prim.h"
#include "Kruskal.h"

int main()
{
    Load_Graph("Data.txt");

    cout << "Prim test:" << endl;
    Prim();

    cout << endl;
    cout << endl;

    cout << "Kruskal test:" << endl;
    Kruskal();

    getchar();
    return 0;
}
