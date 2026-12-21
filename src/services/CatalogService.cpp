#include "services/CatalogService.hpp"
#include "utils/StringUtils.hpp"

namespace mr::services {

CatalogService::CatalogService(const repositories::IMovieRepository& movieRepo)
    : movieRepo_(movieRepo) {}

std::vector<models::Movie> CatalogService::getAllMovies() const {
    return movieRepo_.getAll();
}

std::optional<models::Movie> CatalogService::getMovieById(int id) const {
    return movieRepo_.getById(id);
}

std::vector<models::Movie> CatalogService::searchByTitle(const std::string& query) const {
    std::vector<models::Movie> result;
    for (const auto& movie : movieRepo_.getAll()) {
        if (utils::containsIgnoreCase(movie.getTitle(), query)) {
            result.push_back(movie);
        }
    }
    return result;
}

std::vector<models::Movie> CatalogService::searchByDirector(const std::string& query) const {
    std::vector<models::Movie> result;
    for (const auto& movie : movieRepo_.getAll()) {
        if (utils::containsIgnoreCase(movie.getDirector(), query)) {
            result.push_back(movie);
        }
    }
    return result;
}

std::vector<models::Movie> CatalogService::filterByGenre(const std::string& genre) const {
    std::vector<models::Movie> result;
    for (const auto& movie : movieRepo_.getAll()) {
        if (movie.hasGenre(genre)) {
            result.push_back(movie);
        }
    }
    return result;
}

} // namespace mr::services