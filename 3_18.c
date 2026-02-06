#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 定义栈结构（用于存储左括号）
typedef struct Stack {
    char* data;  // 存储括号的数组
    int top;     // 栈顶指针（-1表示空栈）
    int capacity;// 栈的容量
} Stack;

// 初始化栈
Stack* initStack(int capacity) {
    Stack* stack = (Stack*)malloc(sizeof(Stack));
    stack->data = (char*)malloc(sizeof(char) * capacity);
    stack->top = -1;
    stack->capacity = capacity;
    return stack;
}

// 入栈操作
void push(Stack* stack, char c) {
    if (stack->top == stack->capacity - 1) {
        // 栈满时扩容（简单处理：翻倍容量）
        stack->capacity *= 2;
        stack->data = (char*)realloc(stack->data, sizeof(char) * stack->capacity);
    }
    stack->data[++stack->top] = c;
}

// 出栈操作
char pop(Stack* stack) {
    if (stack->top == -1) {
        return '\0'; // 空栈返回空字符
    }
    return stack->data[stack->top--];
}

// 获取栈顶元素（不出栈）
char getTop(Stack* stack) {
    if (stack->top == -1) {
        return '\0'; // 空栈返回空字符
    }
    return stack->data[stack->top];
}

// 检查括号是否配对
int isParenthesesMatched(const char* expr) {
    int len = strlen(expr);
    Stack* stack = initStack(len); // 栈容量至少为表达式长度

    for (int i = 0; i < len; i++) {
        char c = expr[i];
        if (c == '(' || c == '[' || c == '{') {
            // 左括号入栈
            push(stack, c);
        } else if (c == ')' || c == ']' || c == '}') {
            // 右括号：检查与栈顶左括号是否匹配
            if (stack->top == -1) {
                // 栈为空，无对应的左括号
                free(stack->data);
                free(stack);
                return 0; // 不配对
            }
            char top = getTop(stack);
            if ((c == ')' && top == '(') || 
                (c == ']' && top == '[') || 
                (c == '}' && top == '{')) {
                // 匹配则出栈
                pop(stack);
            } else {
                // 不匹配
                free(stack->data);
                free(stack);
                return 0;
            }
        }
        // 忽略其他字符（如数字、运算符等）
    }

    // 遍历结束后，栈必须为空才表示所有括号配对
    int result = (stack->top == -1) ? 1 : 0;
    free(stack->data);
    free(stack);
    return result;
}

int main() {
    char expr[1000];
    printf("请输入表达式：");
    fgets(expr, sizeof(expr), stdin);
    // 去除输入中的换行符
    expr[strcspn(expr, "\n")] = '\0';

    int matched = isParenthesesMatched(expr);
    printf("输出：%s\n", matched ? "True" : "False");

    return 0;
}