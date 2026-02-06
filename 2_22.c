#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义链表节点
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// 初始化带头节点的链表
Node* initList() {
    Node* head = (Node*)malloc(sizeof(Node));
    head->next = NULL;
    return head;
}

// 尾部插入节点
void insertTail(Node* head, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    Node* p = head;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = newNode;
}

// 就地逆置单链表（核心函数）
void reverseList(Node* head) {
    if (head == NULL || head->next == NULL || head->next->next == NULL) {
        return; // 空链表或只有一个节点，无需逆置
    }

    Node* prev = NULL;    // 前一个节点（初始为NULL）
    Node* curr = head->next; // 当前节点（从第一个有效节点开始）
    Node* next = NULL;    // 下一个节点（临时保存）

    while (curr != NULL) {
        next = curr->next; // 保存下一个节点的地址
        curr->next = prev; // 当前节点指针反向（指向前一个节点）
        prev = curr;       // 前指针后移
        curr = next;       // 当前指针后移
    }

    // 原头节点指向新的头节点（原尾节点）
    head->next = prev;
}

// 打印链表（格式：1->3->6->4->7）
void printList(Node* head) {
    Node* p = head->next;
    while (p != NULL) {
        printf("%d", p->data);
        if (p->next != NULL) {
            printf("->");
        }
        p = p->next;
    }
    printf("\n");
}

// 释放链表内存
void freeList(Node* head) {
    Node* p = head;
    while (p != NULL) {
        Node* temp = p;
        p = p->next;
        free(temp);
    }
}

// 从"1->3->6->4->7"格式字符串构建链表
void buildListFromStr(Node* head, const char* input) {
    char str[100];
    strcpy(str, input); // 复制输入字符串用于分割
    char* token = strtok(str, "->");
    while (token != NULL) {
        int num = atoi(token);
        insertTail(head, num);
        token = strtok(NULL, "->");
    }
}

int main() {
    Node* list = initList();
    char input[100];

    printf("请输入链表（格式如 1->3->6->4->7):");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // 去除换行符

    // 构建链表
    buildListFromStr(list, input);
    printf("原链表：");
    printList(list);

    // 就地逆置
    reverseList(list);
    printf("逆置后：");
    printList(list);

    // 释放内存
    freeList(list);
    return 0;
}