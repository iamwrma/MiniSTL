#pragma once
#include <functional>

namespace ministl {

template<typename K, typename V>
class MiniMap {
    struct Node {
        K key;
        V val;
        Node* left;
        Node* right;
        Node(const K& k, const V& v) : key(k), val(v), left(nullptr), right(nullptr) {}
    };

    Node* root_ = nullptr;
    size_t size_ = 0;

    Node* insertNode(Node* node, const K& key, const V& val) {
        if (!node) { ++size_; return new Node(key, val); }
        if (key < node->key) node->left = insertNode(node->left, key, val);
        else if (key > node->key) node->right = insertNode(node->right, key, val);
        else node->val = val;  // update
        return node;
    }

    Node* findNode(Node* node, const K& key) const {
        if (!node) return nullptr;
        if (key == node->key) return node;
        if (key < node->key) return findNode(node->left, key);
        return findNode(node->right, key);
    }

    void inorderRec(Node* node, const std::function<void(const K&, const V&)>& fn) const {
        if (!node) return;
        inorderRec(node->left, fn);
        fn(node->key, node->val);
        inorderRec(node->right, fn);
    }

    void clearRec(Node* n) {
        if (!n) return;
        clearRec(n->left);
        clearRec(n->right);
        delete n;
    }

public:
    ~MiniMap() { clearRec(root_); }

    void insert(const K& k, const V& v) { root_ = insertNode(root_, k, v); }
    bool contains(const K& k) const { return findNode(root_, k) != nullptr; }

    V& operator[](const K& k) {
        Node* n = findNode(root_, k);
        if (n) return n->val;
        root_ = insertNode(root_, k, V{});
        return findNode(root_, k)->val;
    }

    V at(const K& k) const {
        Node* n = findNode(root_, k);
        if (!n) throw std::out_of_range("Key not found");
        return n->val;
    }

    size_t size() const { return size_; }

    // ✅ This version works for lambdas returning void
    void inorder(const std::function<void(const K&, const V&)>& fn) const {
        inorderRec(root_, fn);
    }
};

} // namespace ministl
