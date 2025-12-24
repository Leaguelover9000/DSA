#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct node{
    int data;
    struct node *left;
    struct node *right;
}*nodePtr;

nodePtr initializeTree(void){
    nodePtr head = NULL;
    return head;
}

void insertElem(nodePtr* T, int elem){

    nodePtr *trav, temp;

    for(trav = T; *trav != NULL && (*trav)->data != elem;){
        trav = (elem < (*trav)->data ? &(*trav)->left : &(*trav)->right);
    }

    if((*trav) == NULL){
        nodePtr temp = calloc(1, sizeof(struct node));
        temp->data = elem;
        (*trav) = temp;
    }

}

void deleteElem(nodePtr * T, int elem){

    nodePtr *trav, temp;

    for(trav = T; *trav != NULL && (*trav)->data != elem;){
        trav = (elem < (*trav)->data ? &(*trav)->left : &(*trav)->right);
    }

    if((*trav) != NULL){
        temp = (*trav);
        if((*trav)->left != NULL && (*trav)->right != NULL){
            nodePtr *search;
            for(search = &(*trav)->left; *search != NULL && (*search)->right != NULL; search = &(*search)->right){} 
            temp->data = (*search)->data;
            temp = (*search);
            (*search) = temp->left;
        }else{
            (*trav) = temp->left != NULL ? (*trav)->left : (*trav)->right;
        }
        free(temp);
    }
}

void inorder(nodePtr T){
    if(T != NULL){
        inorder(T->left);
        printf("%d ", T->data);
        inorder(T->right);
    }
}

int main() {

    nodePtr head = initializeTree();

    insertElem(&head, 10);
    insertElem(&head, 11);
    insertElem(&head, 8);
    insertElem(&head, 12);
    insertElem(&head, 14);
    insertElem(&head, 9);
    insertElem(&head, 7);
    insertElem(&head, 6);

    printf("Initial tree (inorder): ");
    inorder(head);
    printf("\n");

    printf("\nDeleting 8 (has two children)...\n");
    deleteElem(&head, 8);
    printf("Tree after deleting 8: ");
    inorder(head);
    printf("\n");

    printf("\nDeleting 14 (leaf)...\n");
    deleteElem(&head, 14);
    printf("Tree after deleting 14: ");
    inorder(head);
    printf("\n");

    printf("\nDeleting 7 (has one child)...\n");
    deleteElem(&head, 7);
    printf("Tree after deleting 7: ");
    inorder(head);
    printf("\n");

    printf("\nDeleting 10 (root)...\n");
    deleteElem(&head, 10);
    printf("Tree after deleting 10: ");
    inorder(head);
    printf("\n");

    printf("\nDeleting non-existing value 999...\n");
    deleteElem(&head, 999);
    printf("Tree after attempting delete: ");
    inorder(head);
    printf("\n");

    return 0;
}


