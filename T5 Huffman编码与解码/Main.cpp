#include <iostream>
#include <fstream>
#include <malloc.h>
using namespace std;

struct Tree_Node
{
    long int weight;//权重
    char data;//节点名称
    Tree_Node *lchild;
    Tree_Node *rchild;
};

struct Queue_Elem
{
    Tree_Node *data;
    Queue_Elem *next;
};

class Priority_Queue
{
    private:
        Queue_Elem *front; // 队首是表头，为空
        Queue_Elem *rear;  // 队尾是NULL的前一个结点
    public:
        Priority_Queue();
        void EnQueue(Tree_Node *);
        void DeQueue();
        Tree_Node *Get_Front();
        bool Empty();
        void Sort();
        ~Priority_Queue();
}; // 队列数据结构

class Stack
{
    private:
        int data[200];
        int top, base;
    public:
        Stack();                // 构造函数
        Stack(Stack &);         //拷贝构造
        void Pop();             // 出栈
        void Push(int); // 进栈
        int GetTop();
        bool Empty();
        ~Stack();
};

const int CHAR_NUM = 26 + 26;

void Create_Huffman_Tree(Priority_Queue &, Tree_Node *&);
void Huffman_Coding(Tree_Node *, Stack &,char);
char Huffman_Decoding(Tree_Node *, fstream &);

int main()
{
    fstream file1, file2, file3, file4, file5;
    char filename1[] = {"source.txt"};
    char filename2[] = {"Huffman.txt"};
    char filename3[] = {"code.dat"};
    char filename4[] = {"decode.txt"};
    char data;
    int count[CHAR_NUM]={0};
    Tree_Node *root_node(NULL),*temp_node(NULL);
    Priority_Queue queue;
    Stack code,copy;
    int i(0);

    file1.open(filename1, ios::in);
    if(file1.fail())
    {
        cout << filename1 << " open error in main!" << endl;
        getchar();
        exit(0);
    }

    while(!file1.eof())
    {
        data = file1.get();
        if(data>='a'&& data<='z')
            count[data - 'a']++;
        else if(data>='A'&& data<='Z')
            count[data - 'A' + 1 + 'z' - 'a']++;
    }

    file1.close();
    file1.clear();//重置文件流的状态，以便于下次调用

    //------------------------------遍历source.txt,统计每个字母出现的频率

    file2.open(filename2, ios::out);
    if(file2.fail())
    {
        cout << filename2 << " open error in main!" << endl;
        getchar();
        exit(0);
    }

    for (i = 0; i < CHAR_NUM;i++)
    {
        if(i<26)
        {
            data = 'a' + i;
            file2 << data << "'s frequency:" << count[i] << endl;

            temp_node = (Tree_Node*)malloc(sizeof(Tree_Node));
            temp_node->data = data;
            temp_node->weight = count[i];
            temp_node->lchild = temp_node->rchild = NULL;
            queue.EnQueue(temp_node);
        }
        else
        {
            data = 'A' + i - 26;
            file2 << data << "'s frequency:" << count[i] << endl;

            temp_node = (Tree_Node*)malloc(sizeof(Tree_Node));
            temp_node->data = data;
            temp_node->weight = count[i];
            temp_node->lchild = temp_node->rchild = NULL;
            queue.EnQueue(temp_node);
        }
    }

    file2 << endl;
    file2 << endl;

    //-------------------------------将字符出现次数的统计结果输入Huffman.txt
    //-------------------------------同时创建好节点并全部进队

    Create_Huffman_Tree(queue, root_node);

    for (i = 0; i < CHAR_NUM;i++)
    {
        if(i<26)
        {
            data = 'a' + i;
            file2 << data << "'s code:";

            Huffman_Coding(root_node, code, data);
            //这个code栈目前是反的，是从叶子节点到根节点的路径，输出的时候要反过来
            while(!code.Empty())
            {
                copy.Push(code.GetTop());
                code.Pop();
            }

            while(!copy.Empty())
            {
                file2 << copy.GetTop();
                copy.Pop();
            }

            file2 << endl;
        }
        else
        {
            data = 'A' + i - 26;
            file2 << data << "'s code:";

            Huffman_Coding(root_node, code, data);
            while(!code.Empty())
            {
                copy.Push(code.GetTop());
                code.Pop();
            }

            while(!copy.Empty())
            {
                file2 << copy.GetTop();
                copy.Pop();
            }

            file2 << endl;
        }
    }

    file2.close();
    file2.clear();
    //-------------------------------构建Huffman树，将字符编码输入Huffman.txt

    file1.open(filename1, ios::in);
    if(file1.fail())
    {
        cout << filename1 << " open error in main!" << endl;
        getchar();
        exit(0);
    }

    file3.open(filename3, ios::binary|ios::out);
    if(file3.fail())
    {
        cout << filename3 << " open error in main!" << endl;
        getchar();
        exit(0);
    }

    while(!file1.eof())
    {
        data = file1.get();
        Huffman_Coding(root_node, code, data);
        while(!code.Empty())
        {
            copy.Push(code.GetTop());
            code.Pop();
        }

        while(!copy.Empty())
        {
            file3 << copy.GetTop();
            copy.Pop();
        }
    }

    file1.close();
    file1.clear();

    file3.close();
    file3.clear();

    //-------------------------------给source.txt编码，写入code.dat

    file3.open(filename3, ios::binary|ios::in);
    if(file3.fail())
    {
        cout << filename3 << " open error in main!" << endl;
        getchar();
        exit(0);
    }

    file4.open(filename4, ios::out);
    if(file4.fail())
    {
        cout << filename4 << " open error in main!" << endl;
        getchar();
        exit(0);
    }

    while(!file3.eof())
    {
        data = Huffman_Decoding(root_node, file3);
        file4 << data;
    }

    file3.close();
    file3.clear();

    file4.close();
    file4.clear();
      
    //-------------------------------解码code.dat
    
    getchar();
    return 0;
}

