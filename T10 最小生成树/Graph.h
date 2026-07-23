#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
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

extern int V_NUM;
extern int E_NUM;
extern vector<Vertex> V;//顶点集合
extern vector< vector<float> > E;//邻接矩阵


void Load_Graph(string filename);
bool is_Connected(int v1, int v2);//通过DFS判断两点是否连通
bool make_Ring(Edge e);//判断是否产生环
bool Clear_Status();//清空所有顶点的status信息

#endif