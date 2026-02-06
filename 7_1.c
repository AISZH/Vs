#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX_NUM 100  // 最大顶点数

// 边节点结构（邻接表）
typedef struct ArcNode {
    int adjvex;               // 邻接点的索引
    struct ArcNode *nextarc;  // 指向下一条边的指针
} ArcNode;

// 顶点结构（邻接表）
typedef struct VNode {
    char data;                // 顶点信息（字符）
    ArcNode *firstarc;        // 指向第一条边的指针
} VNode;

// 有向图邻接表结构
typedef struct {
    VNode adjlist[MAX_VERTEX_NUM];
    int vexnum, arcnum;       // 顶点数、弧数
} DGGraph;

// 查找顶点在数组中的索引
int LocateVex(DGGraph *G, char v) {
    for (int i = 0; i < G->vexnum; i++) {
        if (G->adjlist[i].data == v) return i;
    }
    return -1;
}

// 构建有向图邻接表
void CreateDG(DGGraph *G) {
    printf("===== 构建有向图邻接表 =====\n");
    printf("请输入顶点数目：");
    scanf("%d", &G->vexnum);
    getchar();  // 吸收换行符

    printf("请输入弧的数目：");
    scanf("%d", &G->arcnum);
    getchar();

    // 输入顶点信息
    printf("请依次输入%d个顶点(单个字符):\n", G->vexnum);
    for (int i = 0; i < G->vexnum; i++) {
        printf("顶点%d:", i);
        scanf("%c", &G->adjlist[i].data);
        getchar();
        G->adjlist[i].firstarc = NULL;
    }

    // 输入弧信息（vi -> vj）
    printf("请依次输入%d条弧(格式：起点 终点)：\n", G->arcnum);
    for (int k = 0; k < G->arcnum; k++) {
        char v1, v2;
        printf("弧%d:", k);
        scanf("%c %c", &v1, &v2);
        getchar();

        int i = LocateVex(G, v1);
        int j = LocateVex(G, v2);
        if (i == -1 || j == -1) {
            printf("顶点不存在，跳过！\n");
            k--;
            continue;
        }

        // 头插法添加边节点
        ArcNode *p = (ArcNode *)malloc(sizeof(ArcNode));
        p->adjvex = j;
        p->nextarc = G->adjlist[i].firstarc;
        G->adjlist[i].firstarc = p;
    }
    printf("有向图邻接表构建完成！\n");
}

// 测试函数
int main() {
    DGGraph G;
    CreateDG(&G);
    return 0;
}