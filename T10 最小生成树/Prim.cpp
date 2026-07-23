#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

#include "Prim.h"
#include "Graph.h"

void Prim()
{
    priority_queue<Edge> Q;
    queue<Edge> T;//最小生成树
    vector< vector<bool> > visited_e;//记录边是否被访问过
    int temp_v(1);//随机选一个点作为开始
    float sum(0);

    visited_e.resize(V_NUM + 1, vector<bool>(V_NUM + 1,false));

    while(T.size()!=V_NUM-1)
    {
        V[temp_v].visited == true;
        for (int i = 1; i <= V_NUM;i++)
        {
            Edge temp_e;
            if(E[temp_v][i]!=INT_MAX && !visited_e[temp_v][i])
            {
                temp_e.v1 = temp_v;
                temp_e.v2 = i;
                temp_e.weight = E[temp_v][i];

                Q.push(temp_e);
                visited_e[temp_v][i] = true;
                visited_e[i][temp_v] = true;//无向图
            }
        }

        while(true)
        {
            if(!make_Ring(Q.top()))
            {
                T.push(Q.top());
                temp_v = Q.top().v2;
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