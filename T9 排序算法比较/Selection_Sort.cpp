#include <iostream>
#include <vector>
#include <utility>
using namespace std;

void Selection_Sort(vector<int> &data_array)
{
    int i(0),j(0),pos(0);

    for (i = 0; i < data_array.size();i++)
    {
        for (j = i+1,pos=i; j < data_array.size();j++)
        {
            if(data_array[j]<data_array[pos])
                pos = j;
        }
        swap(data_array[i], data_array[pos]);
    }
}