#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <climits>
using namespace std;

#include "Graph.h"
#include "Load Data.h"

int V_NUM;
vector<Vertex> V;
vector< vector<int> > E;

int Find_Index(int ID)
{
    for (int i = 0; i < V.size();i++)
    {
        if(V[i].ID==ID)
            return i;
    }

    //cout << "Station " << ID << " is not exist!" << endl;
    return -1;
}

void Load_Graph()
{
    for (int i = 0; i < Data.size();i++)
    {
        for (int j = 0; j < Data[i].size();j++)
        {
            int index = Find_Index(Data[i][j]);

            if(index==-1)//如果这个顶点还没被添加到V
            {
                Vertex temp;
                temp.ID = Data[i][j];
                //temp.belong_lines.push_back(i);
                V.push_back(temp);
            }

            //else
                //V[index].belong_lines.push_back(i);
        }
    }

    V_NUM = V.size();

    //-------------------------------顶点信息初始化

    E.resize(V_NUM);
    for (int i = 0; i < V_NUM;i++)
    {
        for (int j = 0; j < V_NUM;j++)
            E[i].push_back(INT_MAX);
    }

    //----------------------------------邻接矩阵初始化

}

void Add_Line(int line_ID)
{
    for (int i = 0; i < Data[line_ID].size()-1;i++)
    {
        int v1 = Find_Index(Data[line_ID][i]);
        int v2 = Find_Index(Data[line_ID][i+1]);

        E[v1][v2] = 1;//有向无权图
    }
}

void Delete_Line(int line_ID)
{
    for (int i = 0; i < Data[line_ID].size()-1;i++)
    {
        int v1 = Find_Index(Data[line_ID][i]);
        int v2 = Find_Index(Data[line_ID][i+1]);

        E[v1][v2] = INT_MAX;//有向无权图
    }
}

void Print_Path(int last_ID)
{
    int index(Find_Index(last_ID));
    stack<int> path;
    Vertex temp;

    temp = V[index];

    while(temp.last_v_ID!=temp.ID)
    {
        path.push(temp.ID);
        index = Find_Index(temp.last_v_ID);
        temp = V[index];
    }
    path.push(temp.ID);

    while(!path.empty())
    {
        int station(path.top());
        cout << station << "->" ;
        path.pop();
    }

    cout << endl;
}

bool BFS(int start_ID,int end_ID)
{
    priority_queue<Vertex> Q;
    queue<int> path;
    Vertex temp;
    int index;

    index = Find_Index(start_ID);
    Q.push(V[index]);
    V[index].status = 1;
    V[index].last_v_ID = V[index].ID;

    while(!Q.empty())
    {
        temp = Q.top();
        index = Find_Index(temp.ID);
        V[index].status = 2;

        Q.pop();

        if(temp.ID==end_ID)
            return true;

        for (int i = 0; i < V_NUM;i++)
        {
            if(E[index][i]!=INT_MAX && V[i].status==0)
            {
                V[i].distance = temp.distance + 1;
                V[i].status = 1;
                V[i].last_v_ID = temp.ID;
                Q.push(V[i]);
            }
            if(E[index][i]!=INT_MAX && V[i].status==1)
            {
                V[i].distance = temp.distance + 1;//每次能从优先队列里出来的temp一定是当前距离最大的，所以需要更新status为1的点
                V[i].last_v_ID = temp.ID;
            }
        }
    }

    return false;
}
