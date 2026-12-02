#pragma once

namespace lab5 {

/**
 * @brief Пример: набираем «helo wrld» с опечатками, исправляем операциями
 *        Insert / Delete, читаем Get_Index и пробуем неверные индексы. Вывод в консоль.
 */
void runExample();

/**
 * @brief Замер: документ из textLength случайных букв и count случайных правок
 *        (вставка 50 %, удаление 25 %, чтение 25 %) в splay-дереве и в std::string.
 *        Печатает строку таблицы.
 * @param textLength Длина документа, >= 0.
 * @param count Число правок, >= 0.
 * @return false, если ответы структур разошлись или параметры отрицательные.
 */
bool runBenchmark(int textLength, int count);

/**
 * @brief Все замеры для таблицы: документы 10 тыс. – 5 млн символов по 100 000 правок.
 * @return false, если хотя бы один замер разошёлся с std::string.
 */
bool runAllBenchmarks();

}  // namespace lab5
