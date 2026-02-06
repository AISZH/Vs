#include <stdio.h>
#include <stdlib.h>

// 折半查找递归核心函数
// arr: 有序数组, low: 左边界, high: 右边界, key: 查找关键字
// 返回值: 找到返回索引，未找到返回-1
int binarySearchRecursive(int arr[], int low, int high, int key) {
    // 递归终止条件：查找区间为空
    if (low > high) {
        return -1;
    }

    // 计算中间位置（避免low+high溢出）
    int mid = low + (high - low) / 2;

    if (arr[mid] == key) {
        return mid;  // 找到，返回索引
    } else if (arr[mid] > key) {
        // 关键字更小，查找左半区间
        return binarySearchRecursive(arr, low, mid - 1, key);
    } else {
        // 关键字更大，查找右半区间
        return binarySearchRecursive(arr, mid + 1, high, key);
    }
}

// 封装函数：对外提供简单接口
int binarySearch(int arr[], int n, int key) {
    return binarySearchRecursive(arr, 0, n - 1, key);
}

// 测试主函数
int main() {
    // 折半查找要求数组必须有序（升序）
    int arr[] = {1, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int n = sizeof(arr) / sizeof(arr[0]);
    int key, index;

    printf("===== 折半查找（递归版）=====\n");
    printf("当前有序数组：");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n请输入要查找的数字：");
    scanf("%d", &key);

    index = binarySearch(arr, n, key);
    if (index != -1) {
        printf("找到！数字%d在数组中的索引是：%d\n", key, index);
    } else {
        printf("未找到数字%d！\n", key);
    }

    return 0;
}