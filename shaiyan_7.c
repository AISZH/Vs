#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INF 65535
#define MAX_VERTEX 20  // 顶点数不超过20
#define MAX_PATH 100   // 路径字符串最大长度

// 存储路径的辅助结构
typedef struct {
    int dist[MAX_VERTEX][MAX_VERTEX];    // 最短路径长度
    int path[MAX_VERTEX][MAX_VERTEX];    // 路径前驱节点索引
    char vertices[MAX_VERTEX];           // 顶点名称（如ABCDEF）
    int n;                               // 顶点数量
} Graph;

// 初始化图（邻接矩阵+路径数组）
void initGraph(Graph *g, int n, char *vertices) {
    g->n = n;
    strcpy(g->vertices, vertices);
    
    // 初始化距离矩阵和路径矩阵
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i == j) {
                g->dist[i][j] = 0;       // 自身到自身距离为0
            } else {
                g->dist[i][j] = INF;     // 初始无边为INF
            }
            g->path[i][j] = -1;          // 无前驱节点
        }
    }
}

// 填充有向边到邻接矩阵
void addEdge(Graph *g, char v1, char v2, int weight) {
    // 查找顶点对应的索引
    int idx1 = -1, idx2 = -1;
    for (int i = 0; i < g->n; i++) {
        if (g->vertices[i] == v1) idx1 = i;
        if (g->vertices[i] == v2) idx2 = i;
    }
    if (idx1 != -1 && idx2 != -1) {
        g->dist[idx1][idx2] = weight;  // 有向边仅填充单向
    }
}

// Floyd-Warshall算法求解所有点对最短路径
void floydWarshall(Graph *g) {
    // k为中间节点
    for (int k = 0; k < g->n; k++) {
        // i为起点
        for (int i = 0; i < g->n; i++) {
            // j为终点
            for (int j = 0; j < g->n; j++) {
                // 若i->k->j比i->j更短，且i->k和k->j都可达
                if (g->dist[i][k] != INF && g->dist[k][j] != INF 
                    && g->dist[i][j] > g->dist[i][k] + g->dist[k][j]) {
                    g->dist[i][j] = g->dist[i][k] + g->dist[k][j];
                    g->path[i][j] = k;  // 记录前驱节点为k
                }
            }
        }
    }
}

// 递归回溯路径（拼接路径字符串）
void getPath(Graph *g, int start, int end, char *pathStr) {
    if (g->path[start][end] == -1) {
        // 无中间节点，直接拼接起点和终点
        char temp[4];
        sprintf(temp, "%c", g->vertices[start]);
        strcat(pathStr, temp);
        if (start != end) {
            strcat(pathStr, "-->");
            sprintf(temp, "%c", g->vertices[end]);
            strcat(pathStr, temp);
        }
        return;
    }
    // 递归拼接起点到中间节点、中间节点到终点
    int mid = g->path[start][end];
    getPath(g, start, mid, pathStr);
    // 移除重复的中间节点（如A-->C和C-->D拼接为A-->C-->D）
    pathStr[strlen(pathStr) - 3] = '\0';
    getPath(g, mid, end, pathStr);
}

// 输出邻接矩阵
void printAdjMatrix(Graph *g) {
    printf("对应矩阵为：\n");
    // 打印表头
    printf("\t\t");
    for (int i = 0; i < g->n; i++) {
        printf("%c\t", g->vertices[i]);
    }
    printf("\n");
    
    // 打印每行数据
    for (int i = 0; i < g->n; i++) {
        printf("\t%c\t", g->vertices[i]);
        for (int j = 0; j < g->n; j++) {
            printf("%d\t", g->dist[i][j]);
        }
        printf("\n");
    }
}

// 输出指定起点（示例中为A）到所有节点的最短路径
void printShortestPaths(Graph *g, char startVertex) {
    printf("最短路径为：\n");
    int startIdx = -1;
    // 查找起点对应的索引（示例中为A）
    for (int i = 0; i < g->n; i++) {
        if (g->vertices[i] == startVertex) {
            startIdx = i;
            break;
        }
    }
    if (startIdx == -1) return;
    
    // 遍历所有终点
    for (int endIdx = 0; endIdx < g->n; endIdx++) {
        if (startIdx == endIdx) continue;  // 跳过自身
        
        char pathStr[MAX_PATH] = "";
        if (g->dist[startIdx][endIdx] == INF) {
            // 无路径
            printf("\t%c-->%c\t无路径\n", g->vertices[startIdx], g->vertices[endIdx]);
        } else {
            // 获取路径字符串
            getPath(g, startIdx, endIdx, pathStr);
            printf("\t%s\t长度%d\n", pathStr, g->dist[startIdx][endIdx]);
        }
    }
}

int main() {
    // 1. 输入解析
    int n_vertices, n_edges;
    // 读取顶点数和边数
    scanf("%d %d", &n_vertices, &n_edges);
    getchar();  // 吸收换行符
    
    // 读取顶点名称（如ABCDEF）
    char vertices[MAX_VERTEX];
    fgets(vertices, MAX_VERTEX, stdin);
    vertices[strcspn(vertices, "\n")] = '\0';  // 去除换行符
    
    // 初始化图
    Graph g;
    initGraph(&g, n_vertices, vertices);
    
    // 读取所有有向边
    for (int i = 0; i < n_edges; i++) {
        char v1, v2;
        int weight;
        scanf(" %c%c %d", &v1, &v2, &weight);  // 读取格式：AC 10
        addEdge(&g, v1, v2, weight);
    }
    
    // 2. 输出邻接矩阵
    printAdjMatrix(&g);
    
    // 3. Floyd-Warshall算法求解最短路径
    floydWarshall(&g);
    
    // 4. 输出最短路径（示例中起点为A）
    printShortestPaths(&g, 'A');
    
    return 0;
}