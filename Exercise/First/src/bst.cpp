#include "bst.hpp"

// TODO: implement recursive insert/find helpers in this .cpp only.
// Keep definitions out of headers to avoid ODR issues.
// This is only a minimal version for more information see fx. https://www.geeksforgeeks.org/cpp/cpp-binary-search-tree/

static void insert_rec(std::unique_ptr<Node>& n, int k) {
    if (!n) {
        n = std::make_unique<Node>(k);  // opret ny node
        return;
    }
    if (k < n->key) {
        insert_rec(n->left, k);
    } else if (k > n->key) {
        insert_rec(n->right, k);
    }
    // hvis k == n->key gør vi intet (ingen duplicates)
}

static bool find_rec(const Node* n, int k) {
    if (!n) return false;
    if (k == n->key) return true;
    if (k < n->key) return find_rec(n->left.get(), k);
    return find_rec(n->right.get(), k);
}

void BST::insert(int k) { insert_rec(root, k); }
bool BST::find(int k) const { return find_rec(root.get(), k); }
