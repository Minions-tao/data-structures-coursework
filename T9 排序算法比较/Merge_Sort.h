#ifndef MERGE_SORT_H
#define MERGE_SORT_H

#include <iostream>
#include <vector>
using namespace std;

void Merge(vector<int> &data_array, int left, int mid, int right);
void Merge_Sort(vector<int> &data_array, int left, int right);

//PS:Main里调用的时候，Merge_Sort()的left传0，right传data_array.size()-1

#endif