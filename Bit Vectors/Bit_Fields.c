#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct{
    unsigned int field : 8;
}Set;

void initialize(Set *set);
void insert(Set *set, int element);
void delete(Set *set, int element);
bool find(Set set, int elemet);
Set setUnion(Set A, Set B);
Set intersection(Set A, Set B);
Set difference(Set A, Set B);
void display(unsigned char set);

int main() {
    Set A, B, C;

    initialize(&A);
    initialize(&B);

    printf("Inserting elements into Set A: 1, 3, 5\n");
    insert(&A, 1);
    insert(&A, 3);
    insert(&A, 5);
    printf("Set A: ");
    display(A.field);

    printf("\nInserting elements into Set B: 3, 4, 6\n");
    insert(&B, 3);
    insert(&B, 4);
    insert(&B, 6);
    printf("Set B: ");
    display(B.field);

    printf("\nUnion (A ∪ B): ");
    C = setUnion(A, B);
    display(C.field);

    printf("Intersection (A ∩ B): ");
    C = intersection(A, B);
    display(C.field);

    printf("Difference (A - B): ");
    C = difference(A, B);
    display(C.field);

    printf("\nFinding element 3 in Set A: %s\n", find(A, 3) ? "Found" : "Not Found");
    printf("Finding element 7 in Set A: %s\n", find(A, 7) ? "Found" : "Not Found");

    printf("\nDeleting element 3 from Set A\n");
    delete(&A, 3);
    printf("Set A after deletion: ");
    display(A.field);

    return 0;
}

void initialize(Set *set){
    set->field = 0;
}

void insert(Set *set, int element){

    if(element < 0 || element > 7){
        printf("Invalid input\n");
        return ;
    }

    set->field |= 1 << element;
}

void delete(Set *set, int element){

    set->field &= (~(1 << element));
}

bool find(Set set, int element){
    return set.field & (1 << element) ? true : false;
}

Set setUnion(Set A, Set B){
    Set temp;
    temp.field = A.field | B.field;
    return temp;
}

Set intersection(Set A, Set B){
    Set temp;
    temp.field = A.field & B.field;
    return temp;
}

Set difference(Set A, Set B){
    Set temp;
    temp.field = A.field & (~B.field);
    return temp;
}

void display(unsigned char set){

    if(set == 0){
        printf("Set is empty\n");
        return;
    }

    unsigned int mask = 1; 

    for(int i = 0; i < 8; i++){
        if((1 << i) & set) printf("%d ", i); 
    }

    printf("\n");
}

