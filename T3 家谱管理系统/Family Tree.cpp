#include "Family Tree.h"
#include "Display.h"

void FamilyTree::Create_Tree(string filename)
{
    Delete_Tree(root);//读取之前先清空一次原来的树

    fstream file(filename,ios::in);
    if(file.fail())
    {
        SetColor("red");
        cout << filename << " open error in function:void FamilyTree::Create_Tree(string filename)" << endl;
        getchar();
        SetColor("white");
        return;
    }

    istringstream sin;//将整行字符串line读入到字符串istringstream中
    vector<string> words; //存储每行的数据
    string word,line;//临时存储数据


    getline(file, line);// 读取标题行
    string str = line;
    
    cout << "-------------------------begin--------------------------" << endl;
    cout << "此文件包含信息格式如下：" << endl;
    cout<<str<<endl;

    // 模拟递归，存储:<辈分,节点指针>
    stack<pair<int,Tree_Node *>> stk;
    //pair是一个模板类，把两个变量整合成一个二元组

    while (!file.eof())
    {
        getline(file, line);

        if(line=="")
        {
            cout<<"空行"<<endl;
            continue;
        }

        sin.clear();
        sin.str(line);
        words.clear();

        int index;//辈分
        string name;//姓名
        string birthday;//出生日期
        bool isMarried;//是否结婚
        string spouse;//(若结婚)配偶姓名
        string address;//地址
        bool isAlive;//是否健在
        string deathday;//(若死亡)死亡日期


        while (getline(sin, word, ',')) //将字符串流sin中的字符读到field字符串中，以逗号为分隔符
            words.push_back(word);

 
        istringstream ss(words[0]);
        ss >> index;       //辈分字符串转int

        name = words[1];
        birthday = words[2];
        isMarried = (words[3]=="1")?true:false;//三元表达式
        spouse = (words[4]=="NULL")?"":words[4];//PS：没有配偶的话spouse直接为空""
        address = words[5];
        isAlive = (words[6]=="1")?true:false;
        deathday = (words[7]=="NULL")?"":words[7];

        //--------------------------------------------------格式化读取每行信息

        
        Tree_Node *p = new Tree_Node(Person(name,birthday,isMarried,spouse,address,isAlive,deathday),NULL,NULL);//创建节点

        if(root==NULL)
        {
            root = p;
            stk.push({index, p});
        }

        else
        {
            pair<int,Tree_Node *> top = stk.top();
            
            if(index==top.first)//同辈
            {
                top.second->rbrother = p;
                stk.pop();
                stk.push({index, p});
            }

            else if(index==top.first+1)//晚辈
            {
                top.second->lchild = p;
                stk.push({index, p});
            }

            else if(index<top.first)//长辈
            {
                while(index<top.first)
                {
                    stk.pop();
                    top = stk.top();
                }//一直弹栈，直到遇到一个平辈为止

                if(top.first==index)
                {
                    top.second->rbrother = p;
                    stk.pop();
                    stk.push({index, p});
                }
            }

            //文件中数据排列也有一定顺序，每一部分都是从晚辈到长辈，以便于树的构建
            //PS：辈分数字越大越年轻

        }

        //--------------------------------------------------------通过栈，创建一颗树
    }


    file.close();
    cout << "--------------------------end---------------------------" << endl;
}

void FamilyTree::Delete_Tree(Tree_Node* &p)
{
    if(p==NULL)
        return;

    Delete_Tree(p->rbrother);
    Delete_Tree(p->lchild);
    //对孩子和兄弟分别递归调用删除

    delete p;
    p=NULL;    
    return;
}

void FamilyTree::Delete_Person_And_Child(string delname)
{
    pair<Tree_Node *,Tree_Node *> delp = SearchByName(delname);
    Tree_Node *del = delp.second;

    if(del==NULL)
    {
        SetColor("red");
        cout << "Error: 未找到需要删除的人";
        SetColor("white");
        return;
    }
    else{
        Tree_Node *father = delp.first;
        //为根节点
        if(father==nullptr){
            Delete_Tree(del->lchild);
            delete del;
        }
        else{
            //删除儿子
            Delete_Tree(del->lchild);
            // 通过父亲找到前一个兄弟;
            Tree_Node *pre = nullptr,*p=father->lchild;
            while(p!=del){
                pre = p;
                p = p->rbrother;
            }
            if(pre==nullptr){
                //说明第一个儿子就是要删除的
                father->lchild = del->rbrother;
                delete del;
            }
            else{
                //pre是前一个兄弟
                pre->rbrother = del->rbrother;
                delete del;
            }
        }
        SetColor("yellow");
        cout << "done!"<<endl;
        SetColor("white");
    }
    return;
}

