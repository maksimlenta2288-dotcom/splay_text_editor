#include "text_editor.h"

namespace lab5 {

TextEditor createEditor() {
    TextEditor editor;
    editor.root = nullptr;
    return editor;
}

void destroyEditor(TextEditor* editor) {
    if (editor == nullptr) {
        return;
    }
    destroyTree(editor->root);
    editor->root = nullptr;
}

bool Insert(TextEditor* editor, int index, char value) {
    if (editor == nullptr) {
        return false;
    }
    int n = getSize(editor->root);
    if (index < 0 || index > n) {
        return false;
    }
    Node* node = newNode(value);
    if (index == n) {  // в конец: весь текст становится левым поддеревом
        node->left = editor->root;
    } else {  // символ с номером index – в корень, всё левее него переходит к новому узлу
        Node* root = splay(editor->root, index);
        node->left = root->left;
        root->left = nullptr;
        updateSize(root);
        node->right = root;
    }
    updateSize(node);
    editor->root = node;
    return true;
}

bool Delete(TextEditor* editor, int index) {
    if (editor == nullptr || index < 0 || index >= getSize(editor->root)) {
        return false;
    }
    Node* root = splay(editor->root, index);  // удаляемый символ – в корень
    Node* left = root->left;
    Node* right = root->right;
    delete root;
    if (left == nullptr) {
        editor->root = right;
    } else {  // последний символ левой части – в корень, у него нет правого сына
        left = splay(left, getSize(left) - 1);
        left->right = right;
        updateSize(left);
        editor->root = left;
    }
    return true;
}

char Get_Index(TextEditor* editor, int index) {
    if (editor == nullptr || index < 0 || index >= getSize(editor->root)) {
        return '\0';
    }
    editor->root = splay(editor->root, index);
    return editor->root->value;
}

int getLength(const TextEditor* editor) {
    if (editor == nullptr) {
        return 0;
    }
    return getSize(editor->root);
}

std::string getText(const TextEditor* editor) {
    std::string text;
    if (editor != nullptr) {
        collectText(editor->root, &text);
    }
    return text;
}

bool loadText(TextEditor* editor, std::string text) {
    if (editor == nullptr) {
        return false;
    }
    destroyEditor(editor);
    int length = text.size();
    editor->root = buildTree(&text, 0, length);
    return true;
}

}  // namespace lab5
