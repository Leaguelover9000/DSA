#include <stdio.h>
#include <stdlib.h>
#define MAX 10

typedef struct{
    int elem[MAX];
    int count;
}Etype, *EPtr;

void initialize(EPtr );
void insertPos(EPtr , int ,int);
void deletePos(EPtr , int);
int locate(EPtr L, int );
int retrieve(EPtr L, int position);
void insertSorted(EPtr , int);
void display(EPtr );
void makeNULL(EPtr );

int main() {
    Etype myList;
    EPtr L = &myList;
    
    // Test 1: Initialize and display empty list
    initialize(L);
    printf("1. Empty list: ");
    display(L);
    printf("\n");

    // Test 2: Basic insertions at various positions
    printf("2. Basic insertions:\n");
    insertPos(L, 100, 0);  // Insert at beginning
    insertPos(L, 300, 1);  // Insert at end
    insertPos(L, 200, 1);  // Insert in middle
    printf("   After inserts: ");
    display(L);
    printf("\n");

    // Test 3: Edge case - insert at count position (append)
    printf("3. Append operation:\n");
    insertPos(L, 400, L->count);
    printf("   After append: ");
    display(L);
    printf("\n");

    // Test 4: Error case - invalid position
    printf("4. Invalid position test:\n");
    insertPos(L, 999, 99);
    printf("   List unchanged: ");
    display(L);
    printf("\n");

    // Test 5: Locate function tests
    printf("5. Locate function:\n");
    printf("   Position of 200: %d\n", locate(L, 200));
    printf("   Position of 999: %d\n", locate(L, 999));
    printf("\n");

    // Test 6: Retrieve function tests
    printf("6. Retrieve function:\n");
    printf("   Element at pos 1: %d\n", retrieve(L, 1));
    printf("   Element at pos 99: ");
    retrieve(L, 99);
    printf("\n");

    // Test 7: Delete operations
    printf("7. Delete operations:\n");
    deletePos(L, 1);
    printf("   After deleting pos 1: ");
    display(L);
    printf("\n");

    // Test 8: Error case - invalid delete position
    printf("8. Invalid delete test:\n");
    deletePos(L, 99);
    printf("   List unchanged: ");
    display(L);
    printf("\n");

    // Test 9: Insert sorted operations
    printf("9. Sorted insertions:\n");
    insertSorted(L, 250);
    insertSorted(L, 50);
    printf("   After sorted inserts: ");
    display(L);
    printf("\n");

    // Test 10: Try to overflow the array
    printf("10. Overflow test:\n");
    insertSorted(L, 450);
    insertSorted(L, 500);
    printf("   After overflow attempts: ");
    display(L);
    printf("\n");

    // Test 11: makeNULL function
    printf("11. makeNULL test:\n");
    makeNULL(L);
    printf("   After makeNULL: ");
    display(L);
    printf("\n");

    // Test 12: Operations on empty list after makeNULL
    printf("12. Operations on empty list:\n");
    deletePos(L, 0);
    printf("   Delete on empty: ");
    display(L);
    insertSorted(L, 999);
    printf("   Insert sorted on empty: ");
    display(L);
    printf("\n");

    // NO free() needed! The memory is automatically cleaned up
    printf("13. Program completed successfully.\n");

    return 0;
}

void initialize(EPtr L){

    L->count = 0;
}

void insertPos(EPtr L, int data, int position){

    if(position < 0 || position > L->count){
        printf("Invalid position: less or more\n");
        return ;
    }

    if(L->count == MAX){
        printf("Array is full");
        return ;
    }

    for(int i = L->count; i > position; i--){
        L->elem[i] = L->elem[i-1];
    }

    L->elem[position] = data;
    L->count++;
}

void deletePos(EPtr L, int position){

    if(position < 0 || position >= L->count){
        printf("Invalid position: less or more\n");
        return ;
    }

    for(int i = position; i < L->count - 1; i++){
        L->elem[i] = L->elem[i+1];
    }

    L->count--;
}

int locate(EPtr L, int data){

    for(int i = 0; i < L->count; i++){
        if(L->elem[i] == data){
            return i;
        }
    }

    return -1;
}

int retrieve(EPtr L, int position){

    if(position < 0 || position > L->count){
        printf("Invalid position: less or more\n");
        return -1;
    }

    for(int i = 0; i < L->count; i++){
        if(i == position){
            return L->elem[i];
        }
    }

    printf("Not found\n");

    return -1;

}

void insertSorted(EPtr L, int data){

    int i;

    for(i = 0; i < L->count; i++){
        if(data < L->elem[i]){
            break;
        }
    }

    insertPos(L, data, i);
}

void display(EPtr L){
    
    for(int i = 0; i < L->count; i++){
        printf("%d ", L->elem[i]);
    }

    printf("\n");
}

void makeNULL(EPtr L){

    L->count = 0;
}
