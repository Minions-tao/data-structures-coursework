#include <iostream>
#include <vector>
using namespace std;

#include "Selection_Sort.h"

void Hell_Sort(vector<int> &data_array)
{
    int d(data_array.size() / 2);//增量(同时也是组数)

    while(d>=1)
    {
        vector< vector<int> > d_groups;

        for (int i = 0; i < d;i++)
        {
            vector<int> partitions;
            d_groups.push_back(partitions);
        }

        for (int i = 0; i < data_array.size();i++)
            d_groups[i % d].push_back(data_array[i]);

        for (int i = 0; i < d;i++)
            Selection_Sort(d_groups[i]);

        for (int i = 0; i < d;i++)
        {
            int pos = i;
            for (int j = 0; j < d_groups[i].size();j++)
            {
                data_array[pos] = d_groups[i][j];
                pos += d;
            }
        }

        d /= 2;
    }
}