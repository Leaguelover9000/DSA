#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int val;
    struct node* left;
    struct node* right;
}Tree, *treePtr;

void initTree(treePtr *root){
    *root = NULL;
}

void insertElem(treePtr * root, int elem){

    treePtr *trav, temp;

    for(trav = root; (*trav) != NULL && (*trav)->val != elem; ){
        trav = elem < (*trav)->left ? &(*trav)->left : &(*trav)->right;
    }

    if(*trav == NULL){
        temp = calloc(1, sizeof(Tree));
        temp->val = elem;
        (*trav) = temp;
    }

}

int maximum(treePtr root){
    if(root == NULL) return 0;

    int res = root->val;
    int lres = maximum(root->left);
    int rres = maximum(root->right);

    if(lres > res){
        res = lres;
    }
    if(rres > res){
        res = rres;
    }

    return rres;
}