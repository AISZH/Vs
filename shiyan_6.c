#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INF 65535
#define MAX_VERTEX 100  // 最大顶点数
#define MAX_EDGE 1000   // 最大边数

// 边结构体（用于Kruskal算法）
typedef struct {
    char v1;          // 顶点1
    char v2;          // 顶点2
    int weight;       // 边权重
} Edge;

// 并查集结构体
typedef struct {
    char parent[MAX_VERTEX];  // 父节点
    int size;                 // 顶点数量
} UnionFind;

// 查找顶点的根（路径压缩）
char find(UnionFind *uf, char x) {
    if (uf->parent[x - 'A'] != x) {
        uf->parent[x - 'A'] = find(uf, uf->parent[x - 'A']);
    }
    return uf->parent[x - 'A'];
}

// 合并两个顶点的集合
int unionSet(UnionFind *uf, char x, char y) {
    char rootX = find(uf, x);
    char rootY = find(uf, y);
    if (rootX != rootY) {
        uf->parent[rootY - 'A'] = rootX;
        return 1;  // 合并成功（无环）
    }
    return 0;  // 合并失败（有环）
}

// 初始化并查集
void initUnionFind(UnionFind *uf, char *vertices, int n) {
    uf->size = n;
    for (int i = 0; i < n; i++) {
        uf->parent[vertices[i] - 'A'] = vertices[i];
    }
}

// 边的排序比较函数（按权重升序）
int cmpEdge(const void *a, const void *b) {
    Edge *edgeA = (Edge *)a;
    Edge *edgeB = (Edge *)b;
    return edgeA->weight - edgeB->weight;
}

int main() {
    // 1. 输入解析
    int n_vertices, n_edges;
    // 读取顶点数和边数（处理输入空格/制表符）
    scanf("%d %d", &n_vertices, &n_edges);
    getchar();  // 吸收换行符

    // 读取顶点名称（如ABCDE）
    char vertices[MAX_VERTEX];
    fgets(vertices, MAX_VERTEX, stdin);
    // 去除换行符
    vertices[strcspn(vertices, "\n")] = '\0';

    // 构建顶点到索引的映射
    int vertex_to_idx[26] = {0};  // 仅支持大写字母顶点
    for (int i = 0; i < n_vertices; i++) {
        vertex_to_idx[vertices[i] - 'A'] = i;
    }

    // 2. 初始化邻接矩阵
    int adj_matrix[MAX_VERTEX][MAX_VERTEX];
    // 初始化矩阵为INF
    for (int i = 0; i < n_vertices; i++) {
        for (int j = 0; j < n_vertices; j++) {
            adj_matrix[i][j] = INF;
        }
        adj_matrix[i][i] = 0;  // 自身权重为0
    }

    // 存储所有边
    Edge edges[MAX_EDGE];
    int edge_idx = 0;
    for (int i = 0; i < n_edges; i++) {
        char v1, v2;
        int weight;
        // 读取边（如AB 8）
        scanf(" %c%c %d", &v1, &v2, &weight);

        // 填充邻接矩阵（无向图对称）
        int idx1 = vertex_to_idx[v1 - 'A'];
        int idx2 = vertex_to_idx[v2 - 'A'];
        adj_matrix[idx1][idx2] = weight;
        adj_matrix[idx2][idx1] = weight;

        // 存储边到数组
        edges[edge_idx].v1 = v1;
        edges[edge_idx].v2 = v2;
        edges[edge_idx].weight = weight;
        edge_idx++;
    }

    // 3. 输出邻接矩阵
    printf("对应矩阵为：\n");
    // 打印表头（制表符对齐）
    printf("\t\t");
    for (int i = 0; i < n_vertices; i++) {
        printf("%c\t", vertices[i]);
    }
    printf("\n");

    // 打印每行数据
    for (int i = 0; i < n_vertices; i++) {
        printf("\t%c\t", vertices[i]);
        for (int j = 0; j < n_vertices; j++) {
            printf("%d\t", adj_matrix[i][j]);
        }
        printf("\n");
    }

    // 4. Kruskal算法求最小生成树
    // 按权重升序排序边
    qsort(edges, n_edges, sizeof(Edge), cmpEdge);

    // 初始化并查集
    UnionFind uf;
    initUnionFind(&uf, vertices, n_vertices);

    // 存储最小生成树的边
    Edge mst_edges[MAX_VERTEX];  // 生成树边数=顶点数-1
    int mst_idx = 0;

    for (int i = 0; i < n_edges; i++) {
        char v1 = edges[i].v1;
        char v2 = edges[i].v2;
        int weight = edges[i].weight;

        // 无环则加入生成树
        if (unionSet(&uf, v1, v2)) {
            mst_edges[mst_idx] = edges[i];
            mst_idx++;
            // 生成树边数达到顶点数-1时停止
            if (mst_idx == n_vertices - 1) {
                break;
            }
        }
    }

    // 5. 输出最小生成树的边
    printf("最小生成树对应的边为：\n");
    for (int i = 0; i < mst_idx; i++) {
        printf("\t%c%c %d\n", mst_edges[i].v1, mst_edges[i].v2, mst_edges[i].weight);
    }

    return 0;
}