void Create_Huffman_Tree(Priority_Queue &queue,Tree_Node* &root)
{
    Tree_Node *temp1(NULL), *temp2(NULL),*new_node(NULL);

    while(true)
    {
        temp1 = queue.Get_Front();
        queue.DeQueue();
        temp2 = queue.Get_Front();
        queue.DeQueue();

        new_node = (Tree_Node *)malloc(sizeof(Tree_Node));
        new_node->data = '0';//0代表Huffman树的中间节点
        new_node->weight = temp1->weight + temp2->weight;
        new_node->lchild = temp1;
        new_node->rchild = temp2;

        if(queue.Empty())
        {
            root = new_node;
            break;
        }

        queue.EnQueue(new_node);
    }  
}

void Huffman_Coding(Tree_Node *root,Stack &code,char c)
{//基于先序递归
    static bool find_c;//用来终止递归
    //out << root->data << "->"; // 输出这个节点

    find_c = false;

    if(root->data==c)//搜索到了要编码的字符
    {
        find_c = true;
        return;
    }

    if (root->lchild != NULL)
    {
        code.Push(0);//往左走是0
        Huffman_Coding(root->lchild, code,c); // 左子树是以左孩子作为根节点的一棵树
        if(find_c)
            return;
        code.Pop();//当访问完一个节点的左子树或右子树后，会执行 code.Pop(); 来移除当前节点，以便回溯到父节点，继续遍历其他子树
    }

    if (root->rchild != NULL)
    {
        code.Push(1);//往右走是1
        Huffman_Coding(root->rchild,code,c); // 右子树是以右孩子作为根节点的一棵树
        if(find_c)
            return;
        code.Pop();
    }
    //给栈类写一个拷贝构造函数
}