pair<Tree_Node*,Tree_Node*> FamilyTree::SearchByName(string searchname)
{
    Tree_Node *father=NULL, *ans=NULL;

    if(searchname==root->person.name)
    {
        SetColor("green");
        cout << "查询成功!"<<endl;
        SetColor("white");

        ans = root;
        cout << "本人信息：" << endl;
        ans->person.Print();
        cout << "根节点无父亲信息" << endl;
        cout << "孩子信息如下：" << endl;
        GetChildInfo(ans);
        return {father,ans};
    }

    else
    {
        queue<Tree_Node *> q;
        q.push(root);
        bool flag = false;

        while(!q.empty())
        {
            int size = q.size();
            while(size--)
            {
                Tree_Node * tmp = q.front();

                q.pop();

                if(tmp->lchild)
                {
                    q.push(tmp->lchild);

                    if(tmp->lchild->person.name==searchname)
                    {
                        father = tmp;
                        ans = tmp->lchild;
                        flag = true;
                        break;
                    }
                }
                Tree_Node * p = tmp->lchild;

                while(p&&p->rbrother)
                {
                    q.push(p->rbrother);

                    if(p->rbrother->person.name==searchname)
                    {
                        father = tmp;
                        ans = p->rbrother;
                        flag = true;
                        break;
                    }

                    p = p->rbrother;
                }
            }

            if(flag)
                break;
        }

        if(father && ans)
        {
            SetColor("green");
            cout << "查询成功!!"<<endl;
            SetColor("white");
            cout << "本人信息如下：" << endl;
            ans->person.Print();
            cout << "父亲信息如下：" << endl;
            father->person.Print();
            cout << "孩子信息如下：" << endl;
            GetChildInfo(ans);
            return {father,ans};
        }

        else
        {
            SetColor("red");
            cout << "查询失败!" << endl;
            SetColor("white");
        }
    }
    return {NULL,NULL};
}

void FamilyTree::GetChildInfo(Tree_Node *p)
{
    Tree_Node *child(NULL);

    if(p==NULL)
    {
        cout << "错误:该指针为空,没有孩子" << endl;
        return;
    }

    if(p->lchild){
        child = p->lchild;
        while(child)
        {
            child->person.Print();
            child = child->rbrother;
        }
    }

    else
    {
        cout << "此人无孩子" << endl;
    }
}

void FamilyTree::PrintTreeLevelOrder(int level)
{
    queue<Tree_Node *> q;
    q.push(root);
    int floor = 1;//层数
    bool flag = false;
    while(q.size())
    {
        int size = q.size();
        if(floor==level){
            flag = true;
            cout << "第" << floor << "代的家族成员信息为：" << endl;
            cout << "--------------------------begin-------------------------" << endl;
            while(size--){
                Tree_Node *temp = q.front();
                q.pop();
                temp->person.Print();
            }
            cout << "---------------------------end--------------------------" << endl;
            break;
        }
        while(size--){
            Tree_Node * tmp = q.front();
            q.pop();
            if(tmp->lchild)
                q.push(tmp->lchild);
            Tree_Node * p = tmp->lchild;
            while(p&&p->rbrother)
            {
                q.push(p->rbrother);
                p = p->rbrother;
            }
        }
        floor++;
    }
    if(!flag){
        SetColor("red");
        cout << "Error: 未找到第" << level << "代的家族成员" << endl;
        SetColor("white");
    }
    return;
}

