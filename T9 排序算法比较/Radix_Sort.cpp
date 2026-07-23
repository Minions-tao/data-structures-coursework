#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int Digit(vector<int> data_array)
{
    int max_num(0),digit(0);

    for (int i = 0; i < data_array.size();i++)
    {
        if(data_array[i]>max_num)
            max_num = data_array[i];
    }//遍历数组，找到待排序数组中最大的数值
 
    while(max_num!=0)//只剩最高位后，整除10就会是0
    {
        digit++;
        max_num/=10;//通过整除的特性，逐个减少整数的位数
    }

    return digit;
}

void Radix_Sort(vector<int> &data_array)
{
    int radix(1),digit(Digit(data_array));

    for (int k = 1; k <= digit; k++)
    {
        vector< queue<int> > Q;
        Q.resize(10);//0~9各对应一个队列

        radix *= 10;

        for (int i = 0; i < data_array.size();i++)
        {
            int num = (data_array[i] % radix) / (radix / 10);//按位提取数字
            Q[num].push(data_array[i]);//按位数值放入队列
        }

        data_array.clear();

        for (int i = 0; i < 10;i++)
        {
            while(!Q[i].empty())
            {
                data_array.push_back(Q[i].front());
                Q[i].pop();
            }
        }//重新收集个各队列元素
    }
}

