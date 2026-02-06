#include<stdio.h>
#include<stdlib.h>

typedef struct TreeNode{
    int data;
    struct TreeNode*lchild,*rchild;
}TreeNode;

TreeNode *CreateNode(int data){
    TreeNode *node=(TreeNode*)malloc(sizeof(TreeNode));
    node->data=data;
    node->lchild=NULL;
    node->rchild=NULL;
    return node;
}

