#include <iostream>
#include <vector>
#include <queue>
using namespace std;

#include "Load Data.h"
#include "Graph.h"
#include "Minimum Transfer.h"

vector< vector<int> > Subsets(vector<int> nums)
{
    int n = nums.size();
    vector< vector<int> > ans;
    for (int binary_string = 0; binary_string < (1 << n);binary_string++)
    {//子集的每个元素都有选和不选两种情况，用二进制串每一位的0和1表示
        vector<int> subset;
        for (int i = 0; i < n;i++)//遍历二进制串的每一位
        {
            if(binary_string & (1<<i))
                subset.push_back(nums[i]);//如果这一位是1，则把这个数字放到子集中
        }
        ans.push_back(subset);
    }
    return ans;
}

void Minimum_Transfer(int start_ID,int last_ID)
{
    int index1(Find_Index(start_ID)), index2(Find_Index(last_ID));
    vector< vector<int> > lines_group;
    vector<int> nums;
    int count(0);

    for (int i = 0; i < Data.size();i++)
    {
        if(!Data[i].empty())
        {
            nums.push_back(i);//记录下所有图中线路的编号
            count++;
        }
    }

    lines_group = Subsets(nums);

    for (int lines_num = 1; lines_num <= count;lines_num++)
    {//线路的大小要递增
        for (int i = 0; i < lines_group.size() ;i++)
        {
            if(lines_group[i].size()==lines_num)
            {
                for (int j = 0; j < lines_group[i].size();j++)
                    Add_Line(lines_group[i][j]);

                if(BFS(start_ID,last_ID))
                {
                    cout << "The minimum transfer path is:" << endl;
                    Print_Path(last_ID);

                    for (int j = 0; j < lines_group[i].size();j++)
                        Delete_Line(lines_group[i][j]);//复原

                    return;
                }

                else
                {
                    for (int j = 0; j < lines_group[i].size();j++)
                        Delete_Line(lines_group[i][j]);//复原
                }
            }
        }
    }

    cout << "Could not find route!" << endl;
    getchar();
    getchar();
    exit(0);
}