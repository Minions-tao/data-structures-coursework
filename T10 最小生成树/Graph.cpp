#include <iostream>
#include <vector>
#include <fstream>
#include <queue>
using namespace std;

#include "Graph.h"

int V_NUM;
int E_NUM;
vector<Vertex> V;
vector< vector<float> > E;


void Load_Graph(string filename)
{
    fstream file;

    file.open(filename, ios::in);
    if(file.fail())
    {
        cout << filename << " open error in main!" << endl;
        getchar();
        exit(0);
    }

    file >> V_NUM;
    V.resize(V_NUM + 1);
    E.resize(V_NUM + 1, vector<float>(V_NUM + 1,INT_MAX));

    for (int i = 0; i < V_NUM;i++)
    {
        int name;
        file >> name;
        V[name].name = name;//数组下标对应顶点编号
    }

    file >> E_NUM;
    for (int i = 0; i < E_NUM;i++)
    {
        int v1, v2;
        float weight;

        file >> v1;
        file >> v2;
        file >> weight;
        E[v1][v2] = E[v2][v1] = weight;
    }

    file.close();
}

bool is_Connected(int v1,int v2)
{
    priority_queue<Vertex> Q;
    Vertex temp;
    Q.push(V[v1]);
    V[v1].status = 1;

    while(!Q.empty())
    {
        temp = Q.top();
        
        if(temp.name==v2)
            return true;

        V[temp.name].status = 2;
        //cout << temp.name << "->";
        Q.pop();

        for (int i = 1; i <= V_NUM;i++)
        {
            if(E[temp.name][i]!=INT_MAX && V[i].status!=2)
            {
                if(V[i].status==0)
                {
                    V[i].status = 1;
                    V[i].distance = temp.distance + 1;
                    Q.push(V[i]);
                }
                else if(V[i].status==1)
                {
                    if(temp.distance + 1 > V[i].distance)
                        V[i].distance = temp.distance + 1; 
                }
            }
        }

    }

    return false;
}

bool make_Ring(Edge e)
{
    bool check(false);

    if (V[e.v1].visited && V[e.v2].visited && is_Connected(e.v1,e.v2))
    {
        check = true;
        Clear_Status();
    }

    return check;
}

bool Clear_Status()
{
    for (int i = 1; i <= V_NUM;i++)
        V[i].status = 0;
}
