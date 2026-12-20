#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data, npl;
    struct Node *left, *right;
};

struct Node* merge(struct Node* a, struct Node* b) {
    if (a == NULL) return b;
    if (b == NULL) return a;

    if (a->data > b->data) {
        struct Node* temp = a;
        a = b;
        b = temp;
    }

    a->right = merge(a->right, b);

    int l = a->left ? a->left->npl : -1;
    int r = a->right ? a->right->npl : -1;

    if (l < r) {
        struct Node* temp = a->left;
        a->left = a->right;
        a->right = temp;
    }

    a->npl = (a->right ? a->right->npl : -1) + 1;
    return a;
}

struct Node* insert(struct Node* root, int x) {
    struct Node* n = malloc(sizeof(struct Node));
    n->data = x;
    n->npl = 0;
    n->left = n->right = NULL;
    return merge(root, n);
}

void inorder(struct Node* root) {
    if (root) {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

int main() {
    struct Node* root = NULL;

    root = insert(root, 20);
    root = insert(root, 10);
    root = insert(root, 30);
    root = insert(root, 5);
    root = insert(root, 15);

    printf("Inorder Traversal: ");
    inorder(root);

    return 0;
}