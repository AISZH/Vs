#include <stdio.h>
#include <stdlib.h>
#define MAXSIZE 100

typedef struct {
    int data[MAXSIZE];  
    int top;            // 栈顶指针，-1表示空栈
} SeqStack;

// 初始化栈
void InitStack(SeqStack *s) {
    s->top = -1;  // 空栈状态
}


int IsEmpty(SeqStack *s) {
    return s->top == -1;
}


int IsFull(SeqStack *s) {
    return s->top == MAXSIZE - 1;
}

// 入栈操作
int Push(SeqStack *s, int elem) {
    if (IsFull(s)) {
        printf("栈已满，入栈失败!\n");
        return 0;
    }
    s->data[++s->top] = elem;  // 栈顶指针先加1，再存入元素
    return 1;
}

// 出栈操作
int Pop(SeqStack *s, int *elem) {
    if (IsEmpty(s)) {
        printf("栈为空，出栈失败!\n");
        return 0;
    }
    *elem = s->data[s->top--];  // 先取出栈顶元素，栈顶指针再减1
    return 1;
}

// 取栈顶元素
int GetTop(SeqStack *s, int *elem) {
    if (IsEmpty(s)) {
        printf("栈为空，无法获取栈顶元素!\n");
        return 0;
    }
    *elem = s->data[s->top];  // 仅获取栈顶元素，不改变栈顶指针
    return 1;
}

// 十进制转二进制（利用栈实现）
void DecToBin(int num) {
    SeqStack s;
    InitStack(&s);
    int remainder; 
    if (num == 0) {
        Push(&s, 0);
    } else {
        int n = num < 0 ? -num : num;  // 处理负数
        while (n > 0) {
            remainder = n % 2;
            Push(&s, remainder);
            n = n / 2;
        }
    }
    
    // 输出转换结果（栈中元素出栈）
    printf("%d转化为二进制数为: ", num);
    if (num < 0) {
        printf("-");  // 负数添加负号
    }
    while (!IsEmpty(&s)) {
        Pop(&s, &remainder);
        printf("%d", remainder);
    }
    printf("\n");
}

// 菜单界面
void Menu() {
    printf("1. 入栈\n");
    printf("2. 出栈\n");
    printf("3. 取栈顶元素\n");
    printf("4. 十进制转二进制\n");
    printf("0. 退出程序\n");
    printf("请选择操作(0-4): ");
}

int main() {
    SeqStack s;
    InitStack(&s);
    int choice, elem;
    
    while (1) {
        Menu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:  // 入栈
                printf("请输入要入栈的元素: ");
                scanf("%d", &elem);
                if (Push(&s, elem)) {
                    printf("入栈成功!\n");
                }
                break;
                
            case 2:  // 出栈
                if (Pop(&s, &elem)) {
                    printf("出栈成功，出栈元素为: %d\n", elem);
                }
                break;
                
            case 3:  // 取栈顶元素
                if (GetTop(&s, &elem)) {
                    printf("栈顶元素为: %d\n", elem);
                }
                break;
                
            case 4:  // 十进制转二进制
                printf("请输入要转换的十进制数: ");
                scanf("%d", &elem);
                printf("数制转换(10→2)\n");
                DecToBin(elem);
                break;
                
            case 0:  // 退出程序
                printf("程序已退出，谢谢使用!\n");
                return 0;
                
            default:
                printf("无效的选择，请重新输入!\n");
        }
    }
}