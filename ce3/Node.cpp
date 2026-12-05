/* Part of 051024-1 ADS1
   University of Vienna
   Author: Sagar Kale.

   NOTE: THE MAIN PURPOSE OF THIS CODE IS DEMONSTRATION OF
   DATA STRUCTURE CONCEPTS. THIS CODE MAY NOT NECESSARILY SHOW BEST SOFTWARE
   ENGINEERING PRACTICES!
*/

#include "Node.h"

// Constructor
Node::Node(int value) : data{value}, left{nullptr}, right{nullptr}, parent{nullptr}, height{0} {}

Node::~Node() {
    delete left;
    delete right;
}

// Search for a node with the given key
Node *Node::search(int key) {
    // Begin: Answer to Question
    Node *node = this;
    while (node != nullptr) {
        int data = node->data;
        if (data == key) {
            return node;
        }
        if (key < data) {
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return nullptr;
    // End: Answer to Question
}

// Insert a key into the tree
Node *Node::insert(int key) {
    // Begin: Answer to Question
    Node *duplicateNode = search(key);
    if (duplicateNode != nullptr) {
        return duplicateNode;
    }
    Node *parent = this;
    Node *node = this;
    // This looks for the leaf node where the new node can be inserted
    while (node != nullptr) {
        parent = node;
        if (node->data < key) {
            node = node->right;
        } else {
            node = node->left;
        }
    }
    // This sets the new node as either left or right child of the parent
    Node *new_node = new Node{key};
    new_node->parent = parent;
    if (parent->data < key) {
        parent->right = new_node;
    } else {
        parent->left = new_node;
    }
    return new_node;
    // End: Answer to Question
}

void Node::replace_self_in_parent_by(Node *replacement) {
    if (parent != nullptr) {
        if (parent->left == this)
            parent->left = replacement;
        else
            parent->right = replacement;
    }

    if (replacement != nullptr)
        replacement->parent = parent;
}

int get_height(Node *node) {
    if (node == nullptr)
        return -1;
    return node->height;
}

void update_height(Node *node) {
    int left_height = get_height(node->left);
    int right_height = get_height(node->right);

    node->height = (left_height > right_height ? left_height : right_height) + 1;
}

bool node_has_imbalance(Node *node) {
    if (node == nullptr)
        return false;

    int diff = get_height(node->left) - get_height(node->right);
    return diff > 1 || diff < -1;
}

bool node_is_right_heavy(Node *node) {
    if (node == nullptr)
        return false;

    return get_height(node->right) > get_height(node->left);
}

bool node_is_left_heavy(Node *node) {
    if (node == nullptr)
        return false;

    return get_height(node->left) > get_height(node->right);
}

Node *rotate_left(Node *node) {
    // Begin: Answer to Question
    Node *parent = node->right;
    Node *subtree = parent->left;
    node->replace_self_in_parent_by(parent);
    node->right = subtree;
    node->parent = parent;
    parent->left = node;
    if (subtree != nullptr) {
        subtree->parent = node;
    }
    update_height(node);
    update_height(parent);
    return parent;
    // End: Answer to Question
}

Node *rotate_right(Node *node) {
    // Begin: Answer to Question
    Node *parent = node->left;
    Node *subtree = parent->right;
    node->replace_self_in_parent_by(parent);
    node->parent = parent;
    node->left = subtree;
    parent->right = node;
    if (subtree != nullptr) {
        subtree->parent = node;
    }
    update_height(node);
    update_height(parent);
    return parent;
    // End: Answer to Question
}

Node *rebalance_and_update_heights(Node *node) {
    // Begin: Answer to Question
    Node *current = node;
    Node *root = node;

    while (current != nullptr) {
        update_height(current);
        if (node_has_imbalance(current)) {
            if (node_is_left_heavy(current)) {
                if (node_is_right_heavy(current->left)) {
                    rotate_left(current->left);
                }
                current = rotate_right(current);
            }
            if (node_is_right_heavy(current)) {
                if (node_is_left_heavy(current->right)) {
                    rotate_right(current->right);
                }
                current = rotate_left(current);
            }
        }
        root = current;
        current = current->parent;
    }
    return root;
    // End: Answer to Question
}

// AVL Tree Insert
Node *Node::avl_insert(int key) { return rebalance_and_update_heights(insert(key)); }
