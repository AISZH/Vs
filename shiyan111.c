#include <stdio.h>
#include <string.h>
#include <limits.h>

#define MAX_VEX 20  // 最大顶点数
#define INF 65535   // 代表无穷大

// 全局变量
int vex_num;        // 顶点数
int edge_num;       // 边数
char vexs[MAX_VEX]; // 顶点集合（如ABCDEF）
int dist[MAX_VEX][MAX_VEX]; // 最短距离矩阵
int path[MAX_VEX][MAX_VEX]; // 路径矩阵：path[i][j]表示i到j的中间顶点

// 根据顶点字符获取其索引
int get_vex_index(char c) {
    for (int i = 0; i < vex_num; i++) {
        if (vexs[i] == c) {
            return i;
        }
    }
    return -1; // 未找到（理论上不会出现）
}

// 初始化邻接矩阵、距离矩阵、路径矩阵
void init_matrices() {
    for (int i = 0; i < vex_num; i++) {
        for (int j = 0; j < vex_num; j++) {
            if (i == j) {
                dist[i][j] = 0;    // 自身到自身距离为0
            } else {
                dist[i][j] = INF;  // 初始化为无穷大
            }
            path[i][j] = -1;       // 初始无中间顶点
        }
    }
}

// 构建邻接矩阵（距离矩阵初始状态）
void build_adj_matrix() {
    char edge[3]; // 存储边（如AC、AE）
    int weight;   // 边的权重

    for (int i = 0; i < edge_num; i++) {
        scanf("%s %d", edge, &weight);
        int u = get_vex_index(edge[0]); // 起点索引
        int v = get_vex_index(edge[1]); // 终点索引
        dist[u][v] = weight;            // 赋值边的权重
    }
}

// 输出邻接矩阵
void print_adj_matrix() {
    printf("对应矩阵为：(∞用65535代替)\n");
    // 打印表头（顶点）
    printf("\t\t");
    for (int i = 0; i < vex_num; i++) {
        printf("%c\t", vexs[i]);
    }
    printf("\n");

    // 打印每行数据
    for (int i = 0; i < vex_num; i++) {
        printf("\t%c\t", vexs[i]);
        for (int j = 0; j < vex_num; j++) {
            printf("%d\t", dist[i][j]);
        }
        printf("\n");
    }
}

// Floyd-Warshall算法求解最短路径
void floyd_warshall() {
    // k为中间顶点，i为起点，j为终点
    for (int k = 0; k < vex_num; k++) {
        for (int i = 0; i < vex_num; i++) {
            for (int j = 0; j < vex_num; j++) {
                // 如果i→k→j的距离比i→j更短，更新距离和路径
                if (dist[i][k] != INF && dist[k][j] != INF 
                    && dist[i][j] > dist[i][k] + dist[k][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                    path[i][j] = k; // 记录中间顶点k
                }
            }
        }
    }
}

// 辅助函数：打印i到j的最短路径（内部递归使用，控制是否跳过起点）
void print_path_helper(int i, int j, int skip_start) {
    if (i == j) {
        if (!skip_start) {
            printf("%c", vexs[i]);
        }
        return;
    }
    int mid = path[i][j];
    if (mid == -1) {
        if (!skip_start) {
            printf("%c-->%c", vexs[i], vexs[j]);
        } else {
            printf("-->%c", vexs[j]);
        }
        return;
    }
    // 打印i到mid的路径（不跳过起点）
    print_path_helper(i, mid, 0);
    // 打印mid到j的路径（跳过mid起点，避免重复）
    print_path_helper(mid, j, 1);
}

// 打印i到j的最短路径（对外接口，无重复字符）
void print_shortest_path(int i, int j) {
    print_path_helper(i, j, 0);
}

// 输出所有从A出发的最短路径（适配题目示例输出）
void print_all_shortest_paths() {
    printf("\n最短路径为:\n");
    int start = get_vex_index('A'); // 固定起点为A
    for (int j = 0; j < vex_num; j++) {
        if (start == j) {
            continue; // 跳过自身
        }
        printf("\t");
        if (dist[start][j] == INF) {
            printf("%c-->%c\t无路径\n", vexs[start], vexs[j]);
        } else {
            // 直接打印路径
            print_shortest_path(start, j);
            // 输出路径长度
            printf("\t长度%d\n", dist[start][j]);
        }
    }
}

int main() {
    // 1. 输入顶点数和边数
    scanf("%d %d", &vex_num, &edge_num);
    // 2. 输入顶点集合
    scanf("%s", vexs);
    // 3. 初始化矩阵
    init_matrices();
    // 4. 构建邻接矩阵
    build_adj_matrix();
    // 5. 输出邻接矩阵
    print_adj_matrix();
    // 6. Floyd算法求解最短路径
    floyd_warshall();
    // 7. 输出最短路径
    print_all_shortest_paths();

    return 0;
}