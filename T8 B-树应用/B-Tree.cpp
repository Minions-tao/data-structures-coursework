#include "B-Tree.h"

const int m = 5;
const int up_bound = m - 1;
const int low_bound = ceil(static_cast<double>(m) / 2.0) - 1;
//ceil()函数是上取整，static_cast用于类型转换，确保括号内运算结果是浮点数


void Create_BT(Tree_Node *&root)
{
    for (int i = 0; i < Data_Array.size();i++)
    {
        /*if(i==8)
            int a = 0;//用于设置断点*/

        BT_Insert(root,Data_Array[i]);
        /*printBTreeLevels(root);
        cout << endl;
        PrintTreeLikeLinuxTree(root, 1);
        cout << endl;
        cout << endl;*/
    }
}

Tree_Node* Search(Tree_Node *root, int data)
{
    Tree_Node *p(root);

    while(true)
    {
        int i(0);

        if(p==NULL)
            return NULL;//查询失败

        for (i = 1; i <= p->keynum+1; i++)
        {
            if(data==p->key[i])
                return p;//查询成功
            
            if(data<p->key[i])
            {
                p = p->child[i - 1];
                break;
            }
        }
    }
}

void BT_Insert(Tree_Node *&root, int data)
{
    Tree_Node *p(root);

    while(true)
    {
        if(is_Leaf(p))
        {
            Key_Insert(p, data);
            break;
        }

        for (int i = 1; i <= p->keynum + 1; i++)
        {
            if(data<p->key[i])
            {
                p = p->child[i - 1];
                //如果访问到最右边的数，因为数组多开了一个，存的是INT_MAX，所以一定会小于
                break;
            }
        }
    }

    while(true)
    {
        if(p->keynum<= up_bound)
            break;

        if(p->keynum>up_bound)//上溢出
        {
            bool check(false);
            if(p==root)
                check = true;

            Break(p);

            if(check)
                root = p;//防止根节点变化
        }
    }

    //先找到最终要插入到哪个叶子节点
    //然后对叶子节点进行修改插入
}

bool BT_Delete(Tree_Node *&root, int data)
{
    Tree_Node *p(NULL);
    p = Search(root, data);

    if(!p)
        return false;//删除失败

    if(!is_Leaf(p))
    {//删除非叶子节点元素都转化成删除叶节点元素
        int right_index = Find_Index(p, data);
        Tree_Node *temp = p->child[right_index];

        while(temp->child[0]!=NULL)
            temp = temp->child[0];//找到p的右子树的最左孩子（即中序遍历的直接后继）

        Key_Replace(p, data, temp->key[1]);
        p = temp;
        data = temp->key[1];

        temp = NULL;
    }

    Key_Delete(p, data, 0);//删除叶子节点元素
    //因为子树都是NULL，所以无所谓脱离的是左子树还是右子树

    while(true)
    {
        if(p!=root && p->keynum>=low_bound)//不需要调整
            return true;//删除成功

        else//出现下溢出
        {
            Tree_Node *rbro(NULL), *lbro(NULL), *parent(NULL);
           
            parent = p->parent;

            if (p->record + 1 <= p->parent->keynum)
                rbro = p->parent->child[p->record + 1];

            if (p->record - 1 >= 0)
                lbro = p->parent->child[p->record - 1];


            if (rbro!=NULL && rbro->keynum >= low_bound + 1)//右兄弟够借(右兄弟是否存在写在前面，利用短路特性)
            {//父下来，兄上去
                Key_Insert(p,p->parent->key[p->record+1]);
                Key_Replace(p->parent, p->parent->key[p->record+1], rbro->key[1]);
                Tree_Node *temp = Key_Delete(rbro, rbro->key[1], 0); // 脱离左子树
                p->child[p->keynum] = temp;
                if(temp!=NULL)
                {
                    temp->parent = p;
                    temp->record = p->keynum;
                }
            }

            else if (lbro!=NULL && lbro->keynum >= low_bound + 1)//左兄弟够借(左兄弟是否存在写在前面，利用短路特性)
            {//父下来，兄上去
                Key_Insert(p,p->parent->key[p->record]);
                Key_Replace(p->parent, p->parent->key[p->record], lbro->key[lbro->keynum]);
                Tree_Node *temp = Key_Delete(lbro, lbro->key[lbro->keynum], 1); // 脱离右子树
                p->child[0] = temp;
                if(temp!=NULL)
                {
                    temp->parent = p;
                    temp->record = 0;
                }
            }

            else//左右兄弟都不够借
            {//合并（和右兄弟合并）
                int store = parent->key[p->record];
                Tree_Node *temp = Key_Delete(parent, store, 1);//脱离右子树
                
                Key_Insert(lbro, store);//父亲的key下移到左，但是没有附带子树，所以右边空出来一个

                for (int i = 1; temp->key[i] !=INT_MAX ;)
                {//合并操作
                    int store2 = temp->key[i];
                    Tree_Node* temp2 = Key_Delete(temp, store2,0);//脱离左边的子树去补充lbro空出来的地方
                    lbro->child[lbro->keynum] = temp2;//先移动子树，再插入，确保最右边那个位置是留出来的
                    if(temp2!=NULL)
                    {
                        temp2->parent = lbro;
                        temp2->record = lbro->keynum;
                    }
                    Key_Insert(lbro, store2);
                }
                lbro->child[lbro->keynum] = temp->child[0];//temp一直脱离左边的子树，最后一定会剩下最右边的一个在0的位置
                if(temp->child[0]!=NULL)
                {
                    temp->child[0]->parent = lbro;
                    temp->child[0]->record = lbro->keynum;
                }
                temp = NULL;
            }

            p = p->parent;

            if(p==root && p->key[1]!=INT_MAX)//根节点至少有一个元素
                return true;//删除成功

            if(p==root && p->key[1]==INT_MAX)//根节点没有元素了
                root = p->child[0];
        }
    }
}

void printBTreeLevels(Tree_Node* root) 
{
    if (root == NULL) return;

    queue<Tree_Node*> q;
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) 
        {
            Tree_Node* current = q.front();
            q.pop();

            // 输出当前节点的所有键值
            for (int j = 1; j <= current->keynum; j++) 
            {
                cout << current->key[j] << " ";
                cout << "( It's parent's key:";
                for (int k = 1; k <= current->parent->keynum;k++)
                {
                    cout << current->parent->key[k] << " ";
                }
                cout << ", It's Record:" << current->record<<")  ";
            }

            // 将当前节点的所有子节点加入队列
            for (int j = 0; j <= current->keynum; j++) 
            {
                if (current->child[j] != NULL) 
                    q.push(current->child[j]);
            }
        }
        cout << endl; // 换行，输出下一层
    }
}

void PrintTreeLikeLinuxTree(Tree_Node *root, int level)
{
    if (!root)
    {
        return;
    }
    for (int i = 0; i < level; i++)
    {
        cout << "|   ";
    }
    cout << "|---";
    for (int i = 1; i <= root->keynum; i++)
    {
        cout << root->key[i];
        if (i != root->key.size() - 1)
            cout << ",";
    }
    cout << endl;
    for (int i = 0; i <= root->keynum; i++)
    {
        PrintTreeLikeLinuxTree(root->child[i], level + 1);
    }
}