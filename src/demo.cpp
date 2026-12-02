#include "demo.h"

#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "text_editor.h"

namespace lab5 {

namespace {

inline constexpr int kEditsCount = 100000;
inline constexpr int kDocumentSizes[] = {10000, 100000, 1000000, 5000000};
inline constexpr int kLettersCount = 26;
inline constexpr int kOpKinds = 4;  // 0, 1 – вставка; 2 – удаление; 3 – чтение
inline constexpr int kOpDelete = 2;

void printStep(const TextEditor* editor, std::string operation) {
    std::cout << operation << "\t\"" << getText(editor) << "\"" << std::endl;
}

std::string toText(bool ok) { return ok ? "true" : "false"; }

char randomLetter() { return 'a' + rand() % kLettersCount; }

}  // namespace

void runExample() {
    TextEditor editor = createEditor();
    std::cout << "Пример: операции над строкой" << std::endl;
    std::string typed = "helo wrld";
    int typedLength = typed.size();
    for (int i = 0; i < typedLength; i++) {
        Insert(&editor, i, typed[i]);
    }
    printStep(&editor, "набрали текст   ");
    Insert(&editor, 3, 'l');
    printStep(&editor, "Insert(3, 'l')  ");
    Insert(&editor, 7, 'o');
    printStep(&editor, "Insert(7, 'o')  ");
    Delete(&editor, 0);
    printStep(&editor, "Delete(0)       ");
    Insert(&editor, 0, 'H');
    printStep(&editor, "Insert(0, 'H')  ");
    Insert(&editor, getLength(&editor), '!');
    printStep(&editor, "Insert(11, '!') ");
    std::cout << "Get_Index(4)    \t'" << Get_Index(&editor, 4) << "'" << std::endl;
    std::cout << "Get_Index(6)    \t'" << Get_Index(&editor, 6) << "'" << std::endl;

    std::cout << std::endl << "Неверные индексы:" << std::endl;
    std::cout << "Insert(100, 'x') -> " << toText(Insert(&editor, 100, 'x')) << std::endl;
    std::cout << "Insert(-1, 'x')  -> " << toText(Insert(&editor, -1, 'x')) << std::endl;
    std::cout << "Delete(12)       -> " << toText(Delete(&editor, 12)) << std::endl;
    std::cout << "Get_Index(-5)    -> " << (Get_Index(&editor, -5) == '\0' ? "нет символа" : "есть")
              << std::endl;
    printStep(&editor, "текст не изменился");
    destroyEditor(&editor);
    std::cout << "Delete(0) из пустого текста -> " << toText(Delete(&editor, 0)) << std::endl;
}

bool runBenchmark(int textLength, int count) {
    if (textLength < 0 || count < 0) {
        return false;
    }
    srand(textLength);
    std::string text;
    for (int i = 0; i < textLength; i++) {
        text.push_back(randomLetter());
    }
    std::vector<int> ops, positions;
    std::vector<char> chars;
    int length = textLength;  // длина текста по ходу правок
    for (int i = 0; i < count; i++) {
        int op = rand() % kOpKinds;
        if (op < kOpDelete) {
            positions.push_back(rand() % (length + 1));
            length++;
        } else if (length == 0) {  // удалять и читать нечего – тоже вставка
            op = 0;
            positions.push_back(0);
            length++;
        } else {
            positions.push_back(rand() % length);
            if (op == kOpDelete) {
                length--;
            }
        }
        ops.push_back(op);
        chars.push_back(randomLetter());
    }

    TextEditor editor = createEditor();
    loadText(&editor, text);
    std::string fromTree, fromString;  // все прочитанные символы подряд
    auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < count; i++) {
        if (ops[i] < kOpDelete) {
            Insert(&editor, positions[i], chars[i]);
        } else if (ops[i] == kOpDelete) {
            Delete(&editor, positions[i]);
        } else {
            fromTree.push_back(Get_Index(&editor, positions[i]));
        }
    }
    auto t1 = std::chrono::steady_clock::now();
    std::string simple = text;
    auto t2 = std::chrono::steady_clock::now();
    for (int i = 0; i < count; i++) {
        if (ops[i] < kOpDelete) {
            simple.insert(simple.begin() + positions[i], chars[i]);
        } else if (ops[i] == kOpDelete) {
            simple.erase(simple.begin() + positions[i]);
        } else {
            fromString.push_back(simple[positions[i]]);
        }
    }
    auto t3 = std::chrono::steady_clock::now();

    double splayMs = std::chrono::duration<double, std::milli>(t1 - t0).count();
    double stringMs = std::chrono::duration<double, std::milli>(t3 - t2).count();
    bool same = (fromTree == fromString) && (getText(&editor) == simple);
    std::cout << textLength << "\t\t" << count << "\t\t" << splayMs << "\t\t" << stringMs << "\t\t"
              << (same ? "совпадает" : "ОШИБКА") << std::endl;
    destroyEditor(&editor);
    return same;
}

bool runAllBenchmarks() {
    std::cout << std::endl << "Замер: документ + 100 000 случайных правок" << std::endl;
    std::cout << "длина текста\tправок\t\tsplay, мс\tstd::string, мс\tрезультат" << std::endl;
    bool allSame = true;
    for (int size : kDocumentSizes) {
        if (!runBenchmark(size, kEditsCount)) {
            allSame = false;
        }
    }
    return allSame;
}

}  // namespace lab5
