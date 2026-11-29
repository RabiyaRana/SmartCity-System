
#ifndef AVL_H
#define AVL_H

#include "../core/Junction.h"

template <typename K, typename V>
class AVL
{
private:
    struct Node
    {
        K key;
        V value;
        Node* left;
        Node* right;
        int height;

        Node(K k, V v)
        {
            key = k;
            value = v;
            left = nullptr;
            right = nullptr;
            height = 1;
        }
    };

    Node* root;

    static int getHeight(Node* r)
    {
        if (r == nullptr)
            return 0;

        return r->height;
    }

    static void updateHeight(Node* r)
    {
        if (r == nullptr)
            return;

        int leftHeight = getHeight(r->left);
        int rightHeight = getHeight(r->right);

        if (leftHeight > rightHeight)
            r->height = leftHeight + 1;
        else
            r->height = rightHeight + 1;
    }

    static int getBalanceFactor(Node* r)
    {
        if (r == nullptr)
            return 0;

        return getHeight(r->left) - getHeight(r->right);
    }

    static Node* rotateRight(Node* y)
    {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    static Node* rotateLeft(Node* x)
    {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    static Node* balance(Node* r)
    {
        if (r == nullptr)
            return r;

        updateHeight(r);

        int bf = getBalanceFactor(r);

        // LL case
        if (bf > 1 && getBalanceFactor(r->left) >= 0)
            return rotateRight(r);

        // LR case
        if (bf > 1 && getBalanceFactor(r->left) < 0)
        {
            r->left = rotateLeft(r->left);
            return rotateRight(r);
        }

        // RR case
        if (bf < -1 && getBalanceFactor(r->right) <= 0)
            return rotateLeft(r);

        // RL case
        if (bf < -1 && getBalanceFactor(r->right) > 0)
        {
            r->right = rotateRight(r->right);
            return rotateLeft(r);
        }

        return r;
    }

    static Node* insertNode(Node* r, K key, V value)
    {
        if (r == nullptr)
            return new Node(key, value);

        if (key < r->key)
            r->left = insertNode(r->left, key, value);
        else if (key > r->key)
            r->right = insertNode(r->right, key, value);
        else
            return r; // Duplicate key

        return balance(r);
    }

    static Node* findNode(Node* r, K key)
    {
        if (r == nullptr || r->key == key)
            return r;

        if (key < r->key)
            return findNode(r->left, key);

        return findNode(r->right, key);
    }

    template <typename Func>
    static void inOrder(Node* r, Func visit)
    {
        if (r == nullptr)
            return;

        inOrder(r->left, visit);
        visit(r->value);
        inOrder(r->right, visit);
    }

    template <typename Func>
    static void preOrder(Node* r, Func visit)
    {
        if (r == nullptr)
            return;

        visit(r->value);
        preOrder(r->left, visit);
        preOrder(r->right, visit);
    }

    static void removeNode(Node* r)
    {
        if (r == nullptr)
            return;

        removeNode(r->left);
        removeNode(r->right);

        delete r;
    }

public:
    AVL()
    {
        root = nullptr;
    }

    AVL(const AVL&) = delete;
    AVL& operator=(const AVL&) = delete;

    ~AVL()
    {
        clear();
    }

    void clear()
    {
        removeNode(root);
        root = nullptr;
    }

    bool insert(K key, V value)
    {
        if (findNode(root, key) != nullptr)
            return false;

        root = insertNode(root, key, value);
        return true;
    }

    V* find(K key)
    {
        Node* result = findNode(root, key);

        if (result == nullptr)
            return nullptr;

        return &result->value;
    }

    template <typename Func>
    void inorderTraversal(Func visit)
    {
        inOrder(root, visit);
    }

    template <typename Func>
    void preorderTraversal(Func visit)
    {
        preOrder(root, visit);
    }
    V* find(const K& k)
    {
        Node* n = root;

        while (n)
        {
            if (k < n->key)
                n = n->left;
            else if (n->key < k)
                n = n->right;
            else
                return &n->val;
        }

        return nullptr;
    }
};

#endif
