#include <stdio.h>
#include <stdlib.h>
#define LENGTH 10

typedef struct{
    int *elemPtr;
    int count;
    int max;
}List;

void initialize(List *L); 
void insertPos(List *L, int data, int position);
void deletePos(List *L, int position); 
int locate(List *L, int data);
int retrieve(List *L, int position);
void insertSorted(List *L, int data);
void display(List *L);
void resize(List *L);
void makeNULL(List *L); 

int main() {
    List myList;

    int Location, Received;
    
    initialize(&myList);
    insertPos(&myList, 100, 0);
    insertPos(&myList, 300, 1);
    insertPos(&myList, 200, 1);
    display(&myList);
    
    insertPos(&myList, 400, myList.count);
    display(&myList);
    
    insertPos(&myList, 999, 99);
    display(&myList);
    
    Location = locate(&myList, 200);
    printf("Data is in %d\n", Location);
    Location = locate(&myList, 999);
    printf("Data is in %d\n", Location);
    
    Received = retrieve(&myList, 1);
    printf("Position has %d\n", Received);
    Received = retrieve(&myList, 99);
    printf("Position has %d\n", Received);
    
    deletePos(&myList, 1);
    display(&myList);
    
    deletePos(&myList, 99);
    display(&myList);
    
    insertSorted(&myList, 250);
    insertSorted(&myList, 50);
    display(&myList);
    
    for(int i = 0; i < 15; i++) {
        insertSorted(&myList, i * 25);
    }
    display(&myList);
    
    deletePos(&myList, 5);
    deletePos(&myList, 8);
    deletePos(&myList, 12);
    display(&myList);
    
    for(int i = 0; i < 20; i++) {
        deletePos(&myList, 0);
    }
    display(&myList);
    
    insertSorted(&myList, 999);
    display(&myList);
    
    makeNULL(&myList);
    display(&myList);
    
    return 0;
}

void initialize(List *L){

    L->elemPtr = malloc(sizeof(int) * LENGTH);
    L->count = 0;
    L->max = LENGTH;
}

void insertPos(List *L, int data, int position){

    if(position < 0 || position > L->count){
        printf("Position is invalid\n");
        return ;
    }

    if(L->count == L->max){
        printf("Array is full. resizing...\n");
        resize(L);
    }

    for(int i = L->count; i > position; i--){
        L->elemPtr[i] = L->elemPtr[i-1];
    }

    L->elemPtr[position] = data;
    L->count++;
}

void deletePos(List *L, int position){

    if(position < 0 || position >= L->count){
        printf("Position is invalid\n");
        return ;
    }

    for(int i = position; i < L->count - 1; i++){
        L->elemPtr[i] = L->elemPtr[i+1];
    }

    L->count--;
}

int locate(List *L, int data){

    for(int i = 0; i < L->count; i++){
        if(L->elemPtr[i] == data){
            return i;
        }
    }

    return -1;
}

int retrieve(List *L, int position){

    if(position < 0 || position >= L->count){
        printf("Position is invalid\n");
        return -1;
    }

    return L->elemPtr[position];
}

void insertSorted(List *L, int data){

    int i = 0;
    for(; i < L->count && data > L->elemPtr[i]; i++){}

    insertPos(L, data, i);
}

void display(List *L){

    for(int i = 0; i < L->count; i++){
        printf("%d ", L->elemPtr[i]);
    }

    printf("\n");
}

void resize(List *L){

    L->max *= 2;

    int *newPtr = realloc(L->elemPtr, sizeof(int) * L->max);

    if(newPtr == NULL){
        printf("Reallocation failed.\n");
        free(newPtr);
        exit(1);
    }

    L->elemPtr = newPtr;
}

void makeNULL(List *L){

    free(L->elemPtr);
    L->elemPtr = NULL;
    L->count = 0;
    L->max = 0;
    printf("Memory has been freed\n");

}



