#include <stdio.h>
#include <stdlib.h>

// 定义二叉搜索树节点结构
typedef struct Node {
    int key;                // 节点存储的关键字
    struct Node *lchild;    // 左孩子指针
    struct Node *rchild;    // 右孩子指针
} Node;

/* 创建新结点：分配内存并初始化 */
Node *newNode(int k) {
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL) {  // 内存分配失败检查
        perror("malloc failed");
        exit(EXIT_FAILURE);
    }
    p->key = k;
    p->lchild = p->rchild = NULL;
    return p;
}

/* 插入节点：递归实现，返回更新后的根指针 */
Node *insert(Node *root, int k) {
    if (root == NULL) return newNode(k);  // 空树/递归到叶子，插入新节点
    if (k < root->key) {                  // 小于根节点，插入左子树
        root->lchild = insert(root->lchild, k);
    } else if (k > root->key) {           // 大于根节点，插入右子树
        root->rchild = insert(root->rchild, k);
    }
    // 等于根节点：重复值，忽略（BST不存储重复值）
    return root;
}

/* 查找节点：递归实现，找到返回节点指针，失败返回NULL */
Node *search(Node *root, int k) {
    if (root == NULL || root->key == k) return root;  // 空树/找到目标
    return k < root->key ? search(root->lchild, k) : search(root->rchild, k);
}

/* 找子树的最小节点：BST最小节点在左子树最深处（迭代实现） */
Node *minNode(Node *root) {
    if (root == NULL) return NULL;  // 空树检查
    while (root->lchild != NULL) {
        root = root->lchild;
    }
    return root;
}

/* 删除节点：递归实现，返回更新后的根指针 */
Node *delete(Node *root, int k) {
    if (root == NULL) return NULL;  // 空树，无需删除

    // 1. 递归找到待删除节点
    if (k < root->key) {
        root->lchild = delete(root->lchild, k);
    } else if (k > root->key) {
        root->rchild = delete(root->rchild, k);
    } else {  // 2. 找到待删除节点，分3种情况处理
        // 情况1：只有右孩子 或 叶子节点
        if (root->lchild == NULL) {
            Node *tmp = root->rchild;
            free(root);  // 释放当前节点内存
            return tmp;  // 右孩子接替当前节点位置
        }
        // 情况2：只有左孩子
        if (root->rchild == NULL) {
            Node *tmp = root->lchild;
            free(root);
            return tmp;
        }
        // 情况3：左右孩子都存在
        // 找右子树最小节点（后继节点），替换当前节点值
        Node *succ = minNode(root->rchild);
        root->key = succ->key;
        // 删除右子树中那个最小节点（此时它必然是情况1/2）
        root->rchild = delete(root->rchild, succ->key);
    }
    return root;
}

/* 中序遍历：升序输出，通过参数控制空格（修复原static变量问题） */
void inorder(Node *root, int *first) {  // 用指针传递first，避免static
    if (root == NULL) return;
    inorder(root->lchild, first);        // 遍历左子树
    // 控制输出格式：第一个元素无前置空格，后续元素加3个空格
    if (*first) {
        printf("%d", root->key);
        *first = 0;
    } else {
        printf("   %d", root->key);
    }
    inorder(root->rchild, first);        // 遍历右子树
}

/* 释放整棵树：后序遍历（先释放孩子，再释放根），避免内存泄漏 */
void freeTree(Node *root) {
    if (root == NULL) return;
    freeTree(root->lchild);
    freeTree(root->rchild);
    free(root);
}

int main() {
    int n, x;
    Node *root = NULL;  // 根节点初始化为空

    // 1. 输入n个数字，构建二叉搜索树
    printf("输入n个数：");
    if (scanf("%d", &n) != 1 || n <= 0) {  // 输入合法性检查
        printf("输入的n不合法（需为正整数）\n");
        return 1;
    }
    printf("请输入%d个整数：\n", n);
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &x) != 1) {  // 单个数字输入检查
            printf("输入格式错误\n");
            freeTree(root);  // 释放已分配的内存
            return 1;
        }
        root = insert(root, x);
    }

    // 2. 中序遍历输出（升序）
    printf("中序遍历结果：");
    int first = 1;  // 初始化第一个元素标志
    inorder(root, &first);
    printf("\n");

    // 3. 查找指定关键字
    printf("输入要查找的关键字：");
    if (scanf("%d", &x) != 1) {
        printf("输入格式错误\n");
        freeTree(root);
        return 1;
    }
    if (search(root, x)) {
        printf("查找成功\n");
    } else {
        printf("查找失败\n");
    }

    // 4. 删除指定关键字
    printf("输入要删除的关键字：");
    if (scanf("%d", &x) != 1) {
        printf("输入格式错误\n");
        freeTree(root);
        return 1;
    }
    root = delete(root, x);

    // 5. 删除后再次中序遍历
    printf("删除后中序遍历：");
    first = 1;  // 重新初始化标志
    inorder(root, &first);
    printf("\n");

    // 6. 释放树的所有内存
    freeTree(root);
    root = NULL;  // 避免野指针
    return 0;
}