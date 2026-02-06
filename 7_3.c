#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX_NUM 100

// 边节点结构（邻接表）
typedef struct ArcNode {
    int adjvex;
    struct ArcNode *nextarc;
} ArcNode;

// 顶点结构（邻接表）
typedef struct VNode {
    char data;
    ArcNode *firstarc;
} VNode;

// 有向图邻接表结构
typedef struct {
    VNode adjlist[MAX_VERTEX_NUM];
    int vexnum, arcnum;
} DGGraph;

int visited[MAX_VERTEX_NUM];  // 访问标记数组

// 查找顶点索引
int LocateVex(DGGraph *G, char v) {
    for (int i = 0; i < G->vexnum; i++) {
        if (G->adjlist[i].data == v) return i;
    }
    return -1;
}

// 构建有向图邻接表（复用习题7-1的逻辑）
void CreateDG(DGGraph *G) {
    printf("===== 先构建有向图邻接表 =====\n");
    printf("请输入顶点数目：");
    scanf("%d", &G->vexnum);
    getchar();

    printf("请输入弧的数目：");
    scanf("%d", &G->arcnum);
    getchar();

    printf("请依次输入%d个顶点（单个字符）：\n", G->vexnum);
    for (int i = 0; i < G->vexnum; i++) {
        printf("顶点%d：", i);
        scanf("%c", &G->adjlist[i].data);
        getchar();
        G->adjlist[i].firstarc = NULL;
    }

    printf("请依次输入%d条弧（格式：起点 终点）：\n", G->arcnum);
    for (int k = 0; k < G->arcnum; k++) {
        char v1, v2;
        printf("弧%d：", k);
        scanf("%c %c", &v1, &v2);
        getchar();

        int i = LocateVex(G, v1);
        int j = LocateVex(G, v2);
        if (i == -1 || j == -1) {
            printf("顶点不存在，跳过！\n");
            k--;
            continue;
        }

        ArcNode *p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = j;
        p->nextarc = G->adjlist[i].firstarc;
        G->adjlist[i].firstarc = p;
    }
}

// DFS核心函数
void DFS(DGGraph *G, int vi, int vj, int *has_path) {
    if (vi == vj) {
        *has_path = 1;
        return;
    }
    visited[vi] = 1;
    ArcNode *p = G->adjlist[vi].firstarc;
    while (p != NULL && !*has_path) {
        int adj = p->adjvex;
        if (!visited[adj]) {
            DFS(G, adj, vj, has_path);
        }
        p = p->nextarc;
    }
}

// 判断vi到vj是否有路径
int HasPath(DGGraph *G, char vi_char, char vj_char) {
    int vi = LocateVex(G, vi_char);
    int vj = LocateVex(G, vj_char);
    if (vi == -1 || vj == -1) {
        printf("顶点不存在！\n");
        return -1;
    }
    if (vi == vj) {
        printf("起点和终点相同，无意义！\n");
        return 0;
    }

    memset(visited, 0, sizeof(visited));
    int has_path = 0;
    DFS(G, vi, vj, &has_path);

    printf("===== 路径判断结果 =====\n");
    if (has_path) {
        printf("存在从%c到%c的路径！\n", vi_char, vj_char);
    } else {
        printf("不存在从%c到%c的路径！\n", vi_char, vj_char);
    }
    return has_path;
}

// 测试函数
int main() {
    DGGraph G;
    CreateDG(&G);

    char vi, vj;
    printf("请输入要判断的两个顶点（格式：起点 终点）：");
    scanf("%c %c", &vi, &vj);
    getchar();
    HasPath(&G, vi, vj);

    return 0;
}