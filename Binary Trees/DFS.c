#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int value;
    struct Node* left;
    struct Node* right;
}Tree;

Tree* createNode(int level){

    Tree* temp = calloc(1, sizeof(Tree));
    temp->value = level;

    return temp;
}

void Inorder(Tree* root){

    if(root == NULL) return;

    Inorder(root->left);
    printf("%d ", root->value);
    Inorder(root->right);
}

void Preorder(Tree* root){

    if(root == NULL) return;
    
    printf("%d ", root->value);
    Preorder(root->left);
    Preorder(root->right);
}

void Postorder(Tree* root){

    if(root == NULL) return;

    Postorder(root->left);
    Postorder(root->right);
    printf("%d ", root->value);
}

int main(){

    Tree* root = createNode(10);
    Tree* n1 = createNode(11);
    Tree* n2 = createNode(12);
    Tree* n3 = createNode(13);
    Tree* n4 = createNode(14);
    Tree* n5 = createNode(15);

    root->left = n1;
    root->right = n2;
    root->left->left = n3;
    root->right->right = n4;
    root->left->left->left = n5;

    Inorder(root);
    printf("\n");
    Preorder(root);
    printf("\n");
    Postorder(root);

    free(root);
    free(n1);
    free(n2);
    free(n3);
    free(n4);
    free(n5);

    return 0;
}