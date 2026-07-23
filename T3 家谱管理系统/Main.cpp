#include "Family Tree.h"
#include "Display.h"

int main()
{
    SetColor("white");
    FamilyTree familyTree;
    while(1)
    {
        //Sleep(1000);
        cout << "------------------Welcome to FamilyTree-----------------" << endl;
        cout << "---------------------------MENU-------------------------" << endl;
        cout << "1.从文件读取家谱" << endl;
        cout << "2.以图形方式显示家谱树" << endl;
        cout << "3.显示第n代所有人的信息" << endl;
        cout << "4.按照姓名查询，输出成员信息（包括其本人、父亲、孩子的信息）" << endl;
        cout << "5.按照出生日期查询成员名单" << endl;
        cout << "6.输入两人姓名，确定其关系" << endl;
        cout << "7.某成员添加孩子" << endl;
        cout << "8.删除某成员（若其还有后代，则一并删除）" << endl;
        cout << "9.修改某成员信息" << endl;
        cout << "12.退出菜单" << endl;
        cout << "--------------------------------------------------------" << endl;
        cout << "--------------------------------------------------------" << endl;
        int choice;
        cout << "请输入你的选择：";
        cin >> choice;
        if(cin.fail()){
            cin.clear();
            cin.ignore(1024,'\n');
            SetColor("red");
            cout << "Error: 请输入数字" << endl;
            SetColor("white");
            continue;
        }   
        if(familyTree.isEmptyTree()&& choice!=1&&choice!=12){
            SetColor("red");
            cout << "Error: 请先读取家谱文件" << endl;
            SetColor("white");
            continue;
        }
        switch(choice)
        {
            case 1:
            {
                string filename;
                cout << "输入文件名称:" ;
                cin >> filename;
                familyTree.Create_Tree(filename);
                cout << "家谱读取完成" << endl;
                break;
            }
            case 2:
            {
                familyTree.PrintTree();
                break;
            }
            case 3:
            {
                int generation;
                cout << "你想查看第几代人的信息？" << endl;
                cin >> generation;
                familyTree.PrintTreeLevelOrder(generation);
                break;
            }
            case 4:
            {
                string name;
                cout << "请输入待查询人员名称：";
                cin >> name;
                familyTree.SearchByName(name);
                break;
            }
            case 5:{
                string lowerdate,upperdate;
                cout << "请输入待查询出生日期的范围："<<endl;
                cout << "最早出生日期(xxxx.xx.xx):";
                cin >> lowerdate;
                cout << "最晚出生日期(xxxx.xx.xx):";
                cin >> upperdate;
                familyTree.SearchByBirthdate(lowerdate, upperdate);
                break;
            }
            case 6:{
                string name1,name2;
                cout << "请输入两人姓名："<<endl;
                cout << "第一位：";
                cin >> name1;
                cout << "第二位：";
                cin >> name2;
                familyTree.GetPersonRelation(name1, name2);
                break;
            }
            case 7:{
                string name1;
                cout << "请输入待添加孩子人员姓名："<<endl;
                cin >> name1;
                familyTree.InsertChild(name1, familyTree.CreatePersonByUser(),familyTree.SearchByName(name1));
                break;
            }
            case 8:{
                string name1;
                cout << "请输入待删除人员姓名："<<endl;
                cin >> name1;
                familyTree.Delete_Person_And_Child(name1);
                break;
            }
            case 9:{
                string name1;
                cout << "请输入待修改信息人员姓名："<<endl;
                cin >> name1;
                familyTree.ModifyPersonInfo(name1);
                break;
            }
            case 10:{
                system("pause");
                return 0;
            }
            default:
                break;
        }
    }
    system("pause");
    return 0;
}
