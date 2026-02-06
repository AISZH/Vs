#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTEX_NUM 100

// 边节点访问标记
typedef enum { unvisited, visited } VisitIf;

// 边节点结构（邻接多重表）
typedef struct ENode {
    VisitIf mark;            // 访问标记
    int ivex, jvex;          // 边的两个顶点索引
    struct ENode *ilink;     // 指向ivex的下一条边
    struct ENode *jlink;     // 指向jvex的下一条边
} ENode;

// 顶点结构（邻接多重表）
typedef struct VexNode {
    char data;               // 顶点信息
    ENode *firstedge;        // 指向第一条边的指针
} VexNode;

// 无向图邻接多重表结构
typedef struct {
    VexNode adjmulist[MAX_VERTEX_NUM];
    int vexnum, edgenum;     // 顶点数、边数
} UGGraph;

// 查找顶点索引
int LocateVex(UGGraph *G, char v) {
    for (int i = 0; i < G->vexnum; i++) {
        if (G->adjmulist[i].data == v) return i;
    }
    return -1;
}

// 构建无向图邻接多重表
void CreateUG(UGGraph *G) {
    printf("===== 构建无向图邻接多重表 =====\n");
    printf("请输入顶点数目：");
    scanf("%d", &G->vexnum);
    getchar();

    printf("请输入边的数目：");
    scanf("%d", &G->edgenum);
    getchar();

    // 输入顶点信息
    printf("请依次输入%d个顶点（单个字符）：\n", G->vexnum);
    for (int i = 0; i < G->vexnum; i++) {
        printf("顶点%d：", i);
        scanf("%c", &G->adjmulist[i].data);
        getchar();
        G->adjmulist[i].firstedge = NULL;
    }

    // 输入边信息
    printf("请依次输入%d条边（格式：顶点1 顶点2）：\n", G->edgenum);
    for (int k = 0; k < G->edgenum; k++) {
        char v1, v2;
        printf("边%d：", k);
        scanf("%c %c", &v1, &v2);
        getchar();

        int i = LocateVex(G, v1);
        int j = LocateVex(G, v2);
        if (i == -1 || j == -1) {
            printf("顶点不存在，跳过！\n");
            k--;
            continue;
        }

        // 创建边节点，同时关联两个顶点的边链表
        ENode *p = (ENode *)malloc(sizeof(ENode));
        p->mark = unvisited;
        p->ivex = i;
        p->jvex = j;
        p->ilink = G->adjmulist[i].firstedge;
        G->adjmulist[i].firstedge = p;
        p->jlink = G->adjmulist[j].firstedge;
        G->adjmulist[j].firstedge = p;
    }
    printf("无向图邻接多重表构建完成！\n");
}

// 测试函数
int main() {
    UGGraph G;
    CreateUG(&G);
    return 0;
}