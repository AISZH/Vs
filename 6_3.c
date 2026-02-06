#include<stdio.h>
#include<stdlib.h>

typedef struct  TreeNode {
    int data;
    struct TreeNode *lchild, *rchild;
} TreeNode;

// 创建新节点
TreeNode* createNode(int data){
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (newNode == NULL){
        printf("内存分配失败！\n");
        exit(1);
    }
    newNode->data = data;
    newNode->lchild = NULL;
    newNode->rchild = NULL;
    return newNode;
}    

//后序遍历二叉树
void postorderTraversal(TreeNode* root){
    if(root != NULL){
        postorderTraversal(root->lchild);
        postorderTraversal(root->rchild);
        printf("%d ", root->data);
    }
}   

int main(){
    TreeNode* root = createNode(1);
    root->lchild = createNode(2);
    root->rchild = createNode(3);   
    root->lchild->lchild = createNode(4);
    root->lchild->rchild = createNode(6);
    root->rchild->lchild = createNode(7);
    root->rchild->rchild = createNode(8);
    printf("后序遍历二叉树结果：");
    postorderTraversal(root);
}