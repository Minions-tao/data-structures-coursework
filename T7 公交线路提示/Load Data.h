#ifndef LAOD_DATA_H
#define LAOD_DATA_H

#include <iostream>
#include <vector>
using namespace std;

extern vector< vector<int> > Data;//行下标对应线路编号，每一行里的元素都是这条线路里的站点ID

void Load_Data(string filename);

#endif