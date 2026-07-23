#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
using namespace std;

#include "Selection_Sort.h"
#include "Bubble_Sort.h"
#include "Hell_Sort.h"
#include "Insertion_Sort.h"
#include "Quick_Sort.h"
#include "Merge_Sort.h"
#include "Heap_Sort.h"
#include "Radix_Sort.h"

struct Integer
{
    int val;
    int frequency;
};

const int samples_num = 10;
const int sample_size = 100000;

void Load_Data(string filename, vector<int> &data_array);
void Print_Array(vector<int> data_array);
void Generate_Sample();

int main()
{
    vector<int> data_array;
    vector<Integer> count_array;
    string filename = "Sample";
    string testname = "Sample4.txt";
    string countname = "Sample3.txt";
    fstream file;

    Generate_Sample();

    Load_Data(testname, data_array);

    /*cout << "Bubble_Sort Check:" << endl;
    Bubble_Sort(data_array);
    Print_Array(data_array);*/

    /*cout << "Hell_Sort Check:" << endl;
    Hell_Sort(data_array);
    Print_Array(data_array);*/

    /*cout << "Insertion_Sort Check:" << endl;
    Insertion_Sort(data_array);
    Print_Array(data_array);*/

    /*cout << "Quick_Sort Check:" << endl;
    Quick_Sort(data_array,0,data_array.size()-1);
    Print_Array(data_array);*/

    /*cout << "Merge_Sort Check:" << endl;
    Merge_Sort(data_array,0,data_array.size()-1);
    Print_Array(data_array);*/

    /*cout << "Heap_Sort Check:" << endl;
    Heap_Sort(data_array);
    Print_Array(data_array);*/

    /*cout << "Radix_Sort Check:" << endl;
    Radix_Sort(data_array);
    Print_Array(data_array);*/

    /*cout << "Selection_Sort Check:" << endl;
    Selection_Sort(data_array);
    Print_Array(data_array);*/

    //----------------------------------------------  ͬ 㷨    
    //PS:       ݹ ģ ϴ󣬽       Check1 ļ  У       һ   㷨 ͷſ   һ    ע ͼ   

    /*cout << "Insertion_Sort Check:" << endl;
    for (int i = 0; i < samples_num;i++)
    {
        string full_filename = filename + to_string(i + 1) + ".txt";
        Load_Data(full_filename, data_array);

        auto start = chrono::high_resolution_clock::now();
        Insertion_Sort(data_array);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> elapsed = end - start;
        cout << full_filename << ": " << elapsed.count() << " second" << endl;

        data_array.clear();
    }
    cout << endl;
    cout << endl;


    cout << "Hell_Sort Check:" << endl;
    for (int i = 0; i < samples_num;i++)
    {
        string full_filename = filename + to_string(i + 1) + ".txt";
        Load_Data(full_filename, data_array);

        auto start = chrono::high_resolution_clock::now();
        Hell_Sort(data_array);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> elapsed = end - start;
        cout << full_filename << ": " << elapsed.count() << " second" << endl;

        data_array.clear();
    }
    cout << endl;
    cout << endl;


    cout << "Bubble_Sort Check:" << endl;
    for (int i = 0; i < samples_num;i++)
    {
        string full_filename = filename + to_string(i + 1) + ".txt";
        Load_Data(full_filename, data_array);

        auto start = chrono::high_resolution_clock::now();
        Bubble_Sort(data_array);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> elapsed = end - start;
        cout << full_filename << ": " << elapsed.count() << " second" << endl;

        data_array.clear();
    }
    cout << endl;
    cout << endl;


    cout << "Quick_Sort Check:" << endl;
    for (int i = 0; i < samples_num;i++)
    {
        string full_filename = filename + to_string(i + 1) + ".txt";
        Load_Data(full_filename, data_array);

        auto start = chrono::high_resolution_clock::now();
        Quick_Sort(data_array,0,data_array.size()-1);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> elapsed = end - start;
        cout << full_filename << ": " << elapsed.count() << " second" << endl;

        data_array.clear();
    }
    cout << endl;
    cout << endl;
    
    
    cout << "Selection_Sort Check:" << endl;
    for (int i = 0; i < samples_num;i++)
    {
        string full_filename = filename + to_string(i + 1) + ".txt";
        Load_Data(full_filename, data_array);

        auto start = chrono::high_resolution_clock::now();
        Selection_Sort(data_array);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> elapsed = end - start;
        cout << full_filename << ": " << elapsed.count() << " second" << endl;

        data_array.clear();
    }
    cout << endl;
    cout << endl;


    cout << "Heap_Sort Check:" << endl;
    for (int i = 0; i < samples_num;i++)
    {
        string full_filename = filename + to_string(i + 1) + ".txt";
        Load_Data(full_filename, data_array);

        auto start = chrono::high_resolution_clock::now();
        Heap_Sort(data_array);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> elapsed = end - start;
        cout << full_filename << ": " << elapsed.count() << " second" << endl;

        data_array.clear();
    }
    cout << endl;
    cout << endl;


    cout << "Merge_Sort Check:" << endl;
    for (int i = 0; i < samples_num;i++)
    {
        string full_filename = filename + to_string(i + 1) + ".txt";
        Load_Data(full_filename, data_array);

        auto start = chrono::high_resolution_clock::now();
        Merge_Sort(data_array,0,data_array.size()-1);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> elapsed = end - start;
        cout << full_filename << ": " << elapsed.count() << " second" << endl;

        data_array.clear();
    }
    cout << endl;
    cout << endl;


    cout << "Radix_Sort Check:" << endl;
    for (int i = 0; i < samples_num;i++)
    {
        string full_filename = filename + to_string(i + 1) + ".txt";
        Load_Data(full_filename, data_array);

        auto start = chrono::high_resolution_clock::now();
        Radix_Sort(data_array);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> elapsed = end - start;
        cout << full_filename << ": " << elapsed.count() << " second" << endl;

        data_array.clear();
    }
    cout << endl;
    cout << endl;*/

    //---------------------------------------------------ͳ Ʋ ͬ 㷨    ʱ  
    //PS              ʱ  ϳ    ˴ ȫ  ע ͵           ĵ 

    count_array.resize(sample_size+1);
    Load_Data(countname, data_array);

    for (int i = 0; i < count_array.size();i++)
        count_array[i].val = i;//     ±       ֵ  Ӧ

    for (int i = 0; i < data_array.size();i++)
        count_array[data_array[i]].frequency++;//ͳ ƴ   

    for (int i = 0; i < count_array.size() - 1; i++)//ǰ 涼 ź  ˣ    һ   Զ   λ
    {
        for (int j = 0; j < count_array.size() - 1 - i; j++)// źõľͲ         
        {
            if(count_array[j].frequency >count_array[j+1].frequency )
                swap(count_array[j], count_array[j + 1]);
        }
    }//--------------ð     򣬶        ֵ Ƶ ʽ       

    file.open("Check2.txt", ios::out);
    if(file.fail())
    {
        cout << "Check2.txt open error in function:Main()" << endl;
        getchar();
        exit(0);
    }

    file << "Frequency Sort check :" << endl;
    cout << "Frequency Sort check :" << endl;

    for (int i = sample_size; i >= 0;i--)
        file << count_array[i].val << "'s frequency : " << count_array[i].frequency << endl;//     ִ    Ӷൽ     

    file.close();
    cout << "Done!" << endl;

    //--------------------------------------------------        

    getchar();
    return 0;
}

