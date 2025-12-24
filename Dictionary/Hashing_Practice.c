#include <stdio.h>
#include <stdlib.h>
#define TABLE_SIZE 10

typedef struct Node{
    int key;
    struct Node *next;
}Buckets;

typedef struct{
    Buckets *dictionary[TABLE_SIZE];
}Dictionary;

int hash(int value);
Dictionary* createDictionary();
void addBook(Dictionary *dict, int isbn);
int searchBook(Dictionary *dict, int isbn);
void displayLibrary(Dictionary *dict);

int main(){
    // Create dictionary
    Dictionary *dict = createDictionary();
    
    // Add ISBNs
    addBook(dict, 542);
    addBook(dict, 783);
    addBook(dict, 219);
    addBook(dict, 654);
    addBook(dict, 327);
    addBook(dict, 891);
    addBook(dict, 542);
    addBook(dict, 108);
    addBook(dict, 435);
    
    // Display library
    displayLibrary(dict);
    
    // Search for books
    printf("\nSearching for ISBN 654: %s\n", searchBook(dict, 654) ? "FOUND" : "NOT FOUND");
    printf("Searching for ISBN 999: %s\n", searchBook(dict, 999) ? "FOUND" : "NOT FOUND");
    printf("Searching for ISBN 542: %s\n", searchBook(dict, 542) ? "FOUND" : "NOT FOUND");

    return 0;
}

int hash(int value){
    return value % 10;
}

Dictionary* createDictionary(){

    Dictionary* temp = malloc(sizeof(Dictionary));

    for(int i = 0; i < TABLE_SIZE; i++){
        temp->dictionary[i] = NULL;
    }

    return temp;
}

void addBook(Dictionary *dict, int isbn){

    int index = hash(isbn);

    Buckets *newnode = malloc(sizeof(Buckets));
    newnode->key = isbn;
    newnode->next = dict->dictionary[index];

    dict->dictionary[index] = newnode;
}

int searchBook(Dictionary *dict, int isbn){

    int index = hash(isbn);

    for(Buckets *trav = dict->dictionary[index]; trav != NULL; trav = trav->next){
        if(trav->key == isbn){
            return 1;
        }
    }

    return 0;
}

void displayLibrary(Dictionary *dict){
    
    for(int i = 0; i < TABLE_SIZE; i++){
        if(dict->dictionary[i] != NULL){
            printf("Dictionary[%d] -> ", i);
            Buckets *trav = dict->dictionary[i];
            for(; trav != NULL; trav = trav->next){
                printf("%d - ", trav->key);
            }
            if(trav == NULL) printf("NULL\n");  
        }
    }

}