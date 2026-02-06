#include <stdio.h>
#include <stdlib.h>

// 定义二叉树节点结构体
typedef struct TreeNode {
    int data;               // 节点数据
    struct TreeNode *left;  // 左孩子指针
    struct TreeNode *right; // 右孩子指针
} TreeNode;

// 创建一个新节点
TreeNode* createNode(int data) {
    TreeNode *newNode = (TreeNode*)malloc(sizeof(TreeNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

// 插入节点（二叉查找树规则：左小右大）
TreeNode* insertNode(TreeNode *root, int data) {
    // 递归终止条件：空树则创建新节点作为根
    if (root == NULL) {  //如果根节点为空，就相当于把data当成根节点
        return createNode(data);
    }

    // 按BST规则递归插入
    if (data < root->data) {
        root->left = insertNode(root->left, data);
    } else if (data > root->data) {
        root->right = insertNode(root->right, data);
    } else {
        // 不插入重复值
        printf("值 %d 已存在，无需重复插入！\n", data);
    }
    return root;
}

// 查找二叉树中最小值节点（用于删除双孩子节点）
TreeNode* findMinNode(TreeNode *node) {
    TreeNode *current = node;
    // 一直向左找，直到左孩子为空
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

// 删除指定值的节点
TreeNode* deleteNode(TreeNode *root, int data) {
    // 递归终止条件：未找到要删除的节点
    if (root == NULL) {
        printf("未找到值为 %d 的节点！\n", data);
        return NULL;
    }

    // 1. 查找要删除的节点
    if (data < root->data) {
        root->left = deleteNode(root->left, data);
    } else if (data > root->data) {
        root->right = deleteNode(root->right, data);
    } else {
        // 2. 找到节点，处理删除逻辑
        // 情况1：叶子节点（无孩子）
        if (root->left == NULL && root->right == NULL) {
            free(root);
            root = NULL;
        }
        // 情况2：只有右孩子
        else if (root->left == NULL) {
            TreeNode *temp = root;
            root = root->right;
            free(temp);
        }
        // 情况3：只有左孩子
        else if (root->right == NULL) {
            TreeNode *temp = root;
            root = root->left;
            free(temp);
        }
        // 情况4：有左右两个孩子
        else {
            // 找到右子树的最小值节点
            TreeNode *temp = findMinNode(root->right);
            // 用最小值替换当前节点值
            root->data = temp->data;
            // 删除右子树中那个最小值节点
            root->right = deleteNode(root->right, temp->data);
        }
        printf("成功删除值为 %d 的节点！\n", data);
    }
    return root;
}

// 中序遍历二叉树（BST的中序遍历是升序，用于验证树结构）
void inorderTraversal(TreeNode *root) {
    if (root != NULL) {
        inorderTraversal(root->left);
        printf("%d ", root->data);
        inorderTraversal(root->right);
    }
}

// 销毁整棵二叉树（释放所有节点内存）
void destroyTree(TreeNode *root) {
    if (root != NULL) {
        destroyTree(root->left);
        destroyTree(root->right);
        free(root);
    }
}

// 主函数测试
int main() {
    TreeNode *root = NULL;  // 初始化空树

    // 1. 创建二叉树（通过插入节点实现）
    int nums[] = {50, 30, 70, 20, 40, 60, 80};
    int n = sizeof(nums) / sizeof(nums[0]);
    printf("创建二叉树，插入节点：");
    for (int i = 0; i < n; i++) {
        printf("%d ", nums[i]);
        root = insertNode(root, nums[i]);  //这里相当于把nums[i]插入到root这棵树中
    }
    printf("\n");

    // 2. 中序遍历验证
    printf("中序遍历结果（升序）：");
    inorderTraversal(root);
    printf("\n");

    // 3. 插入测试（重复值）
    root = insertNode(root, 30);

    // 4. 删除测试
    // 删除叶子节点（20）
    root = deleteNode(root, 20);
    printf("删除20后中序遍历：");
    inorderTraversal(root);
    printf("\n");

    // 删除单孩子节点（30）
    root = deleteNode(root, 30);
    printf("删除30后中序遍历：");
    inorderTraversal(root);
    printf("\n");

    // 删除双孩子节点（50）
    root = deleteNode(root, 50);
    printf("删除50后中序遍历：");
    inorderTraversal(root);
    printf("\n");

    // 删除不存在的节点
    root = deleteNode(root, 100);

    // 5. 销毁树，释放内存
    destroyTree(root);
    root = NULL;

    return 0;
}