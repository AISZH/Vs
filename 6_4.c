#include <stdio.h>
#include <stdlib.h>

typedef enum { LINK, THREAD } Tag;
typedef struct Node {
    int data;
    struct Node *l, *r;
    Tag ltag, rtag;
} Node;

static int a[1024], n;
static Node *pre;

static void readLine()
{
    char s[4096], *p = s;
    fgets(s, sizeof(s), stdin);
    while (*p) {
        if (*p == ' ' || *p == '\n' || *p == '\t') { ++p; continue; }
        sscanf(p, "%d", &a[n++]);
        while (*p && *p != ' ' && *p != '\n') ++p;
    }
}

static Node *build()
{
    static int i = 0;
    if (i >= n || a[i] == -1) { ++i; return NULL; }
    Node *t = malloc(sizeof(Node));
    t->data = a[i++];
    t->ltag = t->rtag = LINK;
    t->l = build();
    t->r = build();
    return t;
}

static void thread(Node *t)
{
    if (!t) return;
    thread(t->l);
    if (!t->l) { t->l = pre; t->ltag = THREAD; }
    if (pre && !pre->r) { pre->r = t; pre->rtag = THREAD; }
    pre = t;
    thread(t->r);
}

static void inOrder(Node *t)
{
    Node *p = t;
    while (p) {
        while (p->ltag == LINK) p = p->l;
        printf("%d ", p->data);
        while (p->rtag == THREAD) {
            p = p->r;
            if (!p) return;
            printf("%d ", p->data);
        }
        p = p->r;
    }
}

int main()
{
    readLine();               
    Node *root = build();     
    thread(root);             
    inOrder(root);        
    return 0;
}