#include <iostream>
#include <vector>
#include <utility>
using namespace std;

void Max_Heapify(vector<int> &data_array,int start,int end)
{
    int parent = start;
    int child = parent * 2 + 1;//这里代表左孩子，右孩子是child+1

    while(child<=end)//循环判断是否超出范围看左孩子就行，因为完全二叉树的末尾不一定有右孩子，但一定会有左孩子
    {
        if(child+1<=end && data_array[child]<data_array[child+1])
            child++;//在左右孩子中选择更大的一个
        
        //"child+1<=end":如果右孩子超出范围（即没有右孩子）,则child直接保留为左孩子

        if(data_array[parent]>data_array[child])
            return;//不需要调整，直接返回

        else
        {
            swap(data_array[parent], data_array[child]);
            parent = child;//这次调整后，将父节点设置为交换过去的节点，以便下一次循环检查调整之后是否破坏了它下面原来已有的大顶堆
            child = parent * 2 + 1;
        }
    }
}


void Heap_Sort(vector<int> &data_array)
{
    for (int i = data_array.size() / 2 - 1; i >= 0;i--)//i的起始值是第一个非叶子节点的位置
        Max_Heapify(data_array, i, data_array.size() - 1);
    //从最后一个非叶子节点开始不断向上调整，这是建堆的过程

    for (int i = data_array.size() - 1; i > 0;i--)//i>0:后面的元素都排好以后，第一个元素就不用再排了
    {
        swap(data_array[0], data_array[i]);//每次把堆顶(当前讨论范围内的最大值)放到堆的最后
        Max_Heapify(data_array, 0, i - 1);
        //第一次建好堆之后，除了最上面的堆，下面的都已经是大顶堆了，故每次start设为0，调整一次最上面的堆就可以了
        //每次调整，i都会不断--，即上一次排好序的数不再参与下一次的调整
    }
}