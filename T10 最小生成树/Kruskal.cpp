#include <iostream>
#include <vector>
#include <queue>
using namespace std;

#include "Kruskal.h"
#include "Graph.h"

void Kruskal()
{
    priority_queue<Edge> Q;
    queue<Edge> T;//最小生成树
    vector< vector<bool> > visited_e;//记录边是否被访问过
    float sum(0);

    visited_e.resize(V_NUM + 1, vector<bool>(V_NUM + 1,false));

    for (int i = 1; i <= V_NUM;i++)
    {
        for (int j = 1; j < V_NUM;j++)
        {
            Edge temp_e;
            if(E[i][j]!=INT_MAX && !visited_e[i][j])
            {
                temp_e.v1 = i;
                temp_e.v2 = j;
                temp_e.weight = E[i][j];

                Q.push(temp_e);
                visited_e[i][j] = true;
                visited_e[j][i] = true;//无向图
            }
        }
    }
    
    while(T.size()!=V_NUM-1)
    {
        while(true)
        {
            if(!make_Ring(Q.top()))
            {
                T.push(Q.top());
                Q.pop();
                break;
            }

            else
            {
                if(!Q.empty())
                    Q.pop();
                else
                    break;
            }
        }
    }

    cout << "Minimum Weight Spanning Tree's edges include:" << endl;
    while(!T.empty())
    {
        cout << T.front().v1 << "-" << T.front().v2 << endl;
        sum += T.front().weight;
        T.pop();
    }
    cout << "The sum of weight:" << sum << endl;
}