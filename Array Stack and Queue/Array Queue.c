#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define MAX 10

typedef struct{
    int items[MAX];
    int count;
}List;

typedef struct{
    List list;
    int front;
    int rear;
}Queue;

Queue* initialize(); 
bool isFull(Queue* q);  
bool isEmpty(Queue* q);  
void enqueue(Queue* q, int value);
int dequeue(Queue* q); 
int front(Queue* q); 
void display(Queue* q); 

int main(){
    Queue *Q = initialize();
}

Queue* initialize(){
    Queue *temp = malloc(sizeof(Queue));
    temp->front = -1;
    temp->rear = -1;
    temp->list.count = 0;

    return temp;
}

bool isFull(Queue* q){
    return q->list.count == MAX ? true : false; 
}
 
bool isEmpty(Queue* q){ 
    return q->list.count == 0 ? true : false;
}
  
void enqueue(Queue* q, int value){

    if(isFull(q)){
        printf("The Queue is full.\n");
        return ;
    }

    if(isEmpty(q)){
        q->front = 0;
        q->rear = 0;
    }

    q->rear = (q->rear + 1) % MAX;
    q->list.items[q->rear] = value;

    q->list.count++;
}

int dequeue(Queue* q){

    if(isEmpty(q)){
        printf("Queue is empty");
        return -1;
    }

    int temp = q->list.items[q->front];

    if(q->front == q->rear){
        q->front = -1;
        q->rear = -1;
    }else{
        q->front = (q->front + 1) % MAX;
    }

    q->list.count--;

    return temp;
}
 
int front(Queue* q){

    if(isEmpty(q)){
        printf("Queue is empty.\n");
        return -1;
    }

    return q->list.items[q->front];
}

void display(Queue* q){

    if(isEmpty(q)){
        printf("Queue is empty.\n");
        return ;
    }

    for(int i = q->front; i < q->list.count; i++){
        printf("%d ", q->list.items[i]);
    }

    printf("\n"); 
}
