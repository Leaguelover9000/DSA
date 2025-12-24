#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#define ARRAY_SIZE 8

typedef bool Set[ARRAY_SIZE];

void initialize(Set set);
void insert(Set set, int element);
void delete(Set set, int element);
bool find(Set set, int element);
void set_union(Set A, Set B, Set C);
void intersection(Set A, Set B, Set C);
void difference(Set A, Set B, Set C);
void display(Set set);

// CHAOS TEST
int main() {
    srand(time(NULL));

    Set A, B, C;
    initialize(A);
    initialize(B);
    initialize(C);

    printf("=== CHAOS TEST START ===\n\n");

    // STEP 1: Random insertions
    printf("[1] Random insertions into A and B:\n");
    for (int i = 0; i < 12; i++) { // more than 8 for chaos
        int valA = rand() % 10 - 1; // may go from -1 to 8
        int valB = rand() % 12 - 2; // may go from -2 to 9
        insert(A, valA);
        insert(B, valB);
    }
    printf("Set A: "); display(A);
    printf("Set B: "); display(B);

    // STEP 2: Random deletions (some invalid)
    printf("\n[2] Random deletions:\n");
    for (int i = 0; i < 10; i++) {
        int val = rand() % 10 - 1; // random invalids
        delete(A, val);
        delete(B, val);
    }
    printf("Set A after chaos deletes: "); display(A);
    printf("Set B after chaos deletes: "); display(B);

    // STEP 3: Random finds (mix valid + invalid)
    printf("\n[3] Random find operations:\n");
    for (int i = 0; i < 6; i++) {
        int val = rand() % 12 - 2;
        printf("Find %d in A: %s\n", val, find(A, val) ? "Found" : "Not found");
    }

    // STEP 4: Reuse output set for itself
    printf("\n[4] Reusing C as both input and output (self overwrite chaos):\n");
    insert(C, 1);
    insert(C, 3);
    insert(C, 5);
    printf("C before operation: "); display(C);
    set_union(C, A, C);
    printf("C after union with A: "); display(C);
    intersection(C, B, C);
    printf("C after intersection with B: "); display(C);
    difference(C, A, C);
    printf("C after difference with A: "); display(C);

    // STEP 5: Full set operations under chaos
    printf("\n[5] Forcing full set and empty set interplay:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) insert(A, i); // make A full
    initialize(B); // empty B5
    printf("A (full): "); display(A);
    printf("B (empty): "); display(B);
    difference(A, B, C);
    printf("A - B (should stay full): "); display(C);
    intersection(A, B, C);
    printf("A ∩ B (should be empty): "); display(C);
    set_union(A, B, C);
    printf("A ∪ B (should be full): "); display(C);

    printf("\n=== CHAOS TEST COMPLETE ===\n");
    return 0;
}

void initialize(Set set){

    for(int i = 0; i < ARRAY_SIZE; i++){
        set[i] = false;
    }

}

void insert(Set set, int element){

    if(element < 0 || element > 7){
        printf("Element range is invalid.\n");
        return;
    }

    set[element] = true;
}

void delete(Set set, int element){

    if(element < 0 || element > 7){
        printf("Element range is invalid.\n");
        return;
    }

    set[element] = false;

}

bool find(Set set, int element){

    if(element < 0 || element > 7){
        printf("Element range is invalid.\n");
        return false;
    }

    return set[element] ? true : false;

}

void set_union(Set A, Set B, Set C){

    for(int i = 0; i < ARRAY_SIZE; i++){
        C[i] = A[i] | B[i];
    }

}

void intersection(Set A, Set B, Set C){

    for(int i = 0; i < ARRAY_SIZE; i++){
        C[i] = A[i] & B[i];
    }
    
}

void difference(Set A, Set B, Set C){

    for(int i = 0; i < ARRAY_SIZE; i++){
        C[i] = A[i] & (~B[i]);
    }

}

void display(Set set){

    for(int i = 0; i < ARRAY_SIZE; i++){
        if(set[i] == true) printf("%d ", i);
    }

    printf("\n");
}
