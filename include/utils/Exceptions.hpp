#pragma once

#include <stdexcept>
#include <string>

namespace mr::utils {

/**
 * @brief Базовое исключение приложения.
 */
class AppException : public std::runtime_error {
public:
    explicit AppException(const std::string& message)
        : std::runtime_error(message) {}
};

/**
 * @brief Ошибка открытия или чтения/записи файла данных.
 */
class FileOpenException : public AppException {
public:
    explicit FileOpenException(const std::string& filePath)
        : AppException("Не удалось открыть файл: " + filePath) {}
};

/**
 * @brief Ошибка разбора (парсинга) строки из базы данных.
 */
class DataParseException : public AppException {
public:
    explicit DataParseException(const std::string& details)
        : AppException("Ошибка формата данных: " + details) {}
};

/**
 * @brief Ошибка валидации входных данных или параметров модели.
 */
class ValidationException : public AppException {
public:
    explicit ValidationException(const std::string& details)
        : AppException("Ошибка валидации: " + details) {}
};

/**
 * @brief Исключение, выбрасываемое при отсутствии запрашиваемой сущности (фильма/пользователя).
 */
class EntityNotFoundException : public AppException {
public:
    explicit EntityNotFoundException(const std::string& details)
        : AppException("Объект не найден: " + details) {}
};

} // namespace mr::utils