#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXSIZE 100  // 循环队列最大容量

// 循环队列结构体定义
typedef struct {
    char data[MAXSIZE];  // 存储队列元素（存储姓名首字母或编号）
    int front;           // 队头指针
    int rear;            // 队尾指针
    int count;           // 队列元素个数
} CircularQueue;

// 初始化循环队列
void InitQueue(CircularQueue *q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
    memset(q->data, 0, sizeof(q->data));
}

// 判断队列是否为空
int IsEmpty(CircularQueue *q) {
    return q->count == 0;
}

// 判断队列是否已满
int IsFull(CircularQueue *q) {
    return q->count == MAXSIZE;
}

// 入队操作
int EnQueue(CircularQueue *q, char elem) {
    if (IsFull(q)) {
        printf("队列已满，入队失败！\n");
        return 0;
    }
    q->data[q->rear] = elem;
    q->rear = (q->rear + 1) % MAXSIZE;
    q->count++;
    return 1;
}

// 出队操作
int DeQueue(CircularQueue *q, char *elem) {
    if (IsEmpty(q)) {
        printf("队列为空，出队失败！\n");
        return 0;
    }
    *elem = q->data[q->front];
    q->front = (q->front + 1) % MAXSIZE;
    q->count--;
    return 1;
}

// 获取队头元素
int GetHead(CircularQueue *q, char *elem) {
    if (IsEmpty(q)) {
        printf("队列为空，无法获取队头元素！\n");
        return 0;
    }
    *elem = q->data[q->front];
    return 1;
}

// 获取队列长度
int GetLength(CircularQueue *q) {
    return q->count;
}

// 舞伴配对模拟
void DancePartner() {
    CircularQueue maleQueue, femaleQueue;
    InitQueue(&maleQueue);
    InitQueue(&femaleQueue);
    int maleNum, femaleNum;
    char male, female;
    int round = 1;

    // 输入男士和女士人数及信息
    printf("请输入男士人数: ");
    scanf("%d", &maleNum);
    printf("请输入%d位男士的姓名首字母(连续输入，如ABC): ", maleNum);
    getchar();  // 吸收回车
    for (int i = 0; i < maleNum; i++) {
        scanf("%c", &male);
        EnQueue(&maleQueue, male);
    }

    printf("请输入女士人数: ");
    scanf("%d", &femaleNum);
    printf("请输入%d位女士的姓名首字母(连续输入，如ABC): ", femaleNum);
    getchar();  // 吸收回车
    for (int i = 0; i < femaleNum; i++) {
        scanf("%c", &female);
        EnQueue(&femaleQueue, female);
    }

    // 开始配对
    while (!IsEmpty(&maleQueue) && !IsEmpty(&femaleQueue)) {
        printf("\n===== 第%d轮舞会 =====\n", round);
        printf("当前排队情况:\n");
        printf("男士队列: %d人\n", GetLength(&maleQueue));
        printf("女士队列: %d人\n", GetLength(&femaleQueue));
        
        // 本轮配对次数（取两队中人数较少的数量）
        int pairCount = GetLength(&maleQueue) < GetLength(&femaleQueue) 
                      ? GetLength(&maleQueue) 
                      : GetLength(&femaleQueue);
        
        printf("本轮配对结果:\n");
        for (int i = 0; i < pairCount; i++) {
            DeQueue(&maleQueue, &male);
            DeQueue(&femaleQueue, &female);
            printf("舞伴 %d: 男士%c 和 女士%c\n", i + 1, male, female);
        }
        
        round++;
        
        // 询问是否继续下一轮
        if (!IsEmpty(&maleQueue) && !IsEmpty(&femaleQueue)) {
            char choice;
            printf("\n是否进行下一轮配对(y/n): ");
            scanf(" %c", &choice);
            if (choice != 'y' && choice != 'Y') {
                break;
            }
        }
    }

    // 输出剩余未配对人员
    if (!IsEmpty(&maleQueue)) {
        printf("\n舞会结束，剩余未配对男士: %d人\n", GetLength(&maleQueue));
    }
    if (!IsEmpty(&femaleQueue)) {
        printf("\n舞会结束，剩余未配对女士: %d人\n", GetLength(&femaleQueue));
    }
    if (IsEmpty(&maleQueue) && IsEmpty(&femaleQueue)) {
        printf("\n舞会结束，所有人员均已配对成功！\n");
    }
}

// 循环队列基本操作测试
void QueueTest() {
    CircularQueue q;
    InitQueue(&q);
    int choice;
    char elem;

    while (1) {
        printf("\n===== 循环队列基本操作 =====\n");
        printf("1. 入队\n");
        printf("2. 出队\n");
        printf("3. 获取队头元素\n");
        printf("4. 获取队列长度\n");
        printf("0. 返回主菜单\n");
        printf("请选择操作: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("请输入要入队的元素(单个字符): ");
                getchar();  // 吸收回车
                scanf("%c", &elem);
                if (EnQueue(&q, elem)) {
                    printf("元素'%c'入队成功！\n", elem);
                }
                break;
            case 2:
                if (DeQueue(&q, &elem)) {
                    printf("出队成功，出队元素为: '%c'\n", elem);
                }
                break;
            case 3:
                if (GetHead(&q, &elem)) {
                    printf("队头元素为: '%c'\n", elem);
                }
                break;
            case 4:
                printf("当前队列长度为: %d\n", GetLength(&q));
                break;
            case 0:
                printf("返回主菜单...\n");
                return;
            default:
                printf("无效的选择，请重新输入！\n");
        }
    }
}

// 主菜单
void MainMenu() {
    printf("\n===== 循环队列操作系统 =====\n");
    printf("1. 舞伴配对模拟\n");
    printf("2. 循环队列基本操作测试\n");
    printf("0. 退出程序\n");
    printf("请选择操作: ");
}

int main() {
    int choice;
    while (1) {
        MainMenu();
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                DancePartner();
                break;
            case 2:
                QueueTest();
                break;
            case 0:
                printf("程序已退出，谢谢使用！\n");
                return 0;
            default:
                printf("无效的选择，请重新输入！\n");
        }
    }
}