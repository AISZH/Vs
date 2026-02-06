#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 稀疏矩阵元素结构
typedef struct {
    int i, j;  // 行号、列号（从1开始）
    int value; // 元素值
} Triple;

// 稀疏矩阵结构（行逻辑链接顺序表）
typedef struct {
    Triple *data;  // 非零元素
    int *rpos;     // 各行首元素位置
    int mu, nu, tu; // 行数、列数、非零元素数
} RLSMatrix;

// 初始化矩阵
void initMatrix(RLSMatrix *matrix, int mu, int nu, int tu) {
    matrix->mu = mu;
    matrix->nu = nu;
    matrix->tu = tu;
    matrix->data = (Triple *)malloc(tu * sizeof(Triple));
    matrix->rpos = (int *)malloc((mu + 1) * sizeof(int));
    if (!matrix->data || !matrix->rpos) {
        printf("内存分配失败\n");
        exit(1);
    }
}

// 释放矩阵内存
void freeMatrix(RLSMatrix *matrix) {
    free(matrix->data);
    free(matrix->rpos);
}

// 输入矩阵
void inputMatrix(RLSMatrix *matrix) {
    printf("请输入%d个非零元素（行 列 值）：\n", matrix->tu);
    for (int k = 0; k < matrix->tu; k++) {
        scanf("%d %d %d", &matrix->data[k].i, &matrix->data[k].j, &matrix->data[k].value);
    }
    
    // 计算行指针
    int *num = (int *)calloc(matrix->mu + 1, sizeof(int));
    for (int k = 0; k < matrix->tu; k++) {
        num[matrix->data[k].i]++;
    }
    matrix->rpos[1] = 0;
    for (int i = 2; i <= matrix->mu; i++) {
        matrix->rpos[i] = matrix->rpos[i - 1] + num[i - 1];
    }
    free(num);
}

// 矩阵乘法
int multiplyMatrix(RLSMatrix A, RLSMatrix B, RLSMatrix *C) {
    if (A.nu != B.mu) return 0;
    
    int *temp = (int *)calloc(B.nu + 1, sizeof(int));
    Triple *cdata = (Triple *)malloc(A.mu * B.nu * sizeof(Triple));
    if (!temp || !cdata) { exit(1); }
    
    int ctu = 0;
    for (int arow = 1; arow <= A.mu; arow++) {
        memset(temp, 0, (B.nu + 1) * sizeof(int));
        int start = A.rpos[arow];
        int end = (arow < A.mu) ? A.rpos[arow + 1] : A.tu;
        
        for (int p = start; p < end; p++) {
            int acol = A.data[p].j;
            int aval = A.data[p].value;
            int bstart = B.rpos[acol];
            int bend = (acol < B.mu) ? B.rpos[acol + 1] : B.tu;
            
            for (int t = bstart; t < bend; t++) {
                int bcol = B.data[t].j;
                temp[bcol] += aval * B.data[t].value;
            }
        }
        
        for (int j = 1; j <= B.nu; j++) {
            if (temp[j] != 0) {
                cdata[ctu] = (Triple){arow, j, temp[j]};
                ctu++;
            }
        }
    }
    
    initMatrix(C, A.mu, B.nu, ctu);
    memcpy(C->data, cdata, ctu * sizeof(Triple));
    
    // 计算C的行指针
    int *num = (int *)calloc(C->mu + 1, sizeof(int));
    for (int k = 0; k < C->tu; k++) {
        num[C->data[k].i]++;
    }
    C->rpos[1] = 0;
    for (int i = 2; i <= C->mu; i++) {
        C->rpos[i] = C->rpos[i - 1] + num[i - 1];
    }
    free(num);
    free(temp);
    free(cdata);
    return 1;
}

// 以完整矩阵形式输出（含零元素）
void printFullMatrix(RLSMatrix matrix) {
    printf("矩阵(%d行%d列)完整形式：\n", matrix.mu, matrix.nu);
    // 先初始化一个全零矩阵
    int **full = (int **)malloc((matrix.mu + 1) * sizeof(int *));
    for (int i = 1; i <= matrix.mu; i++) {
        full[i] = (int *)calloc(matrix.nu + 1, sizeof(int));
    }
    
    // 填充非零元素
    for (int k = 0; k < matrix.tu; k++) {
        int i = matrix.data[k].i;
        int j = matrix.data[k].j;
        full[i][j] = matrix.data[k].value;
    }
    
    // 打印矩阵（行从1到mu，列从1到nu）
    for (int i = 1; i <= matrix.mu; i++) {
        for (int j = 1; j <= matrix.nu; j++) {
            printf("%4d", full[i][j]);  // 占4位，对齐输出
        }
        printf("\n");
        free(full[i]);
    }
    free(full);
}

int main() {
    RLSMatrix A, B, C;
    int mu, nu, tu;
    
    // 输入矩阵A
    printf("请输入矩阵A的行数、列数、非零元素个数：");
    scanf("%d %d %d", &mu, &nu, &tu);
    initMatrix(&A, mu, nu, tu);
    inputMatrix(&A);
    
    // 输入矩阵B
    printf("请输入矩阵B的行数、列数、非零元素个数：");
    scanf("%d %d %d", &mu, &nu, &tu);
    initMatrix(&B, mu, nu, tu);
    inputMatrix(&B);
    
    // 计算并输出乘积
    if (multiplyMatrix(A, B, &C)) {
        printf("乘积矩阵C：\n");
        printFullMatrix(C);  // 以完整矩阵形式输出
        freeMatrix(&C);
    } else {
        printf("无法相乘（A的列数≠B的行数）\n");
    }
    
    freeMatrix(&A);
    freeMatrix(&B);
    return 0;
}