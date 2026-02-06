/*  Huffman 编码 —— 修正版，防止制表符被吞  */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXBIT   50
#define MAXNODE  200

typedef struct {
    char ch;
    int  weight;
    int  parent, lchild, rchild;
} HTNode;

typedef struct {
    char bits[MAXBIT];
    int  start;
} CodeType;

HTNode  HT[MAXNODE];
CodeType HC[MAXNODE];

void Select(int k, int *s1, int *s2)
{
    int i, min1 = 1e9, min2 = 1e9;
    *s1 = *s2 = 0;
    for (i = 1; i <= k; ++i)
        if (HT[i].parent == 0)
            if (HT[i].weight < min1) {
                min2 = min1;  *s2 = *s1;
                min1 = HT[i].weight; *s1 = i;
            } else if (HT[i].weight < min2) {
                min2 = HT[i].weight; *s2 = i;
            }
}

void CreateHuffmanTree(int n)
{
    int m = 2 * n - 1, i, s1, s2;
    for (i = 1; i <= m; ++i)
        HT[i].parent = HT[i].lchild = HT[i].rchild = 0;

    for (i = n + 1; i <= m; ++i) {
        Select(i - 1, &s1, &s2);
        HT[s1].parent = HT[s2].parent = i;
        HT[i].lchild = s1;
        HT[i].rchild = s2;
        HT[i].weight = HT[s1].weight + HT[s2].weight;
    }
}

void HuffmanCoding(int n)
{
    int i, c, p;
    char cd[MAXBIT];
    int  start;
    cd[n - 1] = '\0';
    for (i = 1; i <= n; ++i) {
        start = n - 1;
        c = i;
        p = HT[i].parent;
        while (p) {
            --start;
            cd[start] = (HT[p].lchild == c ? '0' : '1');
            c = p;
            p = HT[p].parent;
        }
        strcpy(HC[i].bits, &cd[start]);
        HC[i].start = start;
    }
}

int main(void)
{
    int n, i;
    printf("请输入字符个数 n：");
    if (scanf("%d", &n) != 1 || n <= 0) return 0;

    printf("请依次输入 %d 对“字符 权值”(用空格分隔)：\n", n);
    for (i = 1; i <= n; ++i) {
        char ch;
        int  w;
        scanf(" %c %d", &ch, &w);
        HT[i].ch     = ch;
        HT[i].weight = w;
    }

    CreateHuffmanTree(n);
    HuffmanCoding(n);

    /* 关键修正：用固定列宽，不用 \t */
    printf("\n字符  权值  赫夫曼编码\n");
    for (i = 1; i <= n; ++i)
        printf("%-6c%-6d%s\n", HT[i].ch, HT[i].weight,
               &HC[i].bits[HC[i].start]);

    return 0;
}