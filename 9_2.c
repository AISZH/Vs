#include <stdio.h>
#include <stdlib.h>
#include <limits.h>  // 用于INT_MIN

// 二叉树节点结构
typedef struct BiTNode {
    int data;               // 节点值
    struct BiTNode *lchild; // 左孩子
    struct BiTNode *rchild; // 右孩子
} BiTNode, *BiTree;

// 创建二叉树（按先序遍历输入，空节点用-1表示）
void CreateBiTree(BiTree *T) {
    int val;
    scanf("%d", &val);
    if (val == -1) {        // -1表示空节点
        *T = NULL;
        return;
    }
    *T = (BiTNode *)malloc(sizeof(BiTNode));
    (*T)->data = val;
    CreateBiTree(&(*T)->lchild);  // 递归创建左子树
    CreateBiTree(&(*T)->rchild);  // 递归创建右子树
}

// 核心算法：中序遍历验证二叉排序树
// 思路：二叉排序树的中序遍历是严格升序的
// prev: 保存上一个节点的值（用指针传递，保证递归中共享）
int isBST(BiTree T, int *prev) {
    if (T == NULL) {        // 空树是二叉排序树
        return 1;
    }

    // 先遍历左子树
    if (!isBST(T->lchild, prev)) {
        return 0;
    }

    // 检查当前节点是否大于前一个节点（升序）
    if (T->data <= *prev) { // 等于也不满足（二叉排序树不允许重复值）
        return 0;
    }
    *prev = T->data;        // 更新前一个节点值

    // 再遍历右子树
    return isBST(T->rchild, prev);
}

// 封装函数：对外提供简单接口
int isBinarySortTree(BiTree T) {
    int prev = INT_MIN;     // 初始化为最小整数
    return isBST(T, &prev);
}

// 测试主函数
int main() {
    BiTree T;
    printf("===== 判别二叉树是否为二叉排序树 =====\n");
    printf("请按先序遍历输入二叉树节点（空节点输入-1，如：5 3 2 -1 -1 4 -1 -1 7 -1 -1）：\n");
    CreateBiTree(&T);

    if (isBinarySortTree(T)) {
        printf("该二叉树是二叉排序树！\n");
    } else {
        printf("该二叉树不是二叉排序树！\n");
    }

    return 0;
}