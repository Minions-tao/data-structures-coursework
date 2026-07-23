#include <iostream>
#include <vector>
#include <utility>
using namespace std;

void Bubble_Sort(vector<int> &data_array)
{
    int i(0), j(0);

    for (i = 0; i < data_array.size() - 1; i++)//前面都排好了，最后一个自动归位
    {
        for (j = 0; j < data_array.size() - 1 - i; j++)//排好的就不用再排了
        {
            if(data_array[j]>data_array[j+1])
                swap(data_array[j], data_array[j + 1]);
        }
    }
}