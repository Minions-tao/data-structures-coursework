#ifndef QUICK_SORT_H
#define QUICK_SORT_H

#include <iostream>
#include <vector>
using namespace std;

int Find_Pivot(int low, int high);
int Split(vector<int> &data_array, int low, int high, int pivot_val);
void Quick_Sort(vector<int> &data_array, int low, int high);

//PS1:Main中调用Quick_Sort时，low传0，high传data_array.size()-1
//PS2:此处Find_Pivot选择low和high的中间位置(也可以随机采用其他位置)

#endif
