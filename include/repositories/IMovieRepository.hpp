#pragma once

#include "models/Movie.hpp"

#include <optional>
#include <vector>

namespace mr::repositories {

/**
 * @brief Абстрактный интерфейс хранилища фильмов.
 */
class IMovieRepository {
public:
    virtual ~IMovieRepository() = default;

    /**
     * @brief Возвращает список всех фильмов из каталога.
     */
    virtual std::vector<models::Movie> getAll() const = 0;

    /**
     * @brief Ищет фильм по его уникальному ID.
     * @return Объект Movie или std::nullopt (если фильм не найден).
     */
    virtual std::optional<models::Movie> getById(int id) const = 0;
};

} // namespace mr::repositories