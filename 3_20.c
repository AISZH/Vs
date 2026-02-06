#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>  // 用于处理字符判断

#define MAX_ROW 100  // 最大行数
#define MAX_COL 100  // 最大列数

// 队列节点结构，存储坐标
typedef struct {
    int x;
    int y;
} Node;

// 循环队列结构
typedef struct {
    Node data[MAX_ROW * MAX_COL];  // 存储队列元素
    int front;                     // 队头指针
    int rear;                      // 队尾指针
    int count;                     // 元素数量
} Queue;

// 初始化队列
void initQueue(Queue *q) {
    q->front = 0;
    q->rear = 0;
    q->count = 0;
}

// 入队操作
void enQueue(Queue *q, int x, int y) {
    q->data[q->rear].x = x;
    q->data[q->rear].y = y;
    q->rear = (q->rear + 1) % (MAX_ROW * MAX_COL);
    q->count++;
}

// 出队操作
Node deQueue(Queue *q) {
    Node temp = q->data[q->front];
    q->front = (q->front + 1) % (MAX_ROW * MAX_COL);
    q->count--;
    return temp;
}

// 判断队列是否为空
int isEmpty(Queue *q) {
    return q->count == 0;
}

// 清除输入缓冲区的剩余字符（包括换行符）
void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// 区域颜色置换函数
void replaceColor(int g[MAX_ROW][MAX_COL], int m, int n, 
                 int i0, int j0, int newColor) {
    // 检查输入坐标合法性（注意：如果用户习惯从1开始计数，这里可以调整为i0-1和j0-1）
    if (i0 < 0 || i0 >= m || j0 < 0 || j0 >= n) {
        printf("坐标超出图像范围！\n");
        return;
    }
    
    int originalColor = g[i0][j0];
    // 如果目标颜色与原始颜色相同，无需置换
    if (originalColor == newColor) {
        printf("目标颜色与原始颜色相同，无需置换！\n");
        return;
    }
    
    Queue q;
    initQueue(&q);
    // 标记数组：记录已访问的点，避免重复处理
    int visited[MAX_ROW][MAX_COL] = {0};
    
    // 起始点入队
    enQueue(&q, i0, j0);
    visited[i0][j0] = 1;
    
    // 四邻接方向：上、下、左、右
    int dirs[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    
    // 广度优先搜索
    while (!isEmpty(&q)) {
        Node current = deQueue(&q);
        int x = current.x;
        int y = current.y;
        
        // 置换当前点颜色
        g[x][y] = newColor;
        
        // 检查四个方向的邻接点
        for (int i = 0; i < 4; i++) {
            int nx = x + dirs[i][0];
            int ny = y + dirs[i][1];
            
            // 检查邻接点是否在图像范围内、未被访问且颜色与原始颜色相同
            if (nx >= 0 && nx < m && ny >= 0 && ny < n &&
                !visited[nx][ny] && g[nx][ny] == originalColor) {
                enQueue(&q, nx, ny);
                visited[nx][ny] = 1;
            }
        }
    }
}

// 打印图像矩阵
void printImage(int g[MAX_ROW][MAX_COL], int m, int n) {
    printf("图像矩阵：\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", g[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int g[MAX_ROW][MAX_COL];
    int m, n;  // 行数和列数
    int i0, j0;  // 目标点坐标
    int newColor;  // 新颜色
    
    // 输入图像尺寸
    printf("请输入图像的行数和列数（用空格分隔）：");
    scanf("%d %d", &m, &n);
    clearBuffer();  // 清除输入缓冲区的换行符
    
    // 输入图像矩阵
    printf("请输入%d行%d列的图像矩阵（每行元素用空格分隔）：\n", m, n);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &g[i][j]);
        }
        clearBuffer();  // 清除每行输入后的换行符
    }
    
    // 输入目标点坐标
    printf("请输入目标点坐标(i0, j0)（用空格分隔，从0开始计数）：");
    scanf("%d %d", &i0, &j0);
    clearBuffer();  // 关键：清除坐标输入后的换行符
    
    // 输入新颜色
    printf("请输入要置换的新颜色：");
    scanf("%d", &newColor);
    clearBuffer();
    
    // 打印原始图像
    printf("\n置换前的");
    printImage(g, m, n);
    
    // 执行颜色置换
    replaceColor(g, m, n, i0, j0, newColor);
    
    // 打印置换后的图像
    printf("\n置换后的");
    printImage(g, m, n);
    
    return 0;
}