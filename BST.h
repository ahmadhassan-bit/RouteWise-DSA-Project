#ifndef BST_H
#define BST_H

#include "Models.h"

// Each node stores a tracking ID and a non-owning pointer to its parcel.
// The left and right links form the BST, while height supports AVL balancing.
struct TreeNode {
    int key;           // tracking ID
    Parcel* parcel;    // not owned by the tree
    TreeNode* left;
    TreeNode* right;
    int height;

    TreeNode(int key, Parcel* parcel)
        : key(key), parcel(parcel), left(nullptr), right(nullptr), height(1) {}
};

// Plain binary search tree. The AVL tree reuses it and only adds balancing.
class BST {
protected:
    TreeNode* root;

    static int heightOf(TreeNode* node) { return node == nullptr ? 0 : node->height; }
    static void updateHeight(TreeNode* node);

    // Called after each insertion step: BST keeps the node as-is, while AVL overrides this hook.
    virtual TreeNode* balance(TreeNode* node) { return node; }

private:
    TreeNode* insertNode(TreeNode* node, int key, Parcel* parcel);
    void inorderVisit(TreeNode* node, void (*visit)(const Parcel&)) const;
    void destroy(TreeNode* node);

public:
    BST();
    virtual ~BST();

    // Copying is disabled because the tree owns dynamically allocated nodes.
    BST(const BST&) = delete;
    BST& operator=(const BST&) = delete;

    // Add a parcel using its tracking ID as the key; an existing key is ignored.
    void insert(int key, Parcel* parcel);
    // Return the matching parcel, or nullptr when the key is not in the tree.
    Parcel* search(int key) const;
    void inorder(void (*visit)(const Parcel&)) const;   // visits parcels in ascending key order
    int height() const { return heightOf(root); }
};

#endif
