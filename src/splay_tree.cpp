#include "splay_tree.h"

#include <vector>

namespace lab5 {

namespace {

// Правый поворот: левый сын x поднимается на место x
Node* rotateRight(Node* x) {
    Node* y = x->left;
    x->left = y->right;
    y->right = x;
    updateSize(x);
    updateSize(y);
    return y;
}

// Левый поворот: правый сын x поднимается на место x
Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateSize(x);
    updateSize(y);
    return y;
}

// splay для заведомо допустимого index
Node* splayValid(Node* t, int index) {
    int leftSize = getSize(t->left);
    if (index == leftSize) {
        return t;  // нужный символ уже в корне
    }
    if (index < leftSize) {  // символ слева
        Node* l = t->left;
        int llSize = getSize(l->left);
        if (index < llSize) {  // zig-zig: левый-левый
            l->left = splayValid(l->left, index);
            t = rotateRight(t);
        } else if (index > llSize) {  // zig-zag: левый-правый
            l->right = splayValid(l->right, index - llSize - 1);
            t->left = rotateLeft(l);
        }
        return rotateRight(t);
    } else {  // символ справа
        index = index - leftSize - 1;
        Node* r = t->right;
        int rlSize = getSize(r->left);
        if (index < rlSize) {  // zig-zag: правый-левый
            r->left = splayValid(r->left, index);
            t->right = rotateRight(r);
        } else if (index > rlSize) {  // zig-zig: правый-правый
            r->right = splayValid(r->right, index - rlSize - 1);
            t = rotateLeft(t);
        }
        return rotateLeft(t);
    }
}

}  // namespace

int getSize(const Node* node) {
    if (node == nullptr) {
        return 0;
    }
    return node->size;
}

void updateSize(Node* node) {
    if (node == nullptr) {
        return;
    }
    node->size = 1 + getSize(node->left) + getSize(node->right);
}

Node* newNode(char value) {
    Node* node = new Node;
    node->value = value;
    node->size = 1;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

Node* splay(Node* t, int index) {
    if (t == nullptr || index < 0 || index >= getSize(t)) {
        return t;
    }
    return splayValid(t, index);
}

Node* buildTree(const std::string* text, int from, int to) {
    if (text == nullptr || from >= to) {
        return nullptr;
    }
    int mid = (from + to) / 2;
    Node* node = newNode((*text)[mid]);
    node->left = buildTree(text, from, mid);
    node->right = buildTree(text, mid + 1, to);
    updateSize(node);
    return node;
}

void collectText(const Node* t, std::string* text) {
    if (text == nullptr) {
        return;
    }
    // обход слева направо со своим стеком: дерево может быть очень глубоким
    std::vector<const Node*> stack;
    const Node* cur = t;
    while (cur != nullptr || !stack.empty()) {
        while (cur != nullptr) {
            stack.push_back(cur);
            cur = cur->left;
        }
        cur = stack.back();
        stack.pop_back();
        text->push_back(cur->value);
        cur = cur->right;
    }
}

void destroyTree(Node* t) {
    // поворачиваем вправо, пока у корня есть левый сын, иначе удаляем корень
    while (t != nullptr) {
        if (t->left == nullptr) {
            Node* right = t->right;
            delete t;
            t = right;
        } else {
            Node* l = t->left;
            t->left = l->right;
            l->right = t;
            t = l;
        }
    }
}

}  // namespace lab5
