#pragma once

#include "models/Movie.hpp"
#include "repositories/IMovieRepository.hpp"

#include <optional>
#include <string>
#include <vector>

namespace mr::services {

/**
 * @brief Сервис поиска и фильтрации каталога фильмов.
 */
class CatalogService {
public:
    explicit CatalogService(const repositories::IMovieRepository& movieRepo);

    std::vector<models::Movie> getAllMovies() const;
    std::optional<models::Movie> getMovieById(int id) const;
    std::vector<models::Movie> searchByTitle(const std::string& query) const;
    std::vector<models::Movie> searchByDirector(const std::string& query) const;
    std::vector<models::Movie> filterByGenre(const std::string& genre) const;

private:
    const repositories::IMovieRepository& movieRepo_;
};

} // namespace mr::services