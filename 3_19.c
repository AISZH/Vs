#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义顺序表结构（存储表达式）
typedef struct {
    char* data;   // 存储表达式字符
    int length;   // 表达式长度
    int capacity; // 容量
} SeqList;

// 初始化顺序表
SeqList* initSeqList(int capacity) {
    SeqList* list = (SeqList*)malloc(sizeof(SeqList));
    list->data = (char*)malloc(sizeof(char) * capacity);
    list->length = 0;
    list->capacity = capacity;
    return list;
}

// 向顺序表添加字符
void addChar(SeqList* list, char c) {
    if (list->length >= list->capacity) {
        // 扩容（翻倍容量）
        list->capacity *= 2;
        list->data = (char*)realloc(list->data, sizeof(char) * list->capacity);
    }
    list->data[list->length++] = c;
}

// 定义栈结构（存储左括号）
typedef struct {
    char* data;
    int top;       // 栈顶指针（-1表示空栈）
    int capacity;
} Stack;

// 初始化栈
Stack* initStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->data = (char*)malloc(sizeof(char) * capacity);
    stack->top = -1;
    stack->capacity = capacity;
    return stack;
}

// 入栈
void push(Stack* stack, char c) {
    if (stack->top == stack->capacity - 1) {
        stack->capacity *= 2;
        stack->data = (char*)realloc(stack->data, sizeof(char) * stack->capacity);
    }
    stack->data[++stack->top] = c;
}

// 出栈
void pop(Stack* stack) {
    if (stack->top != -1) {
        stack->top--;
    }
}

// 获取栈顶元素
char getTop(Stack* stack) {
    if (stack->top == -1) {
        return '\0'; // 空栈返回空字符
    }
    return stack->data[stack->top];
}

// 判别括号是否正确配对
int isBracketsMatched(SeqList* expr) {
    Stack* stack = initStack(expr->length); // 栈容量至少为表达式长度

    for (int i = 0; i < expr->length; i++) {
        char c = expr->data[i];
        // 左括号入栈
        if (c == '(' || c == '[' || c == '{') {
            push(stack, c);
        }
        // 右括号检查匹配
        else if (c == ')' || c == ']' || c == '}') {
            if (stack->top == -1) {
                // 右括号无对应的左括号
                free(stack->data);
                free(stack);
                return 0;
            }
            char top = getTop(stack);
            // 检查是否匹配
            if ((c == ')' && top == '(') || 
                (c == ']' && top == '[') || 
                (c == '}' && top == '{')) {
                pop(stack); // 匹配则出栈
            } else {
                // 类型不匹配
                free(stack->data);
                free(stack);
                return 0;
            }
        }
        // 忽略其他字符（数字、运算符、空格等）
    }

    // 所有左括号必须匹配完成（栈为空）
    int result = (stack->top == -1) ? 1 : 0;
    free(stack->data);
    free(stack);
    return result;
}

int main() {
    // 初始化顺序表（存储表达式）
    SeqList* expr = initSeqList(100);
    char input[1000];

    printf("请输入算术表达式：");
    fgets(input, sizeof(input), stdin);
    // 去除换行符
    input[strcspn(input, "\n")] = '\0';

    // 将输入的表达式存入顺序表
    for (int i = 0; i < strlen(input); i++) {
        addChar(expr, input[i]);
    }

    // 判断括号是否配对
    int matched = isBracketsMatched(expr);
    printf("输出：%s\n", matched ? "True" : "False");

    // 释放内存
    free(expr->data);
    free(expr);
    return 0;
}