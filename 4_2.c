#include <stdio.h>
#include <stdlib.h>

#define MAX_TERMS 100  // 最大非零元素个数

// 三元组结构体
typedef struct {
    int row;    // 行号
    int col;    // 列号
    int value;  // 元素值
} Triple;

// 稀疏矩阵结构体（三元组表）
typedef struct {
    Triple data[MAX_TERMS];  // 存储非零元素,是一个嵌套结构体数组
    int rows;                // 矩阵行数
    int cols;                // 矩阵列数
    int nums;                // 非零元素个数
} SparseMatrix;

// 初始化稀疏矩阵
void InitSparseMatrix(SparseMatrix *matrix) {
    matrix->rows = 0;
    matrix->cols = 0;
    matrix->nums = 0;
    for (int i = 0; i < MAX_TERMS; i++) {
        matrix->data[i].row = 0;
        matrix->data[i].col = 0;
        matrix->data[i].value = 0;
    }
}

// 输入稀疏矩阵并转换为三元组存储
void InputSparseMatrix(SparseMatrix *matrix) {
    printf("请输入矩阵的行数和列数: ");
    scanf("%d %d", &matrix->rows, &matrix->cols);
    
    printf("请按行输入矩阵元素（共%d行%d列）: \n", matrix->rows, matrix->cols);
    int value;
    matrix->nums = 0;  // 初始化非零元素计数
    
    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            scanf("%d", &value);
            if (value != 0) {  // 只存储非零元素
                matrix->data[matrix->nums].row = i;
                matrix->data[matrix->nums].col = j;
                matrix->data[matrix->nums].value = value;
                matrix->nums++;
                
                if (matrix->nums >= MAX_TERMS) {
                    printf("警告：非零元素超过最大限制，后续元素将被忽略！\n");
                    return;
                }
            }
        }
    }
}

// 稀疏矩阵转置（快速转置法）
void TransposeSparseMatrix(SparseMatrix *original, SparseMatrix *transposed) {
    InitSparseMatrix(transposed);
    transposed->rows = original->cols;  // 转置后行数=原列数
    transposed->cols = original->rows;  // 转置后列数=原行数
    transposed->nums = original->nums;  // 非零元素个数不变
    
    if (original->nums == 0) {
        return;  // 空矩阵无需转置
    }
    
    // 统计每列非零元素个数
    int *colCount = (int *)calloc(original->cols, sizeof(int));
    // 记录每列第一个非零元素在转置矩阵中的位置
    int *rowStart = (int *)calloc(original->cols, sizeof(int));
    
    // 统计每列非零元素数量
    for (int i = 0; i < original->nums; i++) {
        int col = original->data[i].col;
        colCount[col]++;
    }
    
    // 计算每列第一个非零元素的存储位置
    rowStart[0] = 0;
    for (int i = 1; i < original->cols; i++) {
        rowStart[i] = rowStart[i - 1] + colCount[i - 1];
    }
    
    // 填充转置矩阵
    for (int i = 0; i < original->nums; i++) {
        int col = original->data[i].col;  // 原列号作为转置后的行号
        int pos = rowStart[col];          // 获取存储位置
        
        transposed->data[pos].row = col;
        transposed->data[pos].col = original->data[i].row;  // 原行号作为转置后的列号
        transposed->data[pos].value = original->data[i].value;
        
        rowStart[col]++;  // 更新下一个元素的位置
    }
    
    free(colCount);
    free(rowStart);
}

// 从三元组输出矩阵形式
void PrintMatrix(SparseMatrix *matrix) {
    int index = 0;  // 三元组索引
    printf("矩阵形式:\n");
    for (int i = 0; i < matrix->rows; i++) {
        for (int j = 0; j < matrix->cols; j++) {
            // 找到对应位置的非零元素
            if (index < matrix->nums && 
                matrix->data[index].row == i && 
                matrix->data[index].col == j) {
                printf("%d ", matrix->data[index].value);
                index++;
            } else {
                printf("0 ");  // 零元素
            }
        }
        printf("\n");
    }
}

// 输出三元组形式
void PrintTriple(SparseMatrix *matrix) {
    printf("三元组形式（行, 列, 值）:\n");
    printf("(行数: %d, 列数: %d, 非零元素数: %d)\n", 
           matrix->rows, matrix->cols, matrix->nums);
    for (int i = 0; i < matrix->nums; i++) {
        printf("(%d, %d, %d) ", 
               matrix->data[i].row, 
               matrix->data[i].col, 
               matrix->data[i].value);
    }
    printf("\n");
}

int main() {
    SparseMatrix original, transposed;
    InitSparseMatrix(&original);
    InitSparseMatrix(&transposed);
    
    // 输入原始矩阵
    InputSparseMatrix(&original);
    
    // 打印原始矩阵信息
    printf("\n原始矩阵：\n");
    PrintTriple(&original);
    PrintMatrix(&original);
    
    // 矩阵转置
    TransposeSparseMatrix(&original, &transposed);
    
    // 打印转置矩阵信息
    printf("\n转置矩阵：\n");
    PrintTriple(&transposed);
    PrintMatrix(&transposed);
    
    return 0;
}