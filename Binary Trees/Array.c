#include <stdio.h>
#include <stdlib.h>
#define MAX 12
#define EMPTY -1

typedef char Tree[MAX];

void findParent(Tree root);
void findChild(Tree root);
void findRoot(Tree root);

int main(){

    Tree root = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', EMPTY, EMPTY};

    int choice; 

    do{
        printf("What would you like to do?\n");
        printf("1. Find the parent in a certain index?\n");
        printf("2. Find the child in a certain index?\n");
        printf("3. Who is the root?\n");
        printf("Answer: ");

        scanf("%d", &choice);

        switch(choice){
            case 1: findParent(root);
            break;
            case 2: findChild(root);
            break;
        }
    }while(choice != 0);

    return 0;
}

void findParent(Tree root){

    printf("What index are you looking at? ");

    int index;

    scanf("%d", &index);

    root[(index - 1)/2] != EMPTY ? printf("The parent of that index is %c", root[(index - 1)/2]) : printf("This index is empty\n");

}

void findChild(Tree root){

    printf("What index are you looking at? ");

    int index;

    scanf("%d", &index);

    printf("Do you want to see the left(1) or right(2) child? ");

    int child;

    scanf("%d", &child);

    if(child == 1) printf("The left child of %d : %c\n", index, root[(2 * index) + child]);
    if(child == 2) printf("The right child of %d : %c\n", index, root[(2 * index) + child]);

}

// void findRoot(Tree root){

// }