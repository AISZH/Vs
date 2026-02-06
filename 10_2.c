#include <stdio.h>
#include <stdlib.h>

#define MIN_SIZE 10 

// 数组打印函数
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// 1. 折半插入排序
void binaryInsertSort(int arr[], int n) {
    int i, j, low, high, mid, temp;
    for (i = 1; i < n; i++) {
        temp = arr[i];         
        high = i - 1;

        while (low <= high) {
            mid = (low + high) / 2;
            if (arr[mid] > temp) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        for (j = i - 1; j >= high + 1; j--) {
            arr[j + 1] = arr[j];
        }
        arr[high + 1] = temp;   // 插入元素
    }
}

// 2. 希尔排序
void shellSort(int arr[], int n) {
    // 增量序列：5 → 3 → 1
    int increments[] = {5, 3, 1};
    int incLen = sizeof(increments) / sizeof(increments[0]);

    for (int k = 0; k < incLen; k++) {
        int d = increments[k]; 

        for (int i = d; i < n; i++) {
            int temp = arr[i];
            int j;
            for (j = i - d; j >= 0 && arr[j] > temp; j -= d) {
                arr[j + d] = arr[j];
            }
            arr[j + d] = temp;
        }
    }
}

// 3. 冒泡排序
void bubbleSort(int arr[], int n) {
    int i, j;
    int flag; // 标记是否发生交换
    for (i = 0; i < n - 1; i++) {
        flag = 0;
        for (j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                // 交换元素
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                flag = 1;
            }
        }
        if (flag == 0) {
            break; // 没有交换，说明已排序完成
        }
    }
}

void inputArray(int arr[], int *n) {
    do {
        printf("请输入待排序元素个数（≥10）：");
        scanf("%d", n);
        if (*n < MIN_SIZE) {
            printf("个数必须≥10，请重新输入！\n");
        }
    } while (*n < MIN_SIZE);

    printf("请输入%d个整数：", *n);
    for (int i = 0; i < *n; i++) {
        scanf("%d", &arr[i]);
    }
}

// 测试主函数
int main() {
    int arr[100], copy1[100], copy2[100], copy3[100];
    int n;

    printf("===== 三种排序算法测试 =====\n");
    inputArray(arr, &n);

    // 复制数组
    for (int i = 0; i < n; i++) {
        copy1[i] = arr[i];
        copy2[i] = arr[i];
        copy3[i] = arr[i];
    }

    // 折半插入排序
    binaryInsertSort(copy1, n);
    printf("折半插入排序结果：");
    printArray(copy1, n);

    // 希尔排序
    shellSort(copy2, n);
    printf("希尔排序（增量5、3、1）结果：");
    printArray(copy2, n);

    // 冒泡排序
    bubbleSort(copy3, n);
    printf("冒泡排序结果：");
    printArray(copy3, n);

    return 0;
}