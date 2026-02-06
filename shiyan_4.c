#include <stdio.h>
#include <stdlib.h>

// 定义二叉树节点结构
typedef struct TreeNode {
    char data;                  // 存储运算符或操作数
    int value;                  // 如果是操作数，存储其数值
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// 创建一个新节点
TreeNode* createNode(char data, int value) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (newNode == NULL) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->value = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// 后序遍历求值
int evaluateTree(TreeNode* root) {
    if (root == NULL) return 0;

    // 如果是叶子节点（操作数），直接返回其值
    if (root->left == NULL && root->right == NULL) {
        return root->value;
    }

    // 递归计算左右子树的值
    int leftValue = evaluateTree(root->left);
    int rightValue = evaluateTree(root->right);

    // 根据运算符进行计算
    switch (root->data) {
        case '+': return leftValue + rightValue;
        case '-': return leftValue - rightValue;
        case '*': return leftValue * rightValue;
        case '/': 
            if (rightValue == 0) {
                printf("Error: Division by zero\n");
                exit(EXIT_FAILURE);
            }
            return leftValue / rightValue; // 假设是整数除法
        default:
            printf("Error: Unknown operator '%c'\n", root->data);
            exit(EXIT_FAILURE);
    }
}

// 释放二叉树内存
void freeTree(TreeNode* root) {
    if (root == NULL) return;
    freeTree(root->left);
    freeTree(root->right);
    free(root);
}

int main() {
    // 变量赋值: a=1, b=2, c=3, d=4, e=5, f=6
    // 手动构建表达式 a + b * (c - d) - e * f 的二叉树

    // 步骤 1-4: 创建叶子节点
    TreeNode* a = createNode('a', 1);
    TreeNode* b = createNode('b', 2);
    TreeNode* c = createNode('c', 3);
    TreeNode* d = createNode('d', 4);
    TreeNode* e = createNode('e', 5);
    TreeNode* f = createNode('f', 6);

    // 步骤 5: 创建 c - d
    TreeNode* minus1 = createNode('-', 0);
    minus1->left = c;
    minus1->right = d;

    // 步骤 6: 创建 b * (c - d)
    TreeNode* multiply1 = createNode('*', 0);
    multiply1->left = b;
    multiply1->right = minus1;

    // 步骤 7: 创建 a + b * (c - d)
    TreeNode* plus1 = createNode('+', 0);
    plus1->left = a;
    plus1->right = multiply1;

    // 步骤 10: 创建 e * f
    TreeNode* multiply2 = createNode('*', 0);
    multiply2->left = e;
    multiply2->right = f;

    // 步骤 11: 创建 (a + b * (c - d)) - (e * f)
    TreeNode* root = createNode('-', 0);
    root->left = plus1;
    root->right = multiply2;
    
    // 后序遍历求值
    int result = evaluateTree(root);

    printf("表达式 a + b * (c - d) - e * f 的结果是: %d\n", result); // 应输出 -1

    // 释放内存
    freeTree(root);

    return 0;
}