void FamilyTree::SearchByBirthdate(string lowerdate, string upperdate)
{
    queue<Tree_Node *> q;
    q.push(root);
    bool flag = false;
    cout << "--------------------------begin-------------------------" << endl;
    while(q.size())
    {
        int size = q.size();
        while(size--)
        {
            Tree_Node * tmp = q.front();
            if(CompareDate(tmp->person.birthday,lowerdate)>=0 && CompareDate(tmp->person.birthday,upperdate)<=0){
                flag = true;
                tmp->person.Print();
            }
            q.pop();
            if(tmp->lchild)
                q.push(tmp->lchild);
            Tree_Node * p = tmp->lchild;
            while(p&&p->rbrother){
                q.push(p->rbrother);
                p = p->rbrother;
            }
        }
    }
    if(!flag){
        SetColor("red");
        cout << "查询不到出生日期符合条件的人"<<endl;
        SetColor("white");
    }
    cout << "---------------------------end--------------------------" << endl;
}

void FamilyTree::InsertChild(string namefa,Person p,pair<Tree_Node *,Tree_Node *> fap)
{
    Tree_Node *fa = fap.second;
    if(fa==nullptr)
    {
        SetColor("red");
        cout << "Error: 未找到需要添加孩子的人";
        SetColor("white");
        return;
    }
    else
    {
        Tree_Node *son = new Tree_Node(p, nullptr, nullptr);
        Tree_Node *bro;
        if(fa->lchild){
            bro = fa->lchild;
            while(bro->rbrother){
                bro = bro->rbrother;
            }
            bro->rbrother = son;
        }
        else{
            fa->lchild = son;
        }
        cout << "添加孩子成功(@_@)"<<endl;
    }
    return;
}

Person FamilyTree::CreatePersonByUser()
{
    string name;//姓名
    string birthday;//出生日期
    bool isMarried;//是否结婚
    string spouse;//(若结婚)配偶姓名
    string address;//地址
    bool isAlive;//是否健在
    string deathday;//(若死亡)死亡日期
    cout << "开始创建新成员......"<<endl;
    cout << "-------------------------begin--------------------------" << endl;
    cout << "请输入姓名:";
    cin >> name;
    cout << "请输入出生日期:";
    cin >> birthday;
    cout << "是否结婚(1/0):";
    cin >> isMarried;
    if(isMarried){
        cout << "请输入配偶姓名:";
        cin >> spouse;
    }
    else
        spouse = "";
    cout << "请输入地址:";
    cin >> address;
    cout << "是否健在(1/0):";
    cin >> isAlive;
    if(!isAlive){
        cout << "请输入死亡日期:";
        cin >> deathday;
    }
    else
        deathday = "";
    cout << "--------------------------end---------------------------" << endl;
    Person p(name, birthday, isMarried, spouse, address, isAlive, deathday);
    return p;
}

void FamilyTree::ModifyPersonInfo(string chname)
{
    pair<Tree_Node *, Tree_Node *> modpersons = SearchByName(chname);
    Tree_Node *mod = modpersons.second,*moddad=modpersons.first;
    if(mod==nullptr){
        SetColor("red");
        cout << "错误：未找到待修改人" << endl;
        SetColor("white");
        return;
    }
    while(1){
        cout << "--------------------------------------------------------" << endl;
        cout << "--------------------modifiable menu---------------------" << endl;
        cout << "1.修改名字"<<endl;
        cout << "2.修改出生日期"<<endl;
        cout << "3.修改是否已婚"<<endl;
        cout << "4.修改住址"<<endl;
        cout << "5.修改是否健在"<<endl;
        cout << "6.显示最新信息"<<endl;
        cout << "7.退出修改"<<endl;
        cout << "---------------------------end--------------------------" << endl;
        cout << "--------------------------------------------------------" << endl;
        int choice;
        cout<<"请输入选项：";
        cin >> choice;
        string modname,birday;
        Tree_Node *elderson=nullptr;
        Tree_Node *oldestson = nullptr;
        switch (choice)
        {
            case 1:
                cout << "输入新的名字：";
                cin >> modname;
                mod->person.name = modname;
                break;
            case 2:
                cout << "输入新的出生日期：";
                cin >> birday;
                
                elderson = nullptr;
                if(mod->lchild){
                    elderson = mod->lchild;
                }
                oldestson = elderson;
                mod->person.birthday = birday;
                break;
            case 3:
                cout << "输入新的是否已婚(1/0):";
                cin >> mod->person.isMarried;
                if(mod->person.isMarried){
                    cout << "请输入配偶姓名:";
                    cin >> mod->person.spouse;
                }
                else
                    mod->person.spouse = "";
                break;
            case 4:
                cout << "输入新的住址:";
                cin >> mod->person.address;
                break;
            case 5:
                cout << "输入新的是否健在(1/0):";
                cin >> mod->person.isAlive;
                if(!mod->person.isAlive){
                    cout << "请输入死亡日期:";
                    cin >> mod->person.deathday;
                }
                else
                    mod->person.deathday = "";
                break;
            case 6:
                mod->person.Print();
            case 7:
                return;
            default:
                break;
        }
    }
}

