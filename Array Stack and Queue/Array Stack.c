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
    printf("=== Array Stack Test ===\n");

    // 1. Initialize
    Stack *S = initialize();
    printf("\n[Init] Stack initialized\n");
    printf("isEmpty? %d (expect 1)\n", isEmpty(S));

    // 2. Push values
    printf("\n[Push] 10, 20, 30\n");
    push(S, 10);
    push(S, 20);
    push(S, 30);
    display(S); // expect: 30 20 10

    // 3. Peek
    printf("\n[Peek] Top element: %d (expect 30)\n", peek(S));

    // 4. Pop values
    printf("\n[Pop]\n");
    printf("Popped: %d (expect 30)\n", pop(S));
    printf("Popped: %d (expect 20)\n", pop(S));
    display(S); // expect: 10

    // 5. Edge Case: Pop from empty
    printf("\n[Pop Empty]\n");
    pop(S); // removes 10
    printf("Try popping again (should handle safely)\n");
    pop(S); // should not crash

    // 6. Edge Case: Peek on empty
    printf("\n[Peek Empty] (should handle safely)\n");
    peek(S);

    // 7. Push until full
    printf("\n[Push Until Full]\n");
    for (int i = 0; i < MAX + 2; i++) { // try 2 extra
        printf("Pushing %d\n", i);
        push(S, i);
    }
    display(S);

    // 8. Stress Test: Pop all
    printf("\n[Stress Pop All]\n");
    while (!isEmpty(S)) {
        printf("Popped: %d\n", pop(S));
    }
    printf("Final isEmpty? %d (expect 1)\n", isEmpty(S));

    return 0;
}

Stack* initialize(){

    Stack * temp = malloc(sizeof(Stack));
    temp->top = -1;

    return temp;
} 

bool isFull(Stack* s){
    return s->top == MAX-1 ? true : false;
}

bool isEmpty(Stack* s){ 
    return s->top < 0 ? true : false;
}

void push(Stack* s, int value){

    if(isFull(s)){
        printf("Stack is full.\n");
        return ;
    }

    s->top++;
    s->item[s->top] = value;
}

int pop(Stack* s){

    if(isEmpty(s)){
        printf("Stack is empty.\n");
        return -1;
    }

    int temp = s->item[s->top];

    s->top--;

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

    if(isEmpty(s)){
        printf("Stack is empty.\n");
        return -1;
    }

    return s->top;
}

void display(Stack *s){

    if(isEmpty(s)){
        printf("Stack is empty.\n");
        return ;
    }

    for(int i = s->top; i != -1; i--){
        printf("%d ", s->item[i]);
    }

    printf("\n");
}




