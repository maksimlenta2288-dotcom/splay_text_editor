#pragma once

#include <string>

#include "splay_tree.h"

namespace lab5 {

// Текст редактора: корень splay-дерева, обход дерева слева направо даёт строку
struct TextEditor {
    Node* root;
};

/**
 * @brief Создание пустого редактора.
 * @return Редактор с пустым текстом; освобождается через destroyEditor.
 */
TextEditor createEditor();

/**
 * @brief Удаление всего текста.
 * @param editor Редактор; при nullptr ничего не делает.
 */
void destroyEditor(TextEditor* editor);

/**
 * @brief Insert(индекс, символ): добавить символ в позицию index, остальные сдвигаются вправо.
 * @param editor Редактор.
 * @param index Позиция, от 0 до длины текста (длина – вставка в конец).
 * @param value Символ.
 * @return false, если editor == nullptr или index вне [0, длина].
 */
bool Insert(TextEditor* editor, int index, char value);

/**
 * @brief Delete(индекс): удалить символ из позиции index.
 * @param editor Редактор.
 * @param index Позиция, от 0 до длины - 1.
 * @return false, если editor == nullptr, текст пустой или index вне текста.
 */
bool Delete(TextEditor* editor, int index);

/**
 * @brief Get_Index(индекс): символ на позиции index. Поднимает его в корень дерева.
 * @param editor Редактор.
 * @param index Позиция, от 0 до длины - 1.
 * @return Символ; '\0', если editor == nullptr или index вне текста.
 */
char Get_Index(TextEditor* editor, int index);

/**
 * @brief Длина текста.
 * @return Число символов; 0, если editor == nullptr.
 */
int getLength(const TextEditor* editor);

/**
 * @brief Весь текст строкой.
 * @return Текст; пустая строка, если editor == nullptr.
 */
std::string getText(const TextEditor* editor);

/**
 * @brief Открыть документ: заменить текст на text (дерево строится сбалансированным).
 * @param editor Редактор.
 * @param text Новый текст.
 * @return false, если editor == nullptr.
 */
bool loadText(TextEditor* editor, std::string text);

}  // namespace lab5
