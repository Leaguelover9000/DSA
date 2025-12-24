#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct node{
    int value;
    struct node* left;
    struct node* right;
}*Tree;

void initTree(Tree *R);
void insertTree(Tree *R, int data);
void deleteTree(Tree *R, int data);
bool isMember(Tree R, int data);
int height(Tree R);
void preOrder(Tree R);
void inOrder(Tree R);
void postOrder(Tree R);
void levelOrder(Tree R);

int main(){

    Tree H;

    initTree(&H);

    int set[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45, 55, 65, 75, 85};

    for(int i = 0; i < 15; i++){
        insertTree(&H, set[i]);
    }

    printf("PREORDER:\n");
    preOrder(H);
    printf("\nINORDER:\n");
    inOrder(H);
    printf("\nPOSTORDER:\n");
    postOrder(H);
    printf("%d\n", height(H));
    printf("Is %d in the tree? %s\n", 25, isMember(H, 25) ? "TRUE" : "FALSE");
    printf("Is %d in the tree? %s\n", 55, isMember(H, 55) ? "TRUE" : "FALSE");
    printf("Is %d in the tree? %s\n", 90, isMember(H, 90) ? "TRUE" : "FALSE");
    insertTree(&H, 5);
    insertTree(&H, 95);
    deleteTree(&H, 70);

    return 0;
}

void initTree(Tree *R){
    *R = NULL;
}

void insertTree(Tree *R, int data){

    Tree *trav, temp;

    for(trav = R; *trav != NULL && (*trav)->value != data;){
        trav = (data < (*trav)->value) ? &(*trav)->left : &(*trav)->right;
    }

    if((*trav) == NULL){
        temp = calloc(1, sizeof(struct node));
        temp->value = data;
        (*trav) = temp;
    }

}

void deleteTree(Tree *R, int data){

    Tree *trav, temp;

    for(trav = R; (*trav) != NULL && (*trav)->value != data;){
        trav = (data < (*trav)->value) ? &(*trav)->left : &(*trav)->right;
    }

    if(*trav != NULL){
        temp = *trav;
        if(temp->left != NULL && temp->right != NULL){
            Tree *search;
            for(search = &temp->left; *search != NULL && (*search)->right != NULL; search = &(*search)->right){
                temp->value = (*search)->value;
                temp = *search;
                *search = temp->left;
            }
        }else trav = temp->left != NULL ? &(*trav)->left : &(*trav)->right;
        free(temp);
    }

}

bool isMember(Tree R, int data){
    Tree trav;
    for(trav = R; trav != NULL && trav->value != data; ){
        trav = data < trav->value ? trav->left : trav->right;
    }

    return trav != NULL ? true : false;
}

int height(Tree R){
    if(R == NULL) return -1;

    int lheight = height(R->left);
    int rheight = height(R->right);

    return (lheight > rheight ? lheight : rheight) + 1;
}

void preOrder(Tree R){
    if(R == NULL)  return;

    printf("%d ", R->value);
    preOrder(R->left);
    preOrder(R->right);
}

void inOrder(Tree R){
    if(R == NULL)  return;

    inOrder(R->left);
    printf("%d ", R->value);
    inOrder(R->right);
}

void postOrder(Tree R){
    if(R == NULL)  return;

    postOrder(R->left);
    postOrder(R->right);
    printf("%d ", R->value);
}
