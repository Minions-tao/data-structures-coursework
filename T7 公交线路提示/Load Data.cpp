#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

#include "Load Data.h"

vector< vector<int> > Data;

void Load_Data(string filename)
{
    fstream file;
    int count(0);

    file.open(filename, ios::in);
    if(file.fail())
    {
        cout << filename << " open error in function:Load_Data()" << endl;
        getchar();
        exit(0);
    }

    Data.resize(count + 1);
    while(!file.eof())
    {
        int line_ID;
        int in_line_ID;
        int station_ID;

        file >> line_ID;
        file >> in_line_ID;
        file >> station_ID;

        if(line_ID==count)
            Data[line_ID].push_back(station_ID);

        else
        {
            count=line_ID;
            Data.resize(count + 1);
            Data[line_ID].push_back(station_ID);
        }    
    }


    file.close();
}