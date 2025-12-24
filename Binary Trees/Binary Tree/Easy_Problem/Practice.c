#include <stdio.h>
#include <stdlib.h>

#define MAX 10

typedef struct node {
    int data;
    struct node *next;
} Node, *nodePtr;

typedef struct {
    nodePtr nodes[MAX];
    int root;
} ListOfChildren;

typedef struct {
    int items[MAX];
    int top;
} Stack;

// --- GIVEN FUNCTIONS (DON’T EDIT THESE) ---

void initLOC(ListOfChildren *L) {
    for (int i = 0; i < MAX; i++) {
        L->nodes[i] = NULL;
    }
    L->root = 0;
}

void initStack(Stack *S) {
    S->top = 0;
}

void push(Stack *S, int data) {
    if (S->top < MAX) {
        S->items[S->top++] = data;
    }
}

int pop(Stack *S) {
    if (S->top > 0) {
        return S->items[--S->top];
    }
    return -1;
}

int isEmpty(Stack *S) {
    return S->top == 0;
}

void insertTree(ListOfChildren *L, int data, int parent) {
    nodePtr temp = malloc(sizeof(Node));
    temp->data = data;
    temp->next = NULL;

    nodePtr *trav;
    for (trav = &L->nodes[parent]; *trav != NULL; trav = &(*trav)->next);
    *trav = temp;
}

void populateTree(ListOfChildren *L) {
    insertTree(L, 1, 0);
    insertTree(L, 2, 0);
    insertTree(L, 3, 1);
    insertTree(L, 4, 1);
    insertTree(L, 5, 1);
    insertTree(L, 6, 2);
    insertTree(L, 7, 2);
    insertTree(L, 8, 5);
    insertTree(L, 9, 5);
}

// --- YOUR TASK STARTS HERE ------------------------

void preorder(ListOfChildren *L) {
    Stack S;
    initStack(&S);

    printf("PREORDER: ");

    int index = L->root;

    while (1) {
        printf("")

    }

    printf("\n");
}

// --- END OF TASK ---------------------------------

int main() {
    ListOfChildren X;
    initLOC(&X);
    populateTree(&X);
    preorder(&X);
    return 0;
}
