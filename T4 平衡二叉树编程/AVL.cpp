#include "AVL.h"

void Create_AVL(Tree_Node *&root)
{
    for (int i = 1; i < data.size();i++)
        AVL_Insert(root, data[i]);
    //PS:从第二个数开始，根节点不用再插入了
}

void Left_Rotate(Tree_Node *&node)
{
    if(node->rchild->lchild!=NULL)
    {//冲突的左孩变右孩
        Tree_Node *temp = node->rchild->lchild;
        node->rchild->lchild = node;

        if(node->parent==node)//根节点左旋
            node->rchild->parent = node->rchild;
        else//内点左旋
        {
            if(node->parent->lchild==node)
                node->parent->lchild = node->rchild;
            else
                node->parent->rchild = node->rchild;

            node->rchild->parent = node->parent;
        } 

        node->parent = node->rchild;
        node->rchild = temp;
        temp->parent = node;
    }

    else
    {
        node->rchild->lchild = node;

        if(node->parent==node)//根节点左旋
            node->rchild->parent = node->rchild;
        else//内点左旋
        {
            if(node->parent->lchild==node)
                node->parent->lchild = node->rchild;
            else
                node->parent->rchild = node->rchild;

            node->rchild->parent = node->parent;
        } 
        
        node->parent = node->rchild;
        node->rchild = NULL;
    }

    node = node->parent;//防止根节点被旋转走以后找不到新的根节点
}


void Right_Rotate(Tree_Node *&node)
{
    if(node->lchild->rchild!=NULL)
    {//冲突的右孩变左孩
        Tree_Node *temp = node->lchild->rchild;
        node->lchild->rchild = node;

        if(node->parent==node)//根节点右旋
            node->lchild->parent = node->lchild;
        else//内点右旋
        {
            if(node->parent->lchild==node)
                node->parent->lchild = node->lchild;
            else
                node->parent->rchild = node->lchild;

            node->lchild->parent = node->parent;
        } 

        node->parent = node->lchild;
        node->lchild = temp;
        temp->parent = node;
    }

    else
    {
        node->lchild->rchild = node;

        if(node->parent==node)//根节点右旋
            node->lchild->parent = node->lchild;
        else//内点右旋
        {
            if(node->parent->lchild==node)
                node->parent->lchild = node->lchild;
            else
                node->parent->rchild = node->lchild;

            node->lchild->parent = node->parent;
        } 
        
        node->parent = node->lchild;
        node->lchild = NULL;
    }

    node = node->parent;//防止根节点被旋转走以后找不到新的根节点

}


int Get_BalanceFactor(Tree_Node *node)
{
    int left_height(0), right_height(0);

    if(node->lchild!=NULL)
        left_height = Get_Height(node->lchild);

    if(node->rchild!=NULL)
        right_height = Get_Height(node->rchild);

    return left_height - right_height;
}


void Balancing_adjust(Tree_Node *&node)
{
    if(Get_BalanceFactor(node)==2 && Get_BalanceFactor(node->lchild)==1)
    {//LL型失衡
        Right_Rotate(node);
    }

    else if(Get_BalanceFactor(node)==-2 && Get_BalanceFactor(node->rchild)==-1)
    {//RR型失衡
        Left_Rotate(node);
    }

    else if(Get_BalanceFactor(node)==2 && Get_BalanceFactor(node->lchild)==-1)
    {//LR型失衡
        Tree_Node *temp(node->lchild);

        Left_Rotate(temp);
        Right_Rotate(node);

        //PS:这里不能直接把node的孩子传给函数，要拷贝一份
        //Left_Rotate函数是引用传入，函数内"node->parent->rchild = node->lchild;"可能会出现意想不到的内存错误
        //因为传进去的如果是node->lchild,那函数内的node->parent->rchild和node就变成了同一个指针变量
    }

    else if(Get_BalanceFactor(node)==-2 && Get_BalanceFactor(node->rchild)==1)
    {//RL型失衡
        Tree_Node *temp(node->rchild);

        Right_Rotate(temp);
        Left_Rotate(node);

        //同理LR型，要拷贝一份再传给函数
    }
}


void AVL_Insert(Tree_Node *&root, int data)
{
    Tree_Node *p(NULL);
    bool balance(true);

    BST_Insert(root, data);

    p = Search_Node(root, data);
    p = p->parent->parent;//分析可知，插入节点后失衡节点至少在p的两代之前

    while(true)
    {
        int balance_factor = Get_BalanceFactor(p);

        if(abs(balance_factor)>1)
        {
            balance = false;
            break;//找到距离插入节点最近的失衡节点
        }
        //插入节点后如果导致多个祖先节点失衡，只需调整距离插入节点最近的失衡节点，其他节点会自然平衡

        if(p==root)
            break;

        p = p->parent;
    }

    if(!balance)
    {
        Balancing_adjust(p);

        if(p->parent==p)
            root = p;//如果根节点被调整，要更新一下根节点
    }

}


bool AVL_Delete(Tree_Node *&root, int data)
{
    Tree_Node *p(NULL);
    bool balance(true);

    p = Search_Node(root, data);
    if(p==NULL)
        return false;//删除失败

    p = p->parent;
    BST_Delete(root, data);

    while(true)
    {
        int balance_factor = Get_BalanceFactor(p);

        if(abs(balance_factor)>1)
            balance = false;

        if(!balance)
        {
            Balancing_adjust(p);

            if(p->parent==p)
                root = p;//如果根节点被调整，要更新一下根节点
        }

        if(p==root)
            break;

        p = p->parent;
    }
    //删除节点后需要依次对每个祖先检查并调整

    return true;//删除成功
}