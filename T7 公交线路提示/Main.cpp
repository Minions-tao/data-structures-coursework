#include <iostream>
using namespace std;

#include "Load Data.h"
#include "Graph.h"
#include "Minimum Transfer.h"
#include "Minimum Station.h"

int main()
{
    int station1_ID(0), station2_ID(0);

    Load_Data("Test1.txt");
    Load_Graph();

    /*for (int i = 0; i < V.size();i++)
    {
        if(V[i].belong_lines.size()>=2)
        {
            cout << V[i].ID << endl;
        }
    }*/

    cout << "Please enter two stations' ID which you want to find the route:" << endl;
    cout << "station1:";
    cin >> station1_ID;
    cout << "station2:";
    cin >> station2_ID;

    Minimum_Transfer(station1_ID, station2_ID);
    getchar();//缓冲回车

    Minimum_Station(station1_ID, station2_ID);
    getchar();//缓冲回车


    getchar();
    return 0;
}

/*
测试数据；
最少转车路线：
1942, 5735---同一条线路
1284, 5927---既可以通过1次转车，从0号线转到1号线；也可以不转车，直接从14号线抵达，程序选择了转车次数更少的那个
*/

