#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *left, *right;
    int lthread, rthread;
};

struct Node* create(int data) {
    struct Node* n = malloc(sizeof(struct Node));
    n->data = data;
    n->left = n->right = NULL;
    n->lthread = n->rthread = 1;
    return n;
}

struct Node* insert(struct Node* root, int data) {
    struct Node *ptr = root, *parent = NULL;

    while (ptr != NULL) {
        parent = ptr;
        if (data < ptr->data) {
            if (ptr->lthread == 0)
                ptr = ptr->left;
            else break;
        } else {
            if (ptr->rthread == 0)
                ptr = ptr->right;
            else break;
        }
    }

    struct Node* n = create(data);

    if (parent == NULL)
        return n;

    if (data < parent->data) {
        n->left = parent->left;
        n->right = parent;
        parent->lthread = 0;
        parent->left = n;
    } else {
        n->right = parent->right;
        n->left = parent;
        parent->rthread = 0;
        parent->right = n;
    }
    return root;
}

struct Node* leftMost(struct Node* root) {
    while (root != NULL && root->lthread == 0)
        root = root->left;
    return root;
}

void inorder(struct Node* root) {
    struct Node* ptr = leftMost(root);

    while (ptr != NULL) {
        printf("%d ", ptr->data);

        if (ptr->rthread)
            ptr = ptr->right;
        else
            ptr = leftMost(ptr->right);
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