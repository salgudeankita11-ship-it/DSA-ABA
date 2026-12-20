#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
    int lthread, rthread;
};

struct Node* insert(struct Node* root, int data) {
    struct Node* n = malloc(sizeof(struct Node));
    n->data = data;
    n->left = n->right = NULL;
    n->lthread = n->rthread = 1;

    if (root == NULL)
        return n;

    struct Node* p = root;

    while (1) {
        if (data < p->data) {
            if (p->lthread == 0)
                p = p->left;
            else {
                n->left = p->left;
                n->right = p;
                p->left = n;
                p->lthread = 0;
                break;
            }
        } else {
            if (p->rthread == 0)
                p = p->right;
            else {
                n->right = p->right;
                n->left = p;
                p->right = n;
                p->rthread = 0;
                break;
            }
        }
    }
    return root;
}

int main() {
    struct Node* root = NULL;

    root = insert(root, 40);
    root = insert(root, 20);
    root = insert(root, 60);
    root = insert(root, 10);

    printf("Nodes inserted successfully");
    return 0;
}