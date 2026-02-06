#include <stdio.h>
#include <stdlib.h>

// 单链表节点结构
typedef struct LNode {
    int data;
    struct LNode *next;
} LNode, *LinkList;

// 创建单链表（尾插法）
void CreateLinkList(LinkList *L) {
    *L = (LNode *)malloc(sizeof(LNode)); // 头节点
    (*L)->next = NULL;
    LNode *tail = *L; // 尾指针

    int n, val;
    printf("请输入链表节点个数：");
    scanf("%d", &n);
    printf("请输入%d个节点值：", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &val);
        LNode *p = (LNode *)malloc(sizeof(LNode));
        p->data = val;
        p->next = NULL;
        tail->next = p;
        tail = p;
    }
}

// 打印单链表
void PrintLinkList(LinkList L) {
    LNode *p = L->next;
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

// 单链表简单选择排序
void SelectSortLinkList(LinkList L) {
    if (L->next == NULL || L->next->next == NULL) {
        return; // 空链表或只有一个节点，无需排序
    }

    LNode *p = L->next; // 未排序部分的起始节点
    while (p != NULL) {
        // 1. 找到未排序部分的最小值节点
        LNode *minNode = p;    // 最小值节点
        LNode *q = p->next;    // 遍历指针
        while (q != NULL) {
            if (q->data < minNode->data) {
                minNode = q;
            }
            q = q->next;
        }

        // 2. 交换当前节点和最小值节点的值（无需移动节点）
        if (minNode != p) {
            int temp = p->data;
            p->data = minNode->data;
            minNode->data = temp;
        }

        // 3. 未排序部分后移
        p = p->next;
    }
}

// 测试主函数
int main() {
    LinkList L;
    printf("===== 单链表简单选择排序 =====\n");
    CreateLinkList(&L);

    printf("排序前链表：");
    PrintLinkList(L);

    SelectSortLinkList(L);

    printf("排序后链表：");
    PrintLinkList(L);

    return 0;
}