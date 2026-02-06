#include <stdio.h>
#include <stdlib.h>

#define TABLE_SIZE 11  // 哈希表长度（选11是因为11是质数，减少冲突）
#define EMPTY -1       // 表示哈希表位置为空

// 初始化哈希表
void initHashTable(int hashTable[]) {
    for (int i = 0; i < TABLE_SIZE; i++) {
        hashTable[i] = EMPTY;
    }
}

// 除留余数法哈希函数：key % TABLE_SIZE
int hashFunction(int key) {
    return key % TABLE_SIZE;
}

// 线性探测法插入元素到哈希表
void insert(int hashTable[], int key) {
    int pos = hashFunction(key);  // 初始哈希位置
    // 线性探测：找到空位置或遍历完表
    while (hashTable[pos] != EMPTY) {
        pos = (pos + 1) % TABLE_SIZE;  // 冲突时向后探测，循环到表首
    }
    hashTable[pos] = key;  // 插入元素
}

// 查找元素，返回查找次数（成功/失败）
int search(int hashTable[], int key, int *found) {
    int pos = hashFunction(key);
    int count = 0;          // 查找次数
    int startPos = pos;     // 记录初始位置，避免无限循环

    *found = 0;
    while (hashTable[pos] != EMPTY) {
        count++;  // 每探测一个位置，查找次数+1
        if (hashTable[pos] == key) {
            *found = 1;     // 查找成功
            return count;
        }
        pos = (pos + 1) % TABLE_SIZE;
        // 回到初始位置，说明表满且未找到，查找失败
        if (pos == startPos) {
            break;
        }
    }
    // 失败时：如果探测到空位置，次数+1（空位置也需要探测）
    if (hashTable[pos] == EMPTY) {
        count++;
    }
    return count;
}

int main() {
    int hashTable[TABLE_SIZE];
    int data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(data) / sizeof(data[0]);

    // 1. 初始化哈希表
    initHashTable(hashTable);

    // 2. 插入所有数据
    for (int i = 0; i < n; i++) {
        insert(hashTable, data[i]);
    }

    // 3. 输出哈希表内容
    printf("哈希表内容：\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        printf("位置%d：%d\n", i, hashTable[i]);
    }

    // 4. 计算查找成功的平均查找长度（ASL）
    int successTotal = 0;
    int found;
    for (int i = 0; i < n; i++) {
        successTotal += search(hashTable, data[i], &found);
    }
    double successASL = (double)successTotal / n;

    // 5. 计算查找失败的平均查找长度（ASL）
    // 失败查找的关键字范围：哈希函数可能的余数0~10（共11个位置）
    int failTotal = 0;
    // 选取每个哈希位置的“失败探测起点”（如余数0对应探测key=11,22...，余数1对应key=12,23...）
    int failKeys[] = {11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21};
    for (int i = 0; i < TABLE_SIZE; i++) {
        failTotal += search(hashTable, failKeys[i], &found);
    }
    double failASL = (double)failTotal / TABLE_SIZE;

    // 6. 输出平均查找长度（保留2位小数）
    printf("查找成功ASL：%.2f\n", successASL);
    printf("查找失败ASL：%.2f\n", failASL);

    return 0;
}