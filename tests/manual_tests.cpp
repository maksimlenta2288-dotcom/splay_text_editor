// Проверочные сценарии: типичные, граничные (пустой текст, nullptr, края текста)
// и некорректные индексы
#include <cstdlib>
#include <iostream>
#include <string>

#include "splay_tree.h"
#include "text_editor.h"

namespace {

int failed = 0;

void check(bool ok, std::string name) {
    if (ok) {
        std::cout << "OK    " << name << std::endl;
    } else {
        std::cout << "FAIL  " << name << std::endl;
        failed++;
    }
}

void test_typical() {
    lab5::TextEditor editor = lab5::createEditor();
    std::string typed = "helo wrld";
    int typedLength = typed.size();
    for (int i = 0; i < typedLength; i++) {
        lab5::Insert(&editor, i, typed[i]);
    }
    check(lab5::getText(&editor) == "helo wrld", "набор текста вставками в конец");
    lab5::Insert(&editor, 3, 'l');
    lab5::Insert(&editor, 7, 'o');
    check(lab5::getText(&editor) == "hello world", "Insert в середину");
    lab5::Delete(&editor, 0);
    lab5::Insert(&editor, 0, 'H');
    check(lab5::getText(&editor) == "Hello world", "Delete и Insert в начало");
    check(lab5::Get_Index(&editor, 4) == 'o' && lab5::Get_Index(&editor, 6) == 'w',
          "Get_Index возвращает символы по номеру");
    check(editor.root->value == 'w', "Get_Index поднимает символ в корень");
    check(lab5::getText(&editor) == "Hello world", "Get_Index не меняет текст");
    lab5::destroyEditor(&editor);
}

void test_boundary() {
    lab5::TextEditor editor = lab5::createEditor();
    check(lab5::getText(&editor).empty() && lab5::getLength(&editor) == 0, "пустой текст");
    check(!lab5::Delete(&editor, 0), "Delete из пустого текста");
    check(lab5::Get_Index(&editor, 0) == '\0', "Get_Index в пустом тексте");
    check(lab5::Insert(&editor, 0, 'b'), "Insert(0) в пустой текст");
    check(lab5::Insert(&editor, 1, 'c') && lab5::Insert(&editor, 0, 'a'),
          "Insert в конец (index = длина) и в начало");
    check(lab5::getText(&editor) == "abc", "текст после вставок по краям");
    check(lab5::Delete(&editor, 2) && lab5::Delete(&editor, 0) && lab5::getText(&editor) == "b",
          "Delete последнего и первого символа");
    check(lab5::Delete(&editor, 0) && editor.root == nullptr, "удаление единственного символа");

    check(!lab5::Insert(nullptr, 0, 'x') && !lab5::Delete(nullptr, 0), "nullptr вместо редактора");
    check(lab5::Get_Index(nullptr, 0) == '\0' && lab5::getLength(nullptr) == 0, "nullptr: чтение");
    check(!lab5::loadText(nullptr, "abc") && lab5::getText(nullptr).empty(), "nullptr: текст");
    check(lab5::splay(nullptr, 0) == nullptr && lab5::getSize(nullptr) == 0,
          "splay и size для nullptr");

    lab5::loadText(&editor, "");
    check(editor.root == nullptr, "loadText пустой строки");
    lab5::loadText(&editor, "abcdefg");
    check(lab5::getText(&editor) == "abcdefg" && editor.root->value == 'd',
          "loadText строит сбалансированное дерево");
    lab5::destroyEditor(&editor);
    lab5::destroyEditor(nullptr);
}

void test_invalid_index() {
    lab5::TextEditor editor = lab5::createEditor();
    lab5::loadText(&editor, "Hello");
    check(!lab5::Insert(&editor, -1, 'x') && !lab5::Insert(&editor, 6, 'x'),
          "Insert: индекс вне [0, длина]");
    check(!lab5::Delete(&editor, -1) && !lab5::Delete(&editor, 5), "Delete: индекс вне текста");
    check(lab5::Get_Index(&editor, -5) == '\0' && lab5::Get_Index(&editor, 5) == '\0',
          "Get_Index: индекс вне текста");
    check(lab5::getText(&editor) == "Hello", "неверные индексы не меняют текст");
    lab5::Node* root = editor.root;
    check(lab5::splay(root, 100) == root, "splay с неверным индексом ничего не меняет");
    lab5::destroyEditor(&editor);
}

void test_random_against_string() {
    lab5::TextEditor editor = lab5::createEditor();
    std::string simple;
    bool same = true;
    srand(5);
    for (int i = 0; i < 20000 && same; i++) {
        int n = simple.size();
        int op = rand() % 4;
        char c = 'a' + rand() % 26;
        int pos = rand() % (n + 2) - 1;  // иногда -1 и n+1 – неверные
        if (op <= 1) {
            bool ok = lab5::Insert(&editor, pos, c);
            if (ok != (pos >= 0 && pos <= n)) same = false;
            if (ok) simple.insert(simple.begin() + pos, c);
        } else if (op == 2) {
            bool ok = lab5::Delete(&editor, pos);
            if (ok != (pos >= 0 && pos < n)) same = false;
            if (ok) simple.erase(simple.begin() + pos);
        } else {
            char got = lab5::Get_Index(&editor, pos);
            char want = (pos >= 0 && pos < n) ? simple[pos] : '\0';
            if (got != want) same = false;
        }
        int length = simple.size();
        if (lab5::getSize(editor.root) != length) same = false;
    }
    check(same && lab5::getText(&editor) == simple, "20 000 случайных операций = std::string");
    lab5::destroyEditor(&editor);
}

void test_long_typing() {
    lab5::TextEditor editor = lab5::createEditor();
    const int count = 200000;
    for (int i = 0; i < count; i++) {
        lab5::Insert(&editor, i, 'a' + i % 26);
    }
    check(lab5::Get_Index(&editor, 0) == 'a' &&
              lab5::Get_Index(&editor, count - 1) == 'a' + (count - 1) % 26,
          "200 000 символов набраны подряд, чтение с краёв");
    check(lab5::getLength(&editor) == count, "длина после набора");
    lab5::destroyEditor(&editor);
}

}  // namespace

int main() {
    test_typical();
    test_boundary();
    test_invalid_index();
    test_random_against_string();
    test_long_typing();
    std::cout << (failed == 0 ? "Все проверки пройдены" : "Есть ошибки") << std::endl;
    return failed == 0 ? 0 : 1;
}
