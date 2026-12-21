#pragma once

#include <string>
#include <vector>

namespace mr::models {

/**
 * @brief Модель фильма в каталоге.
 */
class Movie {
public:
    /**
     * @brief Конструктор фильма с валидацией параметров.
     * @throws mr::utils::ValidationException При некорректном ID, названии, годе или рейтинге.
     */
    Movie(int id,
          std::string title,
          int year,
          std::vector<std::string> genres,
          std::string director,
          std::vector<std::string> tags,
          double rating);

    int getId() const;
    const std::string& getTitle() const;
    int getYear() const;
    const std::vector<std::string>& getGenres() const;
    const std::string& getDirector() const;
    const std::vector<std::string>& getTags() const;
    double getRating() const;

    /**
     * @brief Проверяет, относится ли фильм к указанному жанру (без учёта регистра).
     */
    bool hasGenre(const std::string& genre) const;

    /**
     * @brief Проверяет, содержит ли фильм указанный тег (без учёта регистра).
     */
    bool hasTag(const std::string& tag) const;

    /**
     * @brief Возвращает краткое строковое представление фильма для вывода.
     */
    std::string toString() const;

private:
    int id_;
    std::string title_;
    int year_;
    std::vector<std::string> genres_;
    std::string director_;
    std::vector<std::string> tags_;
    double rating_;
};

} // namespace mr::models