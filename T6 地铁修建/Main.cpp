#include <iostream>
#include <vector>
#include <fstream>
#include <queue>
using namespace std;

struct Vertex
{
    int name;
    int status;//用于DFS
    int distance;
    bool visited;//用于判断环

    friend bool operator<(Vertex v1, Vertex v2){return v1.distance < v2.distance;}//优先队列为大顶堆
};

struct Edge
{
    int v1;
    int v2;
    float weight;

    friend bool operator<(Edge e1, Edge e2){return e1.weight > e2.weight;}//优先队列为小顶堆  
};

int V_NUM;
int E_NUM;
vector<Vertex> V;
vector< vector<int> > E;

void Load_Graph(string filename);
bool is_Connected(int v1, int v2);
bool make_Ring(Edge e);
bool Clear_Status();
int Prim(int start, int end);

int main()
{
    int min_time(0);
    Load_Graph("Data.txt");

    min_time = Prim(1, V_NUM);

    cout << min_time;

    getchar();
    return 0;
}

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
    E.resize(V_NUM + 1, vector<int>(V_NUM + 1,INT_MAX));

    for (int i = 1; i <= V_NUM;i++)
        V[i].name = i;//数组下标对应顶点编号

    file >> E_NUM;
    for (int i = 0; i < E_NUM;i++)
    {
        int v1, v2;
        int weight;

        file >> v1;
        file >> v2;
        file >> weight;
        E[v1][v2] = E[v2][v1] = weight;//无向图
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

int Prim(int start,int end)
{
    priority_queue<Edge> Q;
    queue<Edge> T;//最小生成树
    vector< vector<bool> > visited_e;//记录边是否被访问过
    int temp_v(start);//随机选一个点作为开始
    int min_time(0);

    visited_e.resize(V_NUM + 1, vector<bool>(V_NUM + 1,false));

    while(true)
    {
        V[temp_v].visited == true;

        if(temp_v==end)
            return min_time;

        if(T.size()==V_NUM-1)
            return min_time;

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
                if(Q.top().weight>min_time)
                    min_time = Q.top().weight;//找到最小生成树里最大的一条边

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
}