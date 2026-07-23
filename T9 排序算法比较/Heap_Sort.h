#ifndef HEAP_SORT_H
#define HEAP_SORT_H

#include <iostream>
#include <vector>
using namespace std;

void Max_Heapify(vector<int> &data_array, int start, int end);
void Heap_Sort(vector<int> &data_array);

//PS:Max_Heapify函数的作用是调整单个一处大顶堆，并且如果这次调整破坏了原有的其他大顶堆，它会继续向下修复。
//start代表这一处大顶堆的堆顶，end代表还未排好序的最后一个完全二叉树的节点

#endif