#include <stdio.h>
#include <stdlib.h>
#define MAX 15

typedef char STRING [15];

typedef struct{
    STRING nickName;
    int priorityNum;
}elemType; 

typedef struct{
    elemType list[MAX];
    int lastIdx;
}heapPQ;

typedef enum {FALSE, TRUE} Boolean;

void initailizeHeap(heapPQ *H){
    H->lastIdx = -1;
}

void inserAlltoPOT(heapPQ *PQ, elemType elem){
    if(PQ->lastIdx < MAX-1){
        PQ->list[++(PQ->lastIdx)] = elem;
        int idx;
        for(idx = PQ->lastIdx; parentIdx(idx) >= 0 && PQ->list[parentIdx(idx)].priorityNum < PQ->list[idx].priorityNum; idx = parentIdx(idx)){
            elemType temp = PQ->list[idx];
            PQ->list[idx] = PQ->list[parentIdx(idx)];
            PQ->list[parentIdx(idx)] = temp;
        }
    }
}

void inOrder(heapPQ H, elemType E){

    if(H.lastIdx == -1) return;

    inOrder(H, H.list[(2 * H.lastIdx) + 1]);
    printf("%s", E.nickName);
    inOrder(H, H.list[(2 * H.lastIdx) + 2]);

}

int main(){

        heapPQ H;

        initailizeHeap(&H);

        elemType ex1 = {"Janno", 10};
        elemType ex2 = {"Jeil", 5};
        elemType ex3 = {"Keanne", 6};
        elemType ex4 = {"Hans", 4};
        elemType ex5 = {"Kenji", 3};
        elemType ex6 = {"Sam", 9};

        inserAlltoPOT(&H, ex1);
        inserAlltoPOT(&H, ex2);
        inserAlltoPOT(&H, ex3);
        inserAlltoPOT(&H, ex4);
        inserAlltoPOT(&H, ex5);
        inserAlltoPOT(&H, ex6);

        

    return 0;
}