void FamilyTree::GetPersonRelation(string name1, string name2)
{
    pair<Tree_Node *, Tree_Node *> temp1 = SearchByName(name1);
    pair<Tree_Node *, Tree_Node *> temp2 = SearchByName(name2);

    if(temp1.first->person.name==name2 || temp2.first->person.name==name1)
        cout << "父子关系" << endl;

    else
        cout << "亲戚关系" << endl;
}

void FamilyTree::PrintTree()
{
    PrintTreeOfPerson(root);
}

void FamilyTree::PrintTreeOfPerson(Tree_Node *p)
{
    if(p==nullptr){
        SetColor("red");
        cout << "ERROR :未找到此人" << endl;
        SetColor("white");
        return;
    }
    //打印以p为祖宗的家谱,不包括p的兄弟
    stack<pair<int, Tree_Node *>> stk;
    stk.push({1, p});
    cout << "- " << p->person.name<<endl;
    pair<int, Tree_Node *> cur=stk.top();
    while(stk.size() && cur.second!=nullptr)
    {
        if(cur.second->lchild){
            stk.push({cur.first+1, cur.second->lchild});
            cur = stk.top();
            bool flag=true;//打印两个空格暂停一次
            for (int i = 1; i < cur.first;i++)
            {
                if(flag){
                    cout << "  ";
                    flag = false;
                }
                else{
                    cout << "|";
                    flag = true;
                    i--;
                }
            }
            cout << "|- " << cur.second->person.name << endl;
            continue;
        }
        if(cur.second->rbrother){
            //先删除栈中的上一个兄弟
            stk.pop();
            if(cur.second==p){
                return;
            }
            //将下一个兄弟压栈
            stk.push({cur.first, cur.second->rbrother});
            cur = stk.top();
            bool flag=true;//打印两个空格暂停一次
            for (int i = 1; i < cur.first;i++)
            {
                if(flag){
                    cout << "  ";
                    flag = false;
                }
                else{
                    cout << "|";
                    flag = true;
                    i--;
                }
            }
            cout << "|- " << cur.second->person.name << endl;
            continue;
        }
        if(!cur.second->lchild && !cur.second->rbrother){
            stk.pop();//删除最后一代
            //从上一代的兄弟开始
            if(stk.size()){
                if(stk.top().second==p){
                    return;
                }
                cur = {stk.top().first,stk.top().second->rbrother};
            }
            else
                cur = {0, nullptr};
            while(cur.second==nullptr && stk.size()){
                //删除上一代
                stk.pop();
                if(stk.size()){
                //将上一代兄弟压进栈
                    if(stk.top().second==p){
                        return;
                    }
                    cur = {stk.top().first,stk.top().second->rbrother};
                }
                else{
                    cur = {0, nullptr};
                }
            }
            //删除上一代
            if(stk.size())
                stk.pop();
            //将上一代兄弟压进栈
            bool flag=true;//打印两个空格暂停一次
            for (int i = 1; i < cur.first;i++)
            {
                if(flag){
                    cout << "  ";
                    flag = false;
                }
                else{
                    cout << "|";
                    flag = true;
                    i--;
                }
            }
            if(cur.second!=nullptr)
                cout << "|- " << cur.second->person.name << endl;
            stk.push(cur);
        }
    }
}

int FamilyTree::CompareDate(string date1,string date2)
{
    int year1,year2,month1,month2,day1,day2;
    sscanf(date1.c_str(),"%d.%d.%d",&year1,&month1,&day1);
    sscanf(date2.c_str(),"%d.%d.%d",&year2,&month2,&day2);
    if(year1>year2)
        return 1;
    else if(year1<year2)
        return -1;
    else{
        if(month1>month2)
            return 1;
        else if(month1<month2)
            return -1;
        else{
            if(day1>day2)
                return 1;
            else if(day1<day2)
                return -1;
            else
                return 0;
        }
    }
}