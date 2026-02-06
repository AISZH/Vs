#include <stdio.h>
#include <stdlib.h>

// 链队列节点结构体
typedef struct Node {
    int data;               // 存储客户编号
    struct Node *next;      // 指向后继节点
} Node;

// 链队列结构体（包含队头、队尾指针和队列长度）
typedef struct {
    Node *front;            // 队头指针
    Node *rear;             // 队尾指针
    int length;             // 队列长度
} LinkQueue;

// 初始化队列
void InitQueue(LinkQueue *q) {
    q->front = q->rear = (Node *)malloc(sizeof(Node));  // 创建头节点
    if (q->front == NULL) {
        printf("内存分配失败！\n");
        exit(1);
    }
    q->front->next = NULL;  // 头节点后继为空
    q->length = 0;          // 初始长度为0
}

// 入队操作
int EnQueue(LinkQueue *q, int elem) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("内存分配失败，入队失败！\n");
        return 0;
    }
    newNode->data = elem;
    newNode->next = NULL;
    
    q->rear->next = newNode;  // 新节点加入队尾
    q->rear = newNode;        // 更新队尾指针
    q->length++;              // 长度加1
    return 1;
}

// 出队操作
int DeQueue(LinkQueue *q, int *elem) {
    if (q->length == 0) {     // 队列为空
        printf("队列为空，出队失败！\n");
        return 0;
    }
    
    Node *temp = q->front->next;  // 指向队头元素
    *elem = temp->data;           // 获取队头元素值
    q->front->next = temp->next;  // 更新队头指针
    
    // 如果队尾是唯一元素，出队后队尾指向头节点
    if (q->rear == temp) {
        q->rear = q->front;
    }
    
    free(temp);          // 释放节点内存
    q->length--;         // 长度减1
    return 1;
}

// 获取队头元素
int GetHead(LinkQueue *q, int *elem) {
    if (q->length == 0) {
        printf("队列为空，无法获取队头元素！\n");
        return 0;
    }
    *elem = q->front->next->data;  // 直接获取队头元素值
    return 1;
}

// 获取队列长度
int GetLength(LinkQueue *q) {
    return q->length;
}

// 银行排队系统模拟
void BankQueueSimulation() {
    LinkQueue q;
    InitQueue(&q);
    int choice;
    int customerNum = 0;  // 客户编号计数器
    int currentCustomer = 0;  // 当前服务的客户编号
    
    while (1) {
        printf("\n ===== 银行排队系统 =====\n");
        printf("\n当前排队人数: %d\n", GetLength(&q));
        printf("1. 客户取号排队\n");
        printf("2. 服务下一个客户\n");
        printf("3. 查看当前服务客户\n");
        printf("0. 返回主菜单\n");
        printf("请选择操作: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:  // 客户取号排队
                customerNum++;
                EnQueue(&q, customerNum);
                printf("客户%d已取号，当前排队号码: %d\n", customerNum, customerNum);
                printf("当前排队人数: %d\n", GetLength(&q));
                break;
                
            case 2:  // 服务下一个客户
                if (DeQueue(&q, &currentCustomer)) {
                    printf("正在为客户%d服务\n", currentCustomer);
                    printf("当前排队人数: %d\n", GetLength(&q));
                } else {
                    currentCustomer = 0;  // 无客户时重置当前服务客户
                }
                break;
                
            case 3:  // 查看当前服务客户
                if (currentCustomer != 0) {
                    printf("当前正在服务的客户是: %d\n", currentCustomer);
                } else {
                    printf("当前没有正在服务的客户\n");
                }
                break;
                
            case 0:  // 返回主菜单
                printf("返回主菜单...\n");
                return;
                
            default:
                printf("无效的选择，请重新输入！\n");
        }
    }
}

// 主菜单
void MainMenu() {
    printf("\n==== 链队列操作菜单 ====\n");
    printf("1. 入队操作\n");
    printf("2. 出队操作\n");
    printf("3. 获取队头元素\n");
    printf("4. 获取队列长度\n");
    printf("5. 银行排队模拟\n");
    printf("0. 退出程序\n");
    printf("请选择操作: ");
}

int main() {
    LinkQueue q;
    InitQueue(&q);
    int choice, elem;
    
    while (1) {
        MainMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:  // 入队操作
                printf("请输入要入队的元素: ");
                scanf("%d", &elem);
                if (EnQueue(&q, elem)) {
                    printf("元素%d入队成功！\n", elem);
                }
                break;
                
            case 2:  // 出队操作
                if (DeQueue(&q, &elem)) {
                    printf("出队成功，出队元素为: %d\n", elem);
                }
                break;
                
            case 3:  // 获取队头元素
                if (GetHead(&q, &elem)) {
                    printf("队头元素为: %d\n", elem);
                }
                break;
                
            case 4:  // 获取队列长度
                printf("当前队列长度为: %d\n", GetLength(&q));
                break;
                
            case 5:  // 银行排队模拟
                BankQueueSimulation();
                break;
                
            case 0:  // 退出程序
                printf("程序已退出，谢谢使用！\n");
                // 释放队列内存
                while (q.front != q.rear) {
                    Node *temp = q.front->next;
                    q.front->next = temp->next;
                    free(temp);
                }
                free(q.front);
                return 0;
                
            default:
                printf("无效的选择，请重新输入！\n");
        }
    }
}