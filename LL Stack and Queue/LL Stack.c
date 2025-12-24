#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node{
    int data;
    struct Node * next;
}Node;

typedef struct{
    Node *top;
}Stack;

Stack* initialize(); 
bool isFull(Stack* s); 
bool isEmpty(Stack* s); 
void push(Stack* s, int value); 
int pop(Stack* s); 
int peek(Stack* s);
void display(Stack* s); 

int main() {
    Stack* top = initialize();  // initialize empty stack

    // 1. Push 1 to 10
    for (int i = 1; i <= 10; i++) {
        push(top, i);
        printf("Pushed %d, Top now: %d\n", i, peek(top));
    }

    // 2. Pop 5 values
    for (int i = 0; i < 5; i++) {
        int val = pop(top);
        printf("Popped %d, Top now: %d\n", val, peek(top));
    }

    // 3. Alternate push and pop
    push(top, 11);
    printf("Pushed 11, Top now: %d\n", peek(top));

    push(top, 12);
    printf("Pushed 12, Top now: %d\n", peek(top));

    int val = pop(top);
    printf("Popped %d, Top now: %d\n", val, peek(top));

    // 4. Pop until empty
    while (!isEmpty(top)) {
        int val = pop(top);
        if (!isEmpty(top))
            printf("Popped %d, Top now: %d\n", val, peek(top));
        else
            printf("Popped %d, Stack is now empty\n", val);
    }

    return 0;
}


Stack* initialize(){

    Stack *temp = malloc(sizeof(Stack));
    temp->top = NULL;

    return temp;
} 

bool isFull(Stack* s){
    return false;
} 
 
bool isEmpty(Stack* s){
    return s->top == NULL ? true : false;
} 
 
void push(Stack* s, int value){

    Node * temp = malloc(sizeof(Node));
    temp->data = value;
    temp->next = s->top;

    s->top = temp;
} 
 
int pop(Stack* s){

    if(isEmpty(s)){
        printf("Stack is empty.\n"); 
        return -1;
    }

    int temp = s->top->data;
    Node *delete = s->top;
    s->top = s->top->next;
    free(delete);

    return temp;
} 
 
int peek(Stack* s){

    if(isEmpty(s)){
        printf("Stack is empty.\n");
        return -1;
    }

    return s->top->data;
} 

void display(Stack* s){

    Stack *temp = s;

    while(temp->top != NULL){
        printf("%d ", pop(temp)); 
    }

    printf("\n");

}
 

