#include <iostream>
#include <stdlib.h>
using namespace std;
 
class stack_column
{
    private:
        int column[8];
        int top;
        int base;
 
    public:
        stack_column();
        void Pop(){top--;}
        void Push(){top++;}
        int GetTop(){return top;}
        void ClearStack();
};
 
class stack_row
{
    private:
        class stack_column row[8];
        int top;
        int base;
        int board[8][8];
 
    public:
        stack_row();
        void GoBack(){row[top-1].ClearStack();top--;}
        void GoForward(){top++;}
        int GetTop(){return top;}
        bool Put_Queen();
        bool Judge();
        void Show_Board();
        void Pop(){top--;}
};
 
int main()
{
    class stack_row checkerboard;
    bool check(true);
 
    checkerboard.GoForward();
    
    while(checkerboard.GetTop()-1 < 8)
    {
        check=checkerboard.Put_Queen();
 
        switch(check)
        {
            case false:
                checkerboard.GoBack();
                break;
 
            case true:
                checkerboard.GoForward();
                break;
        }
    }
 
    checkerboard.Pop();
 
    checkerboard.Show_Board();
    
    
    
    getchar();
    getchar();
    return 0;
}
 
stack_column::stack_column()
{
    int i(0);
 
    top=base=0;
 
    for(i=0;i<8;i++)
    {
        column[i]=0;
    }
}
 
void stack_column::ClearStack()
{
    while(top!=base)
    {
        Pop();
    }
}
 
stack_row::stack_row()
{
    int i(0),j(0);
    
    top=base=0;
 
    for(i=0;i<8;i++)
    {
        for(j=0;j<8;j++)
        {
            board[i][j]=0;
        }
    }
 
}
 
bool stack_row::Put_Queen()
{
    bool check(true);
 
    row[top-1].Push();
 
    while(row[top-1].GetTop()-1 < 8)
    {
        check=Judge();
        
        switch(check)
        {
            case true:
                return true;
                break;
 
            case false:
                row[top-1].Push();
                break;
        }
    }
 
    return false;
}
 
bool stack_row::Judge()
{
    int i(0);
 
    for(i=0;i<top-1;i++)
    {
        if(row[i].GetTop()==row[top-1].GetTop())
        {
            return false;
        }
        else if(top-1-i==abs( row[top-1].GetTop() - row[i].GetTop() ) )
        {
            return false;
        }
    }
    return true;
}
 
void stack_row::Show_Board()
{
    int i(0),j(0);
    
    while(top!=0)
    {
        board[row[top-1].GetTop()-1][top-1]=1;
        GoBack();
    }
 
    for(i=7;i>=0;i--)
    {
        for(j=0;j<8;j++)
        {
            cout<<board[i][j]<<" ";
        }
        cout<<endl;
    }
}
 

