#include <iostream>
#include <vector>
using namespace std;

void Insertion_Sort(vector<int> &data_array)
{
    for (int i = 1; i < data_array.size();i++)
    {
        for (int j = i; j > 0 && data_array[j] < data_array[j - 1];j--)
            swap(data_array[j], data_array[j - 1]);//交换相当于先把原来元素后移，再把当前元素插入到它前面
    }
}