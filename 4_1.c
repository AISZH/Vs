#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 堆分配存储的串结构体
typedef struct {
    char *ch;  // 指向堆中存储的字符串
    int length; // 串的长度
} HString;

// 初始化串
void InitString(HString *s) {
    s->ch = NULL;
    s->length = 0;
}

// 创建串（从输入字符串初始化）
int CreateString(HString *s, const char *initStr) {
    // 先释放原有空间
    if (s->ch != NULL) {
        free(s->ch);
        s->ch = NULL;
    }
    
    s->length = strlen(initStr);
    if (s->length == 0) {
        s->ch = NULL;
        return 1; // 空串创建成功
    }
    
    // 分配堆空间（+1用于存储结束符'\0'，方便输出）
    s->ch = (char *)malloc((s->length + 1) * sizeof(char));
    if (s->ch == NULL) {
        printf("内存分配失败，无法创建字符串！\n");
        s->length = 0;
        return 0;
    }
    
    // 复制字符串内容
    strcpy(s->ch, initStr);
    return 1;
}

// 合并串S1和S2到串T
int Concat(HString *T, HString S1, HString S2) {
    // 释放T原有空间
    if (T->ch != NULL) {
        free(T->ch);
        T->ch = NULL;
    }
    
    // 计算合并后的长度
    T->length = S1.length + S2.length;
    if (T->length == 0) {
        T->ch = NULL;
        return 1; // 合并空串成功
    }
    
    // 分配合并所需空间
    T->ch = (char *)malloc((T->length + 1) * sizeof(char));
    if (T->ch == NULL) {
        printf("内存分配失败，合并字符串失败！\n");
        T->length = 0;
        return 0;
    }
    
    // 复制S1内容
    if (S1.length > 0) {
        strcpy(T->ch, S1.ch);
    } else {
        T->ch[0] = '\0'; // 确保空串时的结束符
    }
    
    // 拼接S2内容
    if (S2.length > 0) {
        strcat(T->ch, S2.ch);
    }
    
    return 1;
}

// 打印串
void PrintString(HString s, const char *name) {
    if (s.length == 0 || s.ch == NULL) {
        printf("%s为空串\n", name);
        return;
    }
    printf("%s: %s (长度: %d)\n", name, s.ch, s.length);
}

// 销毁串（释放堆空间）
void DestroyString(HString *s) {
    if (s->ch != NULL) {
        free(s->ch);
        s->ch = NULL;
    }
    s->length = 0;
}

int main() {
    HString S1, S2, T;
    char input1[100], input2[100];
    
    // 初始化串
    InitString(&S1);
    InitString(&S2);
    InitString(&T);
    
    // 输入两个字符串
    printf("请输入第一个字符串S1: ");
    fgets(input1, sizeof(input1), stdin);
    // 去除fgets读取的换行符
    input1[strcspn(input1, "\n")] = '\0';
    
    printf("请输入第二个字符串S2: ");
    fgets(input2, sizeof(input2), stdin);
    input2[strcspn(input2, "\n")] = '\0';
    
    // 创建串S1和S2
    CreateString(&S1, input1);
    CreateString(&S2, input2);
    
    // 打印原始串
    printf("\n原始串：\n");
    PrintString(S1, "S1");
    PrintString(S2, "S2");
    
    // 合并串
    Concat(&T, S1, S2);
    
    // 打印合并结果
    printf("\n合并后的串T: %s\n", T.ch);
    
    // 释放资源
    DestroyString(&S1);
    DestroyString(&S2);
    DestroyString(&T);
    
    return 0;
}