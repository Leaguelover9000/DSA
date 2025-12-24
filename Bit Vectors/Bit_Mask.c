#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

void initialize(unsigned char *set);
void insert(unsigned char *set, int element);
void delete(unsigned char *set, int element);
bool find(unsigned char set, int element);
unsigned char set_union(unsigned char A, unsigned char B);
unsigned char intersection(unsigned char A, unsigned char B);
unsigned char difference(unsigned char A, unsigned char B);
void display(unsigned char set);

int main() {
    unsigned char S;
    initialize(&S);

    printf("Initial set: ");
    display(S);   // {}

    // Insert elements
    insert(&S, 1);
    insert(&S, 3);
    insert(&S, 5);
    printf("After inserting 1, 3, 5: ");
    display(S);   // {1,3,5}

    // Delete an element
    delete(&S, 3);
    printf("After deleting 3: ");
    display(S);   // {1,5}

    // Find operation
    printf("Is 5 in the set? %s\n", find(S, 5) ? "Yes" : "No");
    printf("Is 3 in the set? %s\n", find(S, 3) ? "Yes" : "No");

    // Create two sets for union/intersection/difference
    unsigned char A, B;
    initialize(&A);
    initialize(&B);

    insert(&A, 1);
    insert(&A, 2);
    insert(&A, 3);

    insert(&B, 2);
    insert(&B, 3);
    insert(&B, 1);

    printf("Set A: ");
    display(A);   // {1,2,3}

    printf("Set B: ");
    display(B);   // {2,3,4}

    unsigned char U = set_union(A, B);
    printf("Union A ∪ B: ");
    display(U);   // {1,2,3,4}

    unsigned char I = intersection(A, B);
    printf("Intersection A ∩ B: ");
    display(I);   // {2,3}

    unsigned char D = difference(A, B);
    printf("Difference A - B: ");
    display(D);   // {1}

    return 0;
}


void initialize(unsigned char *set){
    (*set) = 0;
}

void insert(unsigned char *set, int element){

    if(element < 0 || element > 7){
        printf("Invalid text\n");
        return ;
    }

    (*set) |= (1 << element);
}

void delete(unsigned char *set, int element){

    if((*set) == 0){
        printf("Set is empty\n");
        return ;
    }

    if(element < 0 || element > 7){
        printf("Invalid text\n");
        return ;
    }

    (*set) &= (~(1 << element));
}

bool find(unsigned char set, int element){

    return set & (1 << element) ? true : false;
}

unsigned char set_union(unsigned char A, unsigned char B){
    return A | B;
}

unsigned char intersection(unsigned char A, unsigned char B){
    return A & B;
}

unsigned char difference(unsigned char A, unsigned char B){
    return A & ~B;
}

void display(unsigned char set){

    if(set == 0){
        printf("Set is empty\n");
        return ;
    }

    printf("{");

    int first = 1;
    
    for (int i = 0; i < 8; i++) {       
        if (set & (1 << i)) {           
            if (!first) printf(", ");
            printf("%d", i);
            first = 0;
        }
    }

    printf("}\n");
}



