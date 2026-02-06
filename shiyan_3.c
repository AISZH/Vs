#include <stdio.h>
#include <stdlib.h>

// 定义二叉树节点结构
typedef struct TreeNode {
    int data;                  // 节点数据
    struct TreeNode* left;     // 左子树指针
    struct TreeNode* right;    // 右子树指针
} TreeNode;

// 创建新节点
TreeNode* createNode(int data) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// 先序遍历
void preOrderTraversal(TreeNode* root) {
    if (root == NULL) return;
    printf("%d ", root->data);  // 访问根节点
    preOrderTraversal(root->left);  // 递归遍历左子树
    preOrderTraversal(root->right);  // 递归遍历右子树
}

// 中序遍历
void inOrderTraversal(TreeNode* root) {
    if (root == NULL) return;
    inOrderTraversal(root->left);  // 递归遍历左子树
    printf("%d ", root->data);  // 访问根节点
    inOrderTraversal(root->right);  // 递归遍历右子树
}

// 后序遍历
void postOrderTraversal(TreeNode* root) {
    if (root == NULL) return;
    postOrderTraversal(root->left);  // 递归遍历左子树
    postOrderTraversal(root->right);  // 递归遍历右子树
    printf("%d ", root->data);  // 访问根节点
}

int main() {
    // 构造一个示例二叉树
    //        1
    //       / \
    //      2   3
    //     / \
    //    4   5
    
    TreeNode* root = createNode(1);
    root->left = createNode(2);
    root->right = createNode(3);
    root->left->left = createNode(4);
    root->left->right = createNode(5);
    
    printf("先序遍历结果：");
    preOrderTraversal(root);
    printf("\n");
    
    printf("中序遍历结果：");
    inOrderTraversal(root);
    printf("\n");
    
    printf("后序遍历结果：");
    postOrderTraversal(root);
    printf("\n");
    
    
    return 0;
}