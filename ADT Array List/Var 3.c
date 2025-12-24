#include <stdio.h>
#include <stdlib.h>
#define LENGTH 10

typedef struct{
    int *elemPtr;
    int count;
    int max;
}List;

List initialize(List L); 
List insertPos(List L, int data, int position);
List deletePos(List L, int position); 
int locate(List L, int data);
List  insertSorted(List L, int data); 
void display(List L); 
List resize(List L);

int main() {
    List L = initialize(L);
    
    L = insertPos(L, 100, 0);
    L = insertPos(L, 300, 1);
    L = insertPos(L, 200, 1);
    display(L);
    
    L = insertPos(L, 400, L.count);
    display(L);
    
    insertPos(L, 999, 99);
    display(L);
    
    locate(L, 200);
    locate(L, 999);
    
    L = deletePos(L, 1);
    display(L);
    
    deletePos(L, 99);
    display(L);
    
    L = insertSorted(L, 250);
    L = insertSorted(L, 50);
    display(L);
    
    for(int i = 0; i < 15; i++) {
        L = insertSorted(L, i * 25);
    }
    display(L);
    
    L = deletePos(L, 5);
    L = deletePos(L, 8);
    L = deletePos(L, 12);
    display(L);
    
    for(int i = 0; i < 20; i++) {
        L = deletePos(L, 0);
    }
    display(L);
    
    L = insertSorted(L, 999);
    display(L);
    
    return 0;
}

List initialize(List L){

    L.elemPtr = malloc(sizeof(int) * LENGTH);
    L.count = 0;
    L.max = LENGTH;

    return L;
}

List insertPos(List L, int data, int position){

    if(position < 0 || position > L.count){
        printf("Position out of bounds\n");
        return L;
    }

    if(L.count == L.max){
        printf("Array is full. resizing...\n");
        L = resize(L);
    }

    for(int i = L.count; i > position; i--){
        L.elemPtr[i] = L.elemPtr[i-1];
    }

    L.elemPtr[position] = data;
    L.count++;

    return L;
}

List deletePos(List L, int position){

    if(position < 0 || position >= L.count){
        printf("Position out of bounds\n");
        return L;
    }

    for(int i = position; i < L.count - 1; i++){
        L.elemPtr[i] = L.elemPtr[i+1];
    }

    L.count--;

    return L;
}

int locate(List L, int data){

    for(int i = 0; i < L.count; i++){
        if(data == L.elemPtr[i]){
            return i;
        }
    }

    return -1;
}

List insertSorted(List L, int data){

    if(L.count == L.max){
        printf("Array is full. resizing...\n");
        L = resize(L);
    }

    int i = 0; 

    for(; i < L.count; i++){
        if(data < L.elemPtr[i]){
            break;
        }
    }

    return insertPos(L, data, i);
}
 
void display(List L){

    for(int i = 0; i < L.count; i++){
        printf("%d ", L.elemPtr[i]);
    }

    printf("\n");
}

List resize(List L){

    L.max *= 2;

    int *newPtr = realloc(L.elemPtr, sizeof(int) * L.max);

    if(newPtr == NULL){
        printf("Memory Allocation failed");
        free(newPtr);
        exit(1);
    }

    L.elemPtr = newPtr;
    printf("Resized to %d elements\n", L.max);
    return L;
}
