#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义链表节点
typedef struct Node {
    int data;
    struct Node* next;
} Node;

// 初始化链表（带头节点）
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

// 计算链表长度
int getLength(Node* head) {  //把head传进来的是头节点的指针
    int len = 0;
    Node* p = head->next;  //这里的haed是指向头节点的指针，head->next才是第一个有效节点
                           //头节点是不能变的，所以说要用一个p来指向head，然后再移动
    while (p != NULL) {
        len++;
        p = p->next;
    }
    return len;
}

// 释放链表内存
void freeList(Node* head) {
    Node* p = head;
    while (p != NULL) {
        Node* temp = p;  //temp用来存放p所指向的单个结构体，因为p是可变的，如果直接执行删除p也会跟着被删除
        p = p->next;  
        free(temp);
    }
}

int main() {
    char input[100];  // 存储输入的字符串
    Node* list = initList();

    printf("请输入链表（格式如 1->3->6->4->7):");
    fgets(input, sizeof(input), stdin);  //读取输入字符串
    // 去除输入中的换行符
    input[strcspn(input, "\n")] = '\0';  //原理是找到换行符的位置，然后替换为字符串结束符，并且\0不占用空间！

    // 分割字符串提取数字
    char* token = strtok(input, "->");  // 以 "->" 为分隔符。token指向第一个分割出来的字符串.
                                        //strtok会修改原字符串，把分隔符替换为\0,
                                        //使得每个分割出来的字符串都是一个独立的字符串！
                                        //strtok会修改原字符串，strtok 改 '\0' 的本质 —— 只改 “第一个分割点”，
                                        //而非所有分隔符,所以下面会继续使用->来作为分隔符标准

    while (token != NULL) {
        int num = atoi(token);  // 字符串转整数
        insertTail(list, num);
        token = strtok(NULL, "->");  //继续分割下一个，Null表示继续上次的位置，因为strtok使用的是静态变量！
                                     //strtok 真正 “记住” 的，是 “上一个分割结束的位置”
                                     //（一个指针，指向原始字符串中 “上一个 token 末尾的 \0 后面的字符”）
                                     //这个位置才是下一次分割的 “起点”。
                                
    }

    // 输出结果
    printf("链表长度：%d\n", getLength(list));

    // 释放内存
    freeList(list);
    return 0;
}