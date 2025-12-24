#include <stdio.h>
#include <stdlib.h>
#define MAX 5

typedef struct {
    int elem[MAX];
    int count;
} List;

List initialize(List L);
List insertPos(List L, int data, int pos);
List deletePos(List L, int pos);
int locate(List L, int data);
List insertSorted(List L, int data);
void display(List L);

int main() {
    List myList;

    myList = initialize(myList);
    myList = initialize(myList);
    
    myList = insertPos(myList, 999, -1);
    myList = insertPos(myList, 999, 999);
    
    for (int i = 0; i < MAX + 3; i++) {
        myList = insertPos(myList, i, i);
    }
    display(myList);
    
    myList = initialize(myList);
    myList = deletePos(myList, 0);
    myList = deletePos(myList, -1);
    myList = deletePos(myList, 999);
    
    int pos = locate(myList, 999);
    
    myList = insertSorted(myList, 5);
    display(myList);
    
    myList = initialize(myList);
    myList = insertPos(myList, 10, 0);
    myList = insertPos(myList, 30, 1);
    myList = insertPos(myList, 20, 1);
    display(myList);
    
    myList = deletePos(myList, 1);
    myList = insertPos(myList, 25, 1);
    display(myList);
    
    myList = initialize(myList);
    myList = insertSorted(myList, 5);
    myList = insertSorted(myList, 5);
    myList = insertSorted(myList, 3);
    myList = insertSorted(myList, 5);
    myList = insertSorted(myList, 7);
    display(myList);

    return 0;
}

List initialize(List L){
    L.count = 0;
    return L;
}

List insertPos(List L, int data, int position){

    if(position < 0 || position > L.count){
        printf("Position is greater than count.\n");
        return L;
    }

    if(L.count == MAX){
        printf("Array is full\n");
        return L;
    }

    for(int i = L.count; i > position; i--){
        L.elem[i] = L.elem[i-1];
    }

    L.elem[position] = data;
    L.count++;

    return L;
}

List deletePos(List L, int position){

    if(position < 0 ||position >= L.count){
        printf("Position is greater than count.\n");
        return L;
    }
    
    for(int i = position; i < L.count - 1; i++){
        L.elem[i] = L.elem[i + 1];
    }

    L.count--;

    return L;
}

int locate(List L, int data){

    for(int i = 0; i < L.count; i++){
        if(L.elem[i] == data){
            return i;
        }
    }

    return -1;
}

List insertSorted(List L, int data){

    if(L.count == MAX){
        printf("List is full\n");
        return L;
    }

    int i = 0;

    for(; i < L.count; i++){
        if(data < L.elem[i]){
            break;
        }
    }

    return insertPos(L, data, i);
}

void display(List L){

    if(L.count == 0){
        printf("List is empty\n");
        return ;
    }

    for(int i = 0; i < L.count; i++){
        printf("%d ", L.elem[i]);
    }

    printf("\n");
}