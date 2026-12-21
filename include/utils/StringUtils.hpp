#pragma once

#include <string>
#include <vector>

namespace mr::utils {

/**
 * @brief Разбивает строку по указанному разделителю.
 * @param str Исходная строка.
 * @param delimiter Символ-разделитель (например, '|' или ',').
 * @param keepEmpty Сохранять ли пустые токены (важно для пустых полей CSV).
 * @return Вектор подстрок.
 */
std::vector<std::string> split(const std::string& str, char delimiter, bool keepEmpty = false);

/**
 * @brief Объединяет вектор строк в одну строку через разделитель.
 * @param items Список строк.
 * @param delimiter Строка-разделитель.
 * @return Объединённая строка.
 */
std::string join(const std::vector<std::string>& items, const std::string& delimiter);

/**
 * @brief Удаляет пробельные символы в начале и конце строки.
 * @param str Исходная строка.
 * @return Очищенная строка.
 */
std::string trim(const std::string& str);

/**
 * @brief Переводит строку в нижний регистр (с поддержкой латиницы и кириллицы в UTF-8).
 * @param str Исходная строка в UTF-8.
 * @return Строка в нижнем регистре.
 */
std::string toLower(const std::string& str);

/**
 * @brief Проверяет, содержит ли строка text подстроку query без учёта регистра.
 * @param text Текст для поиска.
 * @param query Искомая подстрока.
 * @return true, если подстрока найдена.
 */
bool containsIgnoreCase(const std::string& text, const std::string& query);

} // namespace mr::utils