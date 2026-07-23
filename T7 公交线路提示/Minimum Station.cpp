#include <iostream>
#include <queue>
#include <stack>
#include <climits>
using namespace std;

#include "Load Data.h"
#include "Graph.h"
#include "Minimum Station.h"

void Minimum_Station(int start_ID,int last_ID)
{
    for (int i = 0; i < Data.size();i++)
    {
        if(!Data[i].empty())
        {
            Add_Line(i);
        }
    }//所有线路全部连接

    BFS(start_ID, last_ID);//在无权图的情况下，BFS等价于最短路径算法
    cout << "The minimum station path is:" << endl;
    Print_Path(last_ID);

    for (int i = 0; i < Data.size();i++)
    {
        if(!Data[i].empty())
        {
            Delete_Line(i);
        }
    }//复原
}