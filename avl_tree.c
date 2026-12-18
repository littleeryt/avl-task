/*
 * Task 2: AVL tree insertion with balancing (C)
 *
 * Algorithm
 *   1. Insert the key like a normal BST.
 *   2. On the way back up, update each node's height.
 *   3. Balance = height(left) - height(right).
 *   4. If balance > 1 or < -1, fix it with a rotation:
 *        Left-Left   -> right rotate
 *        Right-Right -> left rotate
 *        Left-Right  -> left rotate child, then right rotate
 *        Right-Left  -> right rotate child, then left rotate
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int key;
    struct Node *left, *right;
    int height;
} Node;

int height(Node *node) {
    return node ? node->height : 0;
}

int max(int a, int b) {
    return a > b ? a : b;
}

void update_height(Node *node) {
    node->height = 1 + max(height(node->left), height(node->right));
}

int balance_factor(Node *node) {
    return node ? height(node->left) - height(node->right) : 0;
}

Node *new_node(int key) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->key = key;
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

Node *rotate_right(Node *y) {
    Node *x = y->left;
    y->left = x->right;
    x->right = y;
    update_height(y);
    update_height(x);
    return x;
}

Node *rotate_left(Node *x) {
    Node *y = x->right;
    x->right = y->left;
    y->left = x;
    update_height(x);
    update_height(y);
    return y;
}

Node *insert(Node *node, int key) {
    /* 1. normal BST insert */
    if (node == NULL)
        return new_node(key);
    if (key < node->key)
        node->left = insert(node->left, key);
    else if (key > node->key)
        node->right = insert(node->right, key);
    else
        return node;   /* duplicates ignored */

    /* 2. update height */
    update_height(node);

    /* 3. check balance */
    int balance = balance_factor(node);

    /* 4. fix imbalance */
    if (balance > 1 && key < node->left->key)        /* Left-Left */
        return rotate_right(node);

    if (balance < -1 && key > node->right->key)      /* Right-Right */
        return rotate_left(node);

    if (balance > 1 && key > node->left->key) {      /* Left-Right */
        node->left = rotate_left(node->left);
        return rotate_right(node);
    }

    if (balance < -1 && key < node->right->key) {    /* Right-Left */
        node->right = rotate_right(node->right);
        return rotate_left(node);
    }

    return node;
}

void preorder(Node *node) {
    if (node) {
        printf("%d ", node->key);
        preorder(node->left);
        preorder(node->right);
    }
}

void inorder(Node *node) {
    if (node) {
        inorder(node->left);
        printf("%d ", node->key);
        inorder(node->right);
    }
}

int is_balanced(Node *node) {
    if (node == NULL) return 1;
    int b = balance_factor(node);
    return b >= -1 && b <= 1 && is_balanced(node->left) && is_balanced(node->right);
}

void free_tree(Node *node) {
    if (node) {
        free_tree(node->left);
        free_tree(node->right);
        free(node);
    }
}

int main(void) {
    Node *root = NULL;
    int keys[] = {10, 20, 30, 40, 50, 25};
    int count = sizeof(keys) / sizeof(keys[0]);

    for (int i = 0; i < count; i++) {
        root = insert(root, keys[i]);
        printf("Inserted %2d -> preorder: ", keys[i]);
        preorder(root);
        printf("| balanced: %s\n", is_balanced(root) ? "yes" : "no");
    }

    printf("Inorder (sorted): ");
    inorder(root);
    printf("\nRoot: %d | Tree height: %d\n", root->key, root->height);

    free_tree(root);
    return 0;
}
