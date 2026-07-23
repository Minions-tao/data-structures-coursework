#include "BST.h"
const int NODE_LEN = sizeof(Tree_Node);


void Create_BST(Tree_Node* root)
{
    for (int i = 1; i < data.size();i++)
        BST_Insert(root, data[i]);
    //PS:从第二个数开始，根节点不用再插入了
}


void BST_Insert(Tree_Node *root, int data)
{
    if (root->data <= data) // 把相等的情况归为向右走
    {// go to right child
        if (root->rchild != NULL)
            BST_Insert(root->rchild, data);
        else
        {
            Tree_Node *temp(NULL);

            temp = (Tree_Node *)malloc(NODE_LEN);
            temp->parent = root;
            temp->lchild = temp->rchild = NULL;
            temp->data = data;
            root->rchild = temp;
        }
    }

    else if (root->data > data)
    {// go to left child
        if (root->lchild != NULL)
            BST_Insert(root->lchild, data);
        else
        {
            Tree_Node *temp(NULL);

            temp = (Tree_Node *)malloc(NODE_LEN);
            temp->parent = root;
            temp->lchild = temp->rchild = NULL;
            temp->data = data;
            root->lchild = temp;
        }
    }
}


bool BST_Delete(Tree_Node *&root,int data)
{
    if(root->data==data)
    {
        if(root->lchild==NULL && root->rchild==NULL)//叶子节点
        {
            free(root);
            root = NULL;//这里修改了指针指向的内存位置，指针要用引用传递
        }

        else if(root->lchild!=NULL && root->rchild==NULL)//只有左子树
        {
            if(root->parent->rchild==root)
            {
                root->parent->rchild = root->lchild;
                free(root);
                root = NULL;
            }
            else
            {
                root->parent->lchild = root->lchild;
                free(root);
                root = NULL;
            }
        }

        else if(root->lchild==NULL && root->rchild!=NULL)//只有右子树
        {
            if(root->parent->rchild==root)
            {
                root->parent->rchild = root->rchild;
                free(root);
                root = NULL;
            }
            else
            {
                root->parent->lchild = root->rchild;
                free(root);
                root = NULL;
            }
        }

        else if(root->lchild!=NULL && root->rchild!=NULL)//左右子树均不为空
        {
            Tree_Node *p(root->lchild);
            int temp(0);

            while(p->rchild!=NULL)
                p=p->rchild;//找到左子树的最右节点

            temp = p->data;
            BST_Delete(root, temp);//递归调用一次Delete函数，把左子树的最右节点先删掉（一定是前面只有左子树的情况或叶节点的情况）
            //PS：这里的删除不需要检验，一定会成功，因为就是在树中找到的点

            root->data = temp;//用左子树最右节点的值替换这个要删除点的值
        }

        return true;//删除成功

        //PS:必须用else if，如果全用if的话，上面情况删除过后依然会判断下面的情况，可能会出错
    }

    if(root->lchild!=NULL)
    {
        bool find;
        find = BST_Delete(root->lchild, data);
        if(find)
            return true;//删除成功
    }
    
    if(root->rchild!=NULL)
    {
        bool find;
        find = BST_Delete(root->rchild, data);
        if(find)
            return true;//删除成功
    }

    return false;//删除失败
}


Tree_Node* Search_Node(Tree_Node *root,int data)
{
    if(root->data==data)
        return root;//查询成功

    if(root->lchild!=NULL)
    {
        Tree_Node* pos(NULL);
        pos = Search_Node(root->lchild, data);
        if(pos)
            return pos;//查询成功
    }
    
    if(root->rchild!=NULL)
    {
        Tree_Node* pos(NULL);
        pos = Search_Node(root->rchild, data);
        if(pos)
            return pos;//查询成功
    }

    return NULL;//查询失败
}


int Get_Height(Tree_Node* root)
{
    int left_height(0), right_height(0);

    if(root->lchild!=NULL)
        left_height = Get_Height(root->lchild);

    if(root->rchild!=NULL)
        right_height = Get_Height(root->rchild);

    return max(left_height, right_height)+1;
}

void LeverOrderTraverse(Tree_Node *root)
{//层次遍历输出树
    Tree_Node *temp;
    queue<Tree_Node*> Q;
    int count_this(1), count_next(0);//第一层只可能有一个（根节点），所以count_this直接置为1
    Q.push(root);

    while (!Q.empty())
    {
        temp = Q.front();
        cout << temp->data << " ";
        Q.pop();
        count_this--;

        if (temp->lchild != NULL)
        {
            Q.push(temp->lchild);
            count_next++;
        }
        if (temp->rchild != NULL)
        {
            Q.push(temp->rchild);
            count_next++;
        }

        if(count_this==0)
        {
            count_this = count_next;
            count_next = 0;
            cout << endl;
        }
    }

}

