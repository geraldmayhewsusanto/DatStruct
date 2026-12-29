#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    int data;
    int height;
    struct Node *left;
    struct Node *right;
} Node;

int height(Node *n) {
    return n ? n->height : 0;
}

int max(int a, int b) {
    return a > b ? a : b;
}

void updateHeight(Node *n) {
    if(n) n->height = 1 + max(height(n->left), height(n->right));
}

int getBalance(Node *n) {
    return n ? height(n->left) - height(n->right) : 0;
}

Node *createNode(int data) {
    Node *node  = (Node *)malloc(sizeof(Node));
    node->data  = data;
    node->height = 1;
    node->left  = NULL;
    node->right = NULL;
    return node;
}

Node *rotateRight(Node *y) {
    Node *x  = y->left;
    Node *T2 = x->right;
    x->right = y;
    y->left  = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node *rotateLeft(Node *x) {
    Node *y  = x->right;
    Node *T2 = y->left;
    y->left  = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node *balance(Node *n, int data) {
    updateHeight(n);
    int bf = getBalance(n);

    // LL
    if(bf > 1 && data < n->left->data) {
        printf("Rotasi Kanan (LL) pada node %d\n", n->data);
        return rotateRight(n);
    }
    // RR
    if(bf < -1 && data > n->right->data) {
        printf("Rotasi Kiri (RR) pada node %d\n", n->data);
        return rotateLeft(n);
    }
    // LR
    if(bf > 1 && data > n->left->data) {
        printf("Rotasi LR pada node %d\n", n->data);
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    // RL
    if(bf < -1 && data < n->right->data) {
        printf("Rotasi RL pada node %d\n", n->data);
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

Node *insert(Node *root, int data) {
    if(!root) return createNode(data);
    if(data < root->data)
        root->left  = insert(root->left,  data);
    else if(data > root->data)
        root->right = insert(root->right, data);
    else
        return root;
    return balance(root, data);
}

Node *minNode(Node *n) {
    while(n->left) n = n->left;
    return n;
}

Node *balanceDelete(Node *n) {
    updateHeight(n);
    int bf = getBalance(n);

    // LL
    if(bf > 1 && getBalance(n->left) >= 0) {
        printf("Rotasi Kanan (LL) pada node %d\n", n->data);
        return rotateRight(n);
    }
    // LR
    if(bf > 1 && getBalance(n->left) < 0) {
        printf("Rotasi LR pada node %d\n", n->data);
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    // RR
    if(bf < -1 && getBalance(n->right) <= 0) {
        printf("Rotasi Kiri (RR) pada node %d\n", n->data);
        return rotateLeft(n);
    }
    // RL
    if(bf < -1 && getBalance(n->right) > 0) {
        printf("Rotasi RL pada node %d\n", n->data);
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

Node *deleteNode(Node *root, int data) {
    if(!root) return NULL;
    if(data < root->data)
        root->left  = deleteNode(root->left,  data);
    else if(data > root->data)
        root->right = deleteNode(root->right, data);
    else {
        if(!root->left || !root->right) {
            Node *tmp = root->left ? root->left : root->right;
            free(root);
            return tmp;
        }
        Node *successor = minNode(root->right);
        root->data      = successor->data;
        root->right     = deleteNode(root->right, successor->data);
    }
    return balanceDelete(root);
}

void inorder(Node *root) {
    if(!root) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int main() {
    int N;
    scanf("%d", &N);

    Node *root = NULL;
    char op[10];
    int val;

    for(int i = 0; i < N; i++) {
        scanf("%s", op);
        if(strcmp(op, "INSERT") == 0) {
            scanf("%d", &val);
            printf("Insert %d\n", val);
            root = insert(root, val);
        } else if(strcmp(op, "DELETE") == 0) {
            scanf("%d", &val);
            printf("Delete %d\n", val);
            root = deleteNode(root, val);
        } else if(strcmp(op, "PRINT") == 0) {
            printf("Inorder: ");
            inorder(root);
            printf("\n");
        }
    }

    return 0;
}
