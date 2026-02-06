#include <stdio.h>
#include <stdlib.h>  //用于结构体的头文件

#define MAXSIZE 100  // 宏定义：顺序表最大容量=100

typedef struct {
    int data[MAXSIZE];  // 顺序表存储空间。此时data是一个没有数据的空数组，但是是有空间的为100个int类型数据
    int length;  // 顺序表当前长度，这个后面是为了记录顺序表中实际存储了多少个数据，同时也方便后续插入数据时判断是否已满
} SqList;

// 初始化顺序表
void InitList(SqList *L) {  //L表示顺序表变量的地址，这里的L不是头指针的意思，而是指向顺序表结构体的指针
    L->length = 0;  // 顺序表初始长度为0,用于后续插入数据
}

// 插入元素并保持有序
int InsertSorted(SqList *L, int x) {
    if (L->length >= MAXSIZE) {
        printf("顺序表已满，无法插入！\n");
        return 0;  // 插入失败
    }
    
    // 查找插入位置
    int i = 0;
    while (i < L->length && L->data[i] < x) {
        i++;  //找到第一个大于等于x的位置
    }
    
    // 移动元素,把i后面的元素都往后移动一位
    for (int j = L->length; j > i; j--) {
        L->data[j] = L->data[j - 1];
    }
    
    // 插入元素(一定要先移动元素后再插入)
    L->data[i] = x;
    L->length++;
    return 1;  // 插入成功，一定要返回1来回应int类型的函数
}

// 打印顺序表
void PrintList(SqList *L) {
    if (L->length == 0) {
        printf("顺序表为空！\n");
        return;  //不要用return 0; 因为函数返回类型是void
    }
    for (int i = 0; i < L->length; i++) {
        if (i > 0) {
            printf("->");
        }
        printf("%d", L->data[i]);
    }
    printf("\n");
}

int main() {
    SqList L;  // 声明顺序表变量
    InitList(&L);  // 初始化顺序表L
    
    // 手动输入原始顺序表元素
    int n;
    printf("请输入原始有序顺序表的元素个数（不超过%d):", MAXSIZE);
    scanf("%d", &n);
    if (n < 0 || n > MAXSIZE) {
        printf("元素个数输入有误！\n");
        return 1;  //return 1表示程序异常终止,return 0表示程序正常终止
    }
    int num;
    printf("请按递增顺序输入%d个元素(用空格分隔):", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &num);
        L.data[i] = num;  //这里用.data是因为L是顺序表变量，不是指针，而在之前的函数中用->是因为传进去的是指针
            L.length = n;  //这里也是同理用.length
    }
    printf("输入的有序顺序表：");
    PrintList(&L);  //&L表示取变量L的地址再打印
    
    // 输入要插入的元素
    int x;
    printf("请输入要插入的元素x:");
    scanf("%d", &x);
    
    // 插入操作
    if (InsertSorted(&L, x)) {
        printf("插入后的有序顺序表：");
        PrintList(&L);
    }
    
    return 0;
}