void Load_Data(string filename,vector<int> &data_array)
{
    fstream file;
    int temp;

    file.open(filename, ios::in);
    if(file.fail())
    {
        cout << filename << " open error in function:Load_Data()" << endl;
        getchar();
        exit(0);
    }

    for (int i = 0; i < sample_size;i++)
    {
        file >> temp;
        data_array.push_back(temp);
    }

    file.close();
}

void Print_Array(vector<int> data_array)
{
    fstream file;
    string filename = "Check1.txt";

    int i(0);

    file.open(filename, ios::out);

        if (file.fail()) 
        {
            cout << filename << " open error in function:Generate_Random()" << endl;
            getchar();
            exit(0);
        }

    for (i = 0; i < data_array.size();i++)
        file << data_array[i]<<endl;

    file.close();

    cout << "Done!" << endl;
}

void Generate_Sample() 
{
    fstream file;
    char filename[] = {"Sample"};
    vector<int> data_array;

    srand(time(0));

    for (int i = 0; i < samples_num; ++i) 
    {
        string full_filename = filename + to_string(i + 1) + ".txt";

        file.open(full_filename, ios::out);

        if (file.fail()) 
        {
            cout << full_filename << " open error in function:Generate_Random()" << endl;
            getchar();
            exit(0);
        }

        
        if(i==0)
        {
            for (int j = 1; j <= 100000;j++)
                data_array.push_back(j);//  һ          
        }
        
        else if(i==1)
        {
            for (int j = 100000; j > 0;j--)
                data_array.push_back(j);// ڶ           
        }
        
        else
        {
            for (int j = 0; j < sample_size; ++j) 
                data_array.push_back(rand());//        Ϊ     
        }

        for (int j = 0; j < sample_size; ++j) 
            file << data_array[j] <<endl;//    д   ļ 

        file.close();
        file.clear();

        data_array.clear();
    }
}
