#include <stdio.h>
#include <stdlib.h>

// 定义索引表项结构
typedef struct IndexItem {
    int maxKey;     // 块内最大关键字
    int startPos;   // 块起始位置
    int length;     // 块长度
} IndexItem;

// 构建索引表
void createIndexTable(int data[], int n, IndexItem indexTable[], int *blockNum) {
    // 定义每块的基础长度（前3块4个元素，最后一块5个元素，适配17个数据）
    int baseBlockSize = 4;
    *blockNum = 0;
    int pos = 0;

    // 处理前3块（每块4个元素）
    while (pos + baseBlockSize <= n && *blockNum < 3) {
        indexTable[*blockNum].startPos = pos;
        indexTable[*blockNum].length = baseBlockSize;
        // 找块内最大关键字
        int max = data[pos];
        for (int i = pos; i < pos + baseBlockSize; i++) {
            if (data[i] > max) {
                max = data[i];
            }
        }
        indexTable[*blockNum].maxKey = max;
        pos += baseBlockSize;
        (*blockNum)++;
    }

    // 处理最后一块（剩余5个元素）
    if (pos < n) {
        indexTable[*blockNum].startPos = pos;
        indexTable[*blockNum].length = n - pos;
        int max = data[pos];
        for (int i = pos; i < n; i++) {
            if (data[i] > max) {
                max = data[i];
            }
        }
        indexTable[*blockNum].maxKey = max;
        (*blockNum)++;
    }
}

// 分块查找：返回关键字位置（-1表示失败），并记录查找次数
int blockSearch(int data[], IndexItem indexTable[], int blockNum, int key, int *searchCount) {
    *searchCount = 0;
    int blockIndex = -1;

    // 第一步：查找索引表（顺序查找），确定所在块
    for (int i = 0; i < blockNum; i++) {
        (*searchCount)++;  // 索引表查找次数+1
        if (key <= indexTable[i].maxKey) {
            blockIndex = i;
            break;
        }
    }

    // 未找到对应块
    if (blockIndex == -1) {
        return -1;
    }

    // 第二步：在对应块内顺序查找
    IndexItem targetBlock = indexTable[blockIndex];
    for (int i = targetBlock.startPos; i < targetBlock.startPos + targetBlock.length; i++) {
        (*searchCount)++;  // 块内查找次数+1
        if (data[i] == key) {
            return i;  // 查找成功，返回位置
        }
    }

    // 块内未找到
    return -1;
}

// 计算平均查找长度ASL
double calculateASL(int data[], IndexItem indexTable[], int blockNum, int n) {
    int totalCount = 0;
    int searchCount;

    // 遍历所有元素，累加查找次数
    for (int i = 0; i < n; i++) {
        blockSearch(data, indexTable, blockNum, data[i], &searchCount);
        totalCount += searchCount;
    }

    // 平均查找长度 = 总查找次数 / 元素个数
    return (double)totalCount / n;
}

int main() {
    int n = 17;  // 固定输入17个数（适配题目要求）
    int data[17];
    IndexItem indexTable[10];  // 最多10个块（足够容纳）
    int blockNum;
    int key, pos, searchCount;
    double ASL;

    // 1. 输入数据
    printf("输入n个数：%d\n", n);
    printf("输入：");
    for (int i = 0; i < n; i++) {
        if (i < n - 1) {
            scanf("%d,", &data[i]);  // 处理逗号分隔输入
        } else {
            scanf("%d", &data[i]);   // 最后一个数无逗号
        }
    }

    // 2. 构建索引表
    createIndexTable(data, n, indexTable, &blockNum);

    // 3. 输出索引表
    printf("索引表：\n");
    for (int i = 0; i < blockNum; i++) {
        printf("块%d：最大关键字=%d，起始位置=%d，长度=%d\n",
               i + 1, indexTable[i].maxKey, indexTable[i].startPos, indexTable[i].length);
    }

    // 4. 输入要查找的数并查找
    printf("输入要查找的数：");
    scanf("%d", &key);
    pos = blockSearch(data, indexTable, blockNum, key, &searchCount);

    // 5. 输出查找结果
    if (pos != -1) {
        printf("查找成功，位置：%d\n", pos);
    } else {
        printf("查找失败\n");
    }

    // 6. 计算并输出平均查找长度（保留2位小数）
    ASL = calculateASL(data, indexTable, blockNum, n);
    printf("平均查找长度ASL：%.2f\n", ASL);

    return 0;
}