char Huffman_Decoding(Tree_Node*root,fstream &file)
{
    char code;
    Tree_Node *temp(root);

    while(true)
    {
        code = file.get();//在C++中，fstream对象的get()方法返回的是读取的字符的ASCII值。
        if(code=='0')
            temp = temp->lchild;
        else
            temp = temp->rchild;

        if(temp->lchild==NULL && temp->rchild==NULL)//Huffman树的叶子节点是编码的字符
            return temp->data;
    }

}

Priority_Queue::Priority_Queue()
{
    front = rear = (Queue_Elem *)malloc(sizeof(Queue_Elem));
    rear->next = NULL;
}

void Priority_Queue::EnQueue(Tree_Node *node)
{
    Queue_Elem *temp;
    temp = (Queue_Elem *)malloc(sizeof(Queue_Elem));
    temp->data = node;
    temp->next = NULL;
    rear->next = temp;
    rear = temp;
    Sort();//优先队列：每次元素进队都要排序
}

void Priority_Queue::DeQueue()
{
    Queue_Elem *temp;
    if (front->next == rear)
    {
        temp = rear;
        rear = front;
        front->next = NULL;
        free(temp);
    } // 队中除表头外只有一个元素
    else
    {
        temp = front->next;
        front->next = temp->next;
        free(temp);
    } // 队中不止一个元素
}

Tree_Node *Priority_Queue::Get_Front()
{
    return front->next->data;
}

bool Priority_Queue::Empty()
{
    if (front->next == NULL)
        return true;
    else
        return false;
}

void Priority_Queue::Sort()
{
    Queue_Elem *former(NULL),*latter(NULL),*temp(NULL);
    Queue_Elem *front2(NULL);
 
    front2=(Queue_Elem*)malloc(sizeof(Queue_Elem));
 
    front2->next=NULL;
 
    //----------------------------新申请一个临时的头节点，用于储存排序后的链表(并把它的下一个节点置为空)
 
    while(front->next!=NULL)
    {
        latter=front->next;
        for(former=latter->next;former!=NULL;former=former->next)
        {
            if(latter->data->weight < former->data->weight)//这里的偏序关系决定是从小到大排还是从大到小排
            {
                latter=former;
            }            
        }//每次找出一个front当前是最值的数，取下来插到front2的表头
            
        temp=front;
        while(temp->next!=latter)
        {
            temp=temp->next;
        }//找到latter节点的前一个
 
        temp->next=latter->next;//把节点断开取下来
            
        latter->next=front2->next;//先让latter指向front2的下一个节点
        front2->next=latter;//再让front2指向cur
        
    }//插表头法+选择排序
 
    front->next=front2->next; 
    free(front2);//依然使用原来的头节点，把临时的头节点释放掉

    rear = front;
    while(rear->next!=NULL)
    {
        rear = rear->next;
    }//找到表尾的位置
}

Priority_Queue::~Priority_Queue()
{
    Queue_Elem *p1(front->next), *p2(front);
    while (p1 != NULL)
    { // 两个指针变量，一个在前面，一个在后面
        free(p2); // 释放前一个
        p2 = p1;  // p2借助p1的位置向前跳
        p1 = p1->next;
    }
    free(p2);
}

Stack::Stack()
{
    int i(0);
    top = 0;
    base = 0;
    for (i = 0; i < 200; i++)
    {
        data[i] = 0;
    }
}

Stack::Stack(Stack &obj)
{
    int i(0);
    for (i = 0; i < 200;i++)
        data[i] = obj.data[i];
    top = obj.top;
    base = obj.base;
}

void Stack::Pop()
{
    top--;
}

void Stack::Push(int num)
{
    data[top] = num;
    top++;
}

int Stack::GetTop()
{
    if (base == top)
    {
        cout << "This stack is empty!" << endl;
        return -1;
    }
    else
    {
        return data[top - 1];
    }
}

bool Stack::Empty()
{
    if (top == 0)
        return true;
    else
        return false;
}

Stack::~Stack()
{
    int i(0);
    for (i = 0; i < 200; i++)
    {
        data[i] = 0;
    }
}
