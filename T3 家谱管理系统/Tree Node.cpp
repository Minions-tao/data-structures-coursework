#include "Tree Node.h"


Tree_Node::Tree_Node()
{
    lchild = NULL;
    rbrother = NULL;
}


Tree_Node::Tree_Node(Person person,Tree_Node *lchild,Tree_Node *rbrother)
{
    this->person = person;
    this->lchild = lchild;
    this->rbrother = rbrother;
}