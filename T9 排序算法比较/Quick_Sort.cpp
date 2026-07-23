#include <iostream>
#include <vector>
#include <utility>
using namespace std;

int Find_Pivot(int low,int high)
{
    return (low + high) / 2;
}

int Split(vector<int> &data_array,int low,int high,int pivot_val)
{
    while(low<=high)
    {
        while(low<=high && data_array[low]<=pivot_val)
            low++;
        
        while(low<=high && data_array[high]>pivot_val)
            high--;

        if(low<high && data_array[low]>data_array[high])
            swap(data_array[low], data_array[high]);
    }

    return low;
}

void Quick_Sort(vector<int> &data_array,int low,int high)
{
    if(low<high)//low=high代表只有一个元素,low>high代表没有元素
    {
        int pivot_index = Find_Pivot(low, high);//原来pivot的位置
        int pivot_val = data_array[pivot_index];

        swap(data_array[pivot_index], data_array[high]);//把pivot值暂时放到最后

        pivot_index = Split(data_array, low, high - 1, pivot_val);//找到分裂后pivot的位置

        swap(data_array[pivot_index], data_array[high]);//将pivot值归位

        Quick_Sort(data_array, low, pivot_index - 1);
        Quick_Sort(data_array, pivot_index + 1, high);//对pivot的左右两边分别递归调用快速排序
    }
}