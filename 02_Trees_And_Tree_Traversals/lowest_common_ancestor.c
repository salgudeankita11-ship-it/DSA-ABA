#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    struct Node *left, *right;
};

struct Node* createTree()
{
    int value;

    printf("Enter node value (-1 for NULL): ");
    scanf("%d", &value);

    if (value == -1)
        return NULL;

    struct Node* newNode = malloc(sizeof(struct Node));
    newNode->data = value;

    printf("Enter left child of %d:\n", value);
    newNode->left = createTree();

    printf("Enter right child of %d:\n", value);
    newNode->right = createTree();

    return newNode;
}

struct Node* findLCA(struct Node* root, int n1, int n2)
{
    if (root == NULL)
        return NULL;

    if (root->data == n1 || root->data == n2)
        return root;

    struct Node* left = findLCA(root->left, n1, n2);
    struct Node* right = findLCA(root->right, n1, n2);

    if (left != NULL && right != NULL)
        return root;

    return (left != NULL) ? left : right;
}

int contains(struct Node* root, int value)
{
    if (root == NULL)
        return 0;

    if (root->data == value)
        return 1;

    return contains(root->left, value) ||
           contains(root->right, value);
}

void inorder(struct Node* root)
{
    if (root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

void preorder(struct Node* root)
{
    if (root != NULL)
    {
        printf("%d ", root->data);
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(struct Node* root)
{
    if (root != NULL)
    {
        postorder(root->left);
        postorder(root->right);
        printf("%d ", root->data);
    }
}

int main()
{
    struct Node* root;
    int n1, n2;

    printf("--- CREATE BINARY TREE ---\n");
    root = createTree();

    printf("\nInorder Traversal: ");
    inorder(root);

    printf("\nPreorder Traversal: ");
    preorder(root);

    printf("\nPostorder Traversal: ");
    postorder(root);

    printf("\n\nEnter first node: ");
    scanf("%d", &n1);

    printf("Enter second node: ");
    scanf("%d", &n2);

    if (!contains(root, n1) || !contains(root, n2))
    {
        printf("One or both nodes are not present.\n");
    }
    else
    {
        struct Node* lca = findLCA(root, n1, n2);

        printf("Lowest Common Ancestor: %d\n", lca->data);
    }

    return 0;
}