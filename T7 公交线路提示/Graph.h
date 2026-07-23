#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
using namespace std;

struct Vertex
{
    int ID;
    int distance;
    int last_v_ID;
    int status;
    //vector<int> belong_lines;

    friend bool operator<(Vertex v1, Vertex v2) { return v1.distance > v2.distance; };
};

extern int V_NUM;
extern vector<Vertex> V;//储存顶点信息
extern vector< vector<int> > E;//邻接矩阵(下标与V的下标完全对应)

int Find_Index(int ID);
void Load_Graph();
void Add_Line(int line_ID);
void Delete_Line(int line_ID);
void Print_Path(int last_ID);
bool BFS(int start_ID, int end_ID);

#endif