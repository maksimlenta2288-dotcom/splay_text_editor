#pragma once

#include <string>

namespace lab5 {

// Узел splay-дерева (структура из задания). Ключа нет: номер символа в тексте
// равен числу узлов левее него, его считаем через size.
struct Node {
    char value;  // Символ
    int size;    // Размер поддерева
    Node* left;
    Node* right;
};

/**
 * @brief Размер поддерева.
 * @param node Корень поддерева.
 * @return size узла; 0, если node == nullptr.
 */
int getSize(const Node* node);

/**
 * @brief Пересчёт size узла по его сыновьям.
 * @param node Узел; при nullptr ничего не делает.
 */
void updateSize(Node* node);

/**
 * @brief Создание узла без сыновей.
 * @param value Символ.
 * @return Новый узел с size = 1; освобождается через destroyTree.
 */
Node* newNode(char value);

/**
 * @brief Splay: поднимает в корень символ с номером index (с нуля).
 * @param t Корень дерева.
 * @param index Номер символа, от 0 до getSize(t) - 1.
 * @return Новый корень; t без изменений, если t == nullptr или index вне дерева.
 */
Node* splay(Node* t, int index);

/**
 * @brief Сбалансированное дерево из символов text[from..to-1]: середина – в корень.
 * @param text Строка; при nullptr или from >= to возвращает nullptr.
 * @param from Первый символ.
 * @param to Символ после последнего.
 * @return Корень нового дерева.
 */
Node* buildTree(const std::string* text, int from, int to);

/**
 * @brief Дописывает символы дерева в text по порядку (обход слева направо).
 * @param t Корень дерева.
 * @param text Куда дописывать; при nullptr ничего не делает.
 */
void collectText(const Node* t, std::string* text);

/**
 * @brief Удаление всех узлов дерева (без рекурсии).
 * @param t Корень; при nullptr ничего не делает.
 */
void destroyTree(Node* t);

}  // namespace lab5
