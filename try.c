#include<stdio.h>
#include<stdlib.h>  

#define MAXSIZE 100
typedef struct{
    int data [MAXSIZE];
    int Length;

}Sqlist;

void InitList(Sqlist *L){
    L->Length =0;
}

int Insertsorted(Sqlist *L,int x){
    if( L->Length >=MAXSIZE){
        printf("顺序表已经满员，无法再插入！\n");
        return 0;
        
    }
    int i=0;
    while(i<L -> Length && L->data[i]<=x){
        i++;
    }
    for(int j=L->Length;j>i;j--){
        L->data[j]=L->data[j-1];
    }
    L->data[i]=x;
    L->Length++;    
    return 1;  

}

//打印顺序表
void PrintList(Sqlist *L){
    if (L->Length ==0){
        printf("顺序表为空！\n");
        return;  
    }
    for(int i=0;i<L->Length ;i++){
        if (i>0){
            printf("->");
        }
        printf("%d",L->data[i]);
    }
}


int main(){
    Sqlist L;  
    InitList(&L);  
    
    //手动输入原始顺序表元素
    int n;
    printf("请输入顺序表元素个数：");
    scanf("%d",&n);
    if (n<0 || n>MAXSIZE){
        printf("元素个数输入有误！\n");
        return 1;
    }
    printf("请依次输入%d个元素:",n);
    for(int i=0;i<n;i++){
        int value;
        scanf("%d",&value);
        L.data[i]=value;
          L.Length=n;
    }

    //插入新元素并保持有序
    int x;
    printf("请输入要插入的元素：");
    scanf("%d",&x);
    if(Insertsorted(&L,x)){
        printf("插入成功！\n");
    }else{
        printf("插入失败！\n");
    }
    
    //打印最终顺序表
    printf("最终顺序表为：");
    PrintList(&L);
    printf("\n");
    
    return 0;
}

