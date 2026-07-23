#include <iostream>
#include <vector>
using namespace std;

void Merge(vector<int> &data_array,int left,int mid,int right)
{
    vector<int> temp;//temp用于归并排序，选出来的结果往原来的data_array里面放

    temp.resize(data_array.size());

    for (int k = left; k <= right;k++)
        temp[k] = data_array[k];

    int i = left;
    int j = mid + 1;

    for (int k = left; k <= right;k++)
    {
        if(i>mid)
        {
            data_array[k] = temp[j];
            j++;
            continue;
        }
        
        if(j>right)
        {
            data_array[k] = temp[i];
            i++;
            continue;
        }
           
    //-----------------------------------如果有其中哪一边数字先排完了，那就把另外一边直接全部复制过来
    //-----------------------------------PS：由于递归的原因，Merge的两个序列始终都会是有序的

        if (temp[i] < temp[j])
        {
            data_array[k] = temp[i];
            i++;
        }

        else
        {
            data_array[k] = temp[j];
            j++;
        }

    //-----------------------------------循环主体

    }

}


void Merge_Sort(vector<int> &data_array,int left,int right)
{
    if(left==right)//划分到只剩下一个元素
        return;

    int mid = (left + right) / 2;

    Merge_Sort(data_array, left, mid);

    Merge_Sort(data_array, mid + 1, right);

    Merge(data_array, left, mid, right);
}