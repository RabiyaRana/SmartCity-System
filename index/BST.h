#ifndef BST_H            // was AVL_H (same guard as AVL.h = bug)
#define BST_H

template <typename K, typename V>
class BST
{
    struct Node
    {
        K key;
        V value;
        Node* left;
        Node* right;

        Node(const K& k, const V& v)
        {
            key = k;
            value = v;
            left = nullptr;
            right = nullptr;
        }
    };

    Node* root;
    int count = 0;

    // ---------- INORDER ----------
    template <typename F>
    static void inRec(Node* n, F& f)
    {
        if (n == nullptr)
            return;

        inRec(n->left, f);
        f(n->key, n->value);
        inRec(n->right, f);
    }

    // ---------- PREORDER ----------
    template <typename F>
    static void preRec(Node* n, F& f)
    {
        if (n == nullptr)
            return;

        f(n->key, n->value);
        preRec(n->left, f);
        preRec(n->right, f);
    }

    // ---------- FREE ALL NODES ----------
    static void destroy(Node* n)
    {
        if (n == nullptr)
            return;

        destroy(n->left);
        destroy(n->right);

        delete n->value;
        delete n;
    }

public:

    BST()
    {
        root = nullptr;
    }

    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    ~BST()
    {
        clear();
    }

    // ---------- INSERT ----------
    bool insert(const K& key, const V& value)
    {
        Node* newNode = new Node(key, value);

        if (root == nullptr)
        {
            root = newNode;
            ++count;
            return true;
        }

        Node* curr = root;
        Node* parent = nullptr;

        while (curr != nullptr)
        {
            parent = curr;

            if (key < curr->key)
                curr = curr->left;

            else if (key > curr->key)
                curr = curr->right;

            else
            {
                delete newNode;
                return false;
            }
        }

        if (key < parent->key)
            parent->left = newNode;
        else
            parent->right = newNode;

        ++count;
        return true;
    }

    // ---------- FIND ----------
    V* find(const K& key)
    {
        Node* curr = root;

        while (curr != nullptr)
        {
            if (key == curr->key)
                return &curr->value;

            curr = (key < curr->key) ?
                curr->left : curr->right;
        }

        return nullptr;
    }

    // ---------- DELETE ----------
    bool remove(const K& key)
    {
        Node* curr = root;
        Node* parent = nullptr;

        // Find node and its parent
        while (curr != nullptr && curr->key != key)
        {
            parent = curr;

            curr = (key < curr->key) ?
                curr->left : curr->right;
        }

        if (curr == nullptr)
            return false;

        // Case 3: Two children
        if (curr->left != nullptr && curr->right != nullptr)
        {
            Node* succParent = curr;
            Node* succ = curr->right;

            // Find inorder successor
            while (succ->left != nullptr)
            {
                succParent = succ;
                succ = succ->left;
            }

            // Save old Incident pointer
            V oldValue = curr->value;

            // Move successor's key and pointer
            curr->key = succ->key;
            curr->value = succ->value;

            // Delete the original Incident object
            delete oldValue;

            // Now remove successor node
            curr = succ;
            parent = succParent;

            // Successor has no left child
            Node* child = curr->right;

            if (parent->left == curr)
                parent->left = child;
            else
                parent->right = child;

            // Do not delete curr->value because
            // it has already been transferred
            delete curr;
            --count;                      // NEW
            return true;
        }

        // Case 1 & 2: Zero or one child
        Node* child = curr->left ?
            curr->left : curr->right;

        if (parent == nullptr)
            root = child;

        else if (parent->left == curr)
            parent->left = child;

        else
            parent->right = child;

        // Delete the removed Incident object
        delete curr->value;
        delete curr;
        --count;                          // NEW
        return true;
    }

    int size() const
    {
        return count;
    }

    // ---------- INORDER ----------
    template <typename F>
    void inorder(F f) const
    {
        inRec(root, f);
    }

    // ---------- PREORDER ----------
    template <typename F>
    void preorder(F f) const
    {
        preRec(root, f);
    }

    // ---------- CLEAR ----------
    void clear()
    {
        destroy(root);
        root = nullptr;
        count = 0;
    }
};

#endif