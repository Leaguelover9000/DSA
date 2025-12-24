#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 26

typedef struct Node{
    char name[10];
    int key;
    struct Node *next;
}Student;

typedef struct{
    Student *dictionary[MAX];
}Dictionary;

int hash(char *name);
Dictionary* createDictionary();
void addStudent(Dictionary *dict, char *name, int studentID);
int searchStudent(Dictionary *dict, char*name);
void displayDirectory(Dictionary * dict);

int main(){
    // Create dictionary
    Dictionary *dict = createDictionary();
    
    // Add students
    addStudent(dict, "Alice", 2301);
    addStudent(dict, "Bob", 2315);
    addStudent(dict, "Charlie", 2328);
    addStudent(dict, "Anna", 2401);
    addStudent(dict, "David", 2505);
    addStudent(dict, "Amanda", 2612);
    
    // Display directory
    displayDirectory(dict);
    
    // Search for students
    int result;
    
    result = searchStudent(dict, "Alice");
    if (result != -1) {
        printf("\nSearching for Alice: %d\n", result);
    } else {
        printf("\nSearching for Alice: NOT FOUND\n");
    }
    
    result = searchStudent(dict, "Eve");
    if (result != -1) {
        printf("Searching for Eve: %d\n", result);
    } else {
        printf("Searching for Eve: NOT FOUND\n");
    }
    
    result = searchStudent(dict, "Bob");
    if (result != -1) {
        printf("Searching for Bob: %d\n", result);
    } else {
        printf("Searching for Bob: NOT FOUND\n");
    }

    return 0;
}

int hash(char *name){
   return toupper(name[0]) - 'A';
}

Dictionary* createDictionary(){

    Dictionary * temp = malloc(sizeof(Dictionary));

    for(int i = 0; i < MAX; i++){
        temp->dictionary[i] = NULL;
    }

    return temp;
}

void addStudent(Dictionary *dict, char *name, int studentID){

    int index = hash(name);

    Student* newNode = malloc(sizeof(Student));
    strcpy(newNode->name, name);
    newNode->key = studentID;
    newNode->next = dict->dictionary[index];

    dict->dictionary[index] = newNode;
}

int searchStudent(Dictionary *dict, char*name){

    int index = hash(name);

    for(Student * trav = dict->dictionary[index]; trav != NULL; trav = trav->next){
        if(strcmp(trav->name, name) == 0) return trav->key;
    }

    return -1;
}

void displayDirectory(Dictionary * dict){

    for(int i = 0; i < MAX; i++){
        if(dict->dictionary[i] != NULL){
            printf("Students[%d] -> ", i);
            Student * trav = dict->dictionary[i];
            for(; trav != NULL;trav = trav->next){
                printf("(Name: %s & ID: %d) - ", trav->name, trav->key);
            }
            if(trav == NULL) printf("NULL\n");
        }
    }

}


