#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int data;
    struct node *next;
} Node;

typedef struct{
    Node *head;
    int count;
}List; 

List* initialize(); 
void empty(List *list);
void insertFirst(List *list, int data);
void insertLast(List *list, int data);
void insertPos(List *list, int data, int index);
void deleteStart(List *list); 
void deleteLast(List *list);
void deletePos(List *list, int index); 
int retrieve(List *list, int index); 
int locate(List *list, int data); 
void display(List *list); 

int main() {
    printf("=== Linked List Test ===\n");

    // 1. Initialize
    List *L = initialize();
    printf("\n[Init] List initialized\n");
    display(L);

    // 2. Insertions
    printf("\n[Insert First] 10\n");
    insertFirst(L, 10);
    display(L);

    printf("\n[Insert Last] 20, 30\n");
    insertLast(L, 20);
    insertLast(L, 30);
    display(L);

    printf("\n[Insert Pos] insert 15 at index 1\n");
    insertPos(L, 15, 1);
    display(L);

    printf("\n[Insert Pos] insert 5 at index 0\n");
    insertPos(L, 5, 0);
    display(L);

    printf("\n[Insert Pos] insert 99 at last index\n");
    insertPos(L, 99, L->count);
    display(L);

    // 3. Retrieval & Search
    printf("\n[Retrieve]\n");
    printf("Index 0: %d\n", retrieve(L, 0));
    printf("Index 2: %d\n", retrieve(L, 2));
    printf("Last index: %d\n", retrieve(L, L->count - 1));

    printf("\n[Locate]\n");
    printf("Locate 20: %d\n", locate(L, 20));
    printf("Locate 99: %d\n", locate(L, 99));
    printf("Locate 100 (not found): %d\n", locate(L, 100));

    // 4. Deletions
    printf("\n[Delete Start]\n");
    deleteStart(L);
    display(L);

    printf("\n[Delete Last]\n");
    deleteLast(L);
    display(L);

    printf("\n[Delete Pos] index 1\n");
    deletePos(L, 1);
    display(L);

    printf("\n[Delete All]\n");
    while (L->count > 0) {
        deleteStart(L);
        display(L);
    }

    // 5. Empty & Reuse
    printf("\n[Empty & Reuse]\n");
    insertFirst(L, 42);
    insertLast(L, 84);
    display(L);
    printf("Now emptying list...\n");
    empty(L);
    display(L);

    // 6. Edge Cases
    printf("\n[Edge Cases]\n");
    List *L2 = initialize();
    printf("Insert into empty list with insertLast\n");
    insertLast(L2, 1);
    display(L2);

    printf("Invalid insert positions\n");
    insertPos(L2, 99, -1);
    insertPos(L2, 99, 5);

    printf("Delete from empty list\n");
    List *L3 = initialize();
    deleteStart(L3);
    deleteLast(L3);
    deletePos(L3, 0);

    printf("Retrieve invalid index\n");
    retrieve(L2, -1);
    retrieve(L2, 1000);

    printf("Locate in empty list\n");
    printf("Result: %d\n", locate(L3, 50));

    // 7. Stress Test
    printf("\n[Stress Test: Insert many nodes]\n");
    for (int i = 0; i < 100; i++) {
        insertLast(L, i);
    }
    display(L);
    printf("Count after stress insert: %d\n", L->count);

    return 0;
}

List* initialize(){

    List *temp = malloc(sizeof(List));

    if(temp == NULL){
        printf("Allocation failed.\n");
        return NULL;
    }

    temp->head = NULL;
    temp->count = 0;

    return temp;
}

void empty(List *list){

    if(list->head == NULL){
        printf("Head is already empty.\n");
        return ;
    }

    for(int i = 0; i < list->count; i++){
        Node *temp = list->head;
        list->head = list->head->next;
        free(temp);
    }

    list->count = 0;
}

void insertFirst(List *list, int data){

    Node *trav = malloc(sizeof(Node));
    trav->data = data;
    trav->next = list->head;

    list->head = trav;
    list->count++;
}

void insertLast(List *list, int data){

    Node **trav = &list->head;
    display(list);

    if((*trav) == NULL){
        insertFirst(list, data);
        return ;
    }

    for(; (*trav)->next != NULL; trav = &(*trav)->next){}

    Node *temp = malloc(sizeof(Node));
    temp->data = data;
    temp->next = NULL;

    (*trav)->next = temp;
    list->count++;
}

void insertPos(List *list, int data, int index){

    if(index < 0 || index >= list->count){
        printf("Invalid positions\n");
        return ;
    }

    if(index == 0){
        insertFirst(list, data);
        return ;
    }

    Node **trav = &list->head;

    for(int i = 0; index != i ; trav = &(*trav)->next, i++){}

    Node *temp = malloc(sizeof(Node));
    temp->data = data;
    temp->next = (*trav);

    (*trav) = temp;
    list->count++;
}

void deleteStart(List *list){

    if(list->head == NULL){
        printf("Head empty... bird brain. (TETO!?)\n");
        return ;
    }

    Node *temp = list->head;
    list->head = list->head->next;
    free(temp);
    list->count--;
}

void deleteLast(List *list){

    if(list->head == NULL){
        printf("Head empty... bird brain. (TETO!?)\n");
        return ;
    }

    Node **trav = &list->head;

    for(; (*trav)->next != NULL; trav = &(*trav)->next){}

    Node *delete = (*trav);
    (*trav) = NULL;
    free(delete);
    list->count--;
}

void deletePos(List *list, int index){

    if(list->head == NULL){
        printf("Head empty... bird brain. (TETO!?)\n");
        return ;
    }

    Node **trav = &list->head;

    for(int i = 0; i != index; i++, trav = &(*trav)->next){}

    Node *delete = (*trav);
    (*trav) = (*trav)->next;
    free(delete);
    list->count--;
}
 
int retrieve(List *list, int index){

    if(index < 0 || index >= list->count){
        printf("Invalid index.\n");
        return -1;
    }

    Node *current = list->head;

    int i = 0;

    for(; i != index; i++, current = current->next){}

    return i == index ? current->data : -1;
}

int locate(List *list, int data){

    if(list->head == NULL){
        printf("Invalid index.\n");
        return -1;
    }

    Node *current = list->head;

    int index = 0;

    for(; current != NULL; current = current->next, index++){
        if(data == current->data){
            return index;
        }
    }

    return -1;
}

void display(List *list){

    Node *current = list->head;

    for(; current != NULL; current = current->next){
        printf("%d ", current->data);
    }

    printf("\n");
}
