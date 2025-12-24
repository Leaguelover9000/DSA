#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX 10

typedef struct{
    int item[MAX];
    int top;
}Stack;

Stack* initialize(); 
bool isFull(Stack* s); 
bool isEmpty(Stack* s); 
void push(Stack* s, int value);
int pop(Stack* s);
int peek(Stack *s);
int top(Stack *s);
void display(Stack *s);

int main() {
    printf("=== Array Stack Test (with peek + top checks) ===\n");

    // 1. Initialize
    Stack *S = initialize();
    printf("\n[Init] Stack initialized\n");
    printf("isEmpty? %d (expect 1)\n", isEmpty(S));
    printf("Top index: %d (expect %d)\n", top(S), MAX); // Variation 2 starts at MAX

    // 2. Push values
    printf("\n[Push] 10, 20, 30\n");
    push(S, 10);
    push(S, 20);
    push(S, 30);
    display(S);
    printf("Top index: %d\n", top(S));
    printf("Top value: %d\n", peek(S));

    // 3. Pop values
    printf("\n[Pop]\n");
    printf("Popped: %d\n", pop(S));
    printf("Top index: %d\n", top(S));
    printf("Top value: %d\n", peek(S));

    printf("Popped: %d\n", pop(S));
    printf("Top index: %d\n", top(S));
    printf("Top value: %d\n", peek(S));

    display(S);

    // 4. Edge Case: Pop from empty
    printf("\n[Pop Empty]\n");
    pop(S); // removes last element
    printf("Top index: %d\n", top(S));
    printf("Top value: %d\n", peek(S)); // should handle empty safely

    printf("Try popping again (should handle safely)\n");
    pop(S);

    // 5. Push until full
    printf("\n[Push Until Full]\n");
    for (int i = 0; i < MAX + 2; i++) { // try 2 extra pushes
        printf("Pushing %d\n", i);
        push(S, i);
    }
    display(S);
    printf("Top index: %d\n", top(S));
    printf("Top value: %d\n", peek(S));

    // 6. Stress Test: Pop all
    printf("\n[Stress Pop All]\n");
    while (!isEmpty(S)) {
        printf("Popped: %d (top index after pop: %d)\n", pop(S), top(S));
    }
    printf("Final isEmpty? %d (expect 1)\n", isEmpty(S));
    printf("Final Top index: %d (expect %d)\n", top(S), MAX);

    return 0;
}

Stack* initialize(){

    Stack * temp = malloc(sizeof(Stack));
    temp->top = MAX;

    return temp;
} 

bool isFull(Stack* s){
    return s->top == 0 ? true : false;
}

bool isEmpty(Stack* s){ 
    return s->top == MAX ? true : false;
}

void push(Stack* s, int value){

    if(isFull(s)){
        printf("Stack is full.\n");
        return ;
    }

    s->top--;
    s->item[s->top] = value;
}

int pop(Stack* s){

    if(isEmpty(s)){
        printf("Stack is empty.\n");
        return -1;
    }

    int temp = s->item[s->top];

    s->top++;

    return temp;
}

int peek(Stack *s){

    if(isEmpty(s)){
        printf("Stack is empty.\n");
        return -1;
    }

    return s->item[s->top];
}

int top(Stack *s){  

    return s->top;
}

void display(Stack *s){

    if(isEmpty(s)){
        printf("Stack is empty.\n");
        return ;
    }

    for(int i = MAX - 1; i >= s->top ; i--){
        printf("%d ", s->item[i]);
    }

    printf("\n");
}




