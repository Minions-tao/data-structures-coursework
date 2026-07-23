#include "Tree Node.h"

const int NODE_LEN = sizeof(Tree_Node);

Tree_Node::Tree_Node()
{
    keynum = 0;

    parent = this;//父亲节点初始化为这个节点自身(即默认为根节点)

    key.resize(m + 2, INT_MAX);
    key[0] = INT_MIN;
    //索引0置空,这样可以让最左边那个左子树的child索引是0,且数值置为INT_MIN，便于之后插入保持有序
    //暂时没有存放数据的位置置为INT_MAX;
    //+1是多留一个空位，防止上溢出且暂未处理的情况

    child.resize(m, NULL);
    //所有指针先置为NULL;
    //m是因为子树(分支)数量就等于阶数

    record = -1;//置为无效值
}

void Key_Insert(Tree_Node *node,int data)
{
    int i(0);

    node->keynum++;
    node->key[node->keynum] = data;
    for (i = node->keynum; i >= 1 && node->key[i] < node->key[i - 1]; i--)
    {
        swap(node->key[i], node->key[i - 1]);//交换相当于先把原来元素后移，再把当前元素插入到它前面
        node->child[i] = node->child[i-1];//子树位置随之后移
        
        if(node->child[i-1]!=NULL)
            node->child[i - 1]->record++;
    }
    //此处利用了插入排序的思想，先把要插入的data放到最后，再不断向前插入
    
    node->child[i] = NULL;//插入后右边空出来的那一个子树位置暂时置空
}

Tree_Node* Key_Delete(Tree_Node *node,int data,bool direction)
{
    int i(0);

    for (i = 1; i <= node->keynum;i++)
    {
        if(node->key[i]==data)
        {
            for (int j = i; j < node->keynum;j++)
                node->key[j] = node->key[j + 1];

            node->key[node->keynum] = INT_MAX;

            break;
        }
    }

    if(direction==0)
    {
        Tree_Node *temp(NULL);
        temp = node->child[i - 1];

        for (int j = i - 1; j < node->keynum; j++)
        {
            node->child[j] = node->child[j + 1];
            if(node->child[j+1]!=NULL)
                node->child[j + 1]->record--;
        }

        node->child[node->keynum] = NULL;
        node->keynum--;

        return temp;
    }

    else if(direction==1)
    {
        Tree_Node *temp(NULL);
        temp = node->child[i];

        for (int j = i ; j < node->keynum; j++)
        {
            node->child[j] = node->child[j + 1];
            if(node->child[j+1]!=NULL)
                node->child[j + 1]->record--;
        }

        node->child[node->keynum] = NULL;
        node->keynum--;

        return temp;
    }

    //除非删除的是最左边的关键字，这时返回左边子树；其余情况一律返回右边子树
    //因为考虑到合并操作都是父亲向左下移，和右边子树合并
    //作为兄弟上移时，最左边的子树会被转移到它左边的兄弟身上，所以返回左子树
    //问：如果合并操作也在最左边呢，那不就要返回右子树了吗？
}


void Break(Tree_Node *&node)
{
    int break_index = ceil(static_cast<double>(m) / 2.0);

    if(node->parent==node)
    {//根节点溢出
        int up = node->key[break_index];//要上移的元素
        Tree_Node *temp = Key_Delete(node, up, 1);//脱离右子树

        Tree_Node *new_root;
        new_root = new Tree_Node;
        node->parent = new_root;

        Tree_Node *new_node;
        new_node = new Tree_Node;
        new_node->parent = node->parent;

        for (int i = break_index; node->key[i] !=INT_MAX ;)
        {//分裂
            int store = node->key[i];
            Tree_Node* temp2 = Key_Delete(node, store,1);
            Key_Insert(new_node, store);
            new_node->child[new_node->keynum] = temp2;
            if(temp2!=NULL)
            {
                temp2->parent = new_node;
                temp2->record = new_node->keynum;
            }
        }
        new_node->child[0] = temp;
        if(temp!=NULL)
        {
            temp->parent = new_node;
            temp->record = 0;
        }

        Key_Insert(new_root, up);//上移

        new_root->child[0] = node;
        node->record = 0;
        new_root->child[1] = new_node;
        new_node->record = 1;
    }

    else
    {
        int up = node->key[break_index];//要上移的元素
        Tree_Node *temp = Key_Delete(node, up, 1);//脱离右子树

        Tree_Node *new_node;
        new_node = new Tree_Node;
        new_node->parent = node->parent;

        for (int i = break_index; node->key[i] !=INT_MAX ;)
        {//分裂
            int store = node->key[i];
            Tree_Node* temp2 = Key_Delete(node, store,1);
            Key_Insert(new_node, store);
            new_node->child[new_node->keynum] = temp2;
            if(temp2!=NULL)
            {
                temp2->parent = new_node;
                temp2->record = new_node->keynum;
            }
        }
        new_node->child[0] = temp;
        if(temp!=NULL)
        {
            temp->parent = new_node;
            temp->record = 0;
        }

        Key_Insert(node->parent, up);//上移
        
        node->parent->child[node->record + 1] = new_node;
        new_node->record = node->record + 1;
    }

    node = node->parent;
}

int Find_Index(Tree_Node *node, int data)
{
    for (int i = 0; i <= node->keynum;i++)
    {
        if(node->key[i]==data)
            return i;//查找成功
    }

    return -1;//查找失败
}

void Key_Replace(Tree_Node* node,int target,int data)
{
    int index = Find_Index(node,target);
    node->key[index] = data;
}

bool is_Leaf(Tree_Node* node)
{
    bool check(true);

    for (int i = 0; i < node->keynum;i++)
    {
        if(node->child[i]!=NULL)
            check = false;
    }

    return check;
}