#pragma once

#include "models/User.hpp"
#include "repositories/IMovieRepository.hpp"

#include <string>
#include <unordered_map>

namespace mr::services {

/**
 * @brief Численный профиль вкусов пользователя (словари весов признаков).
 */
struct TasteProfile {
    std::unordered_map<std::string, double> genreWeights;
    std::unordered_map<std::string, double> directorWeights;
    std::unordered_map<std::string, double> tagWeights;
};

/**
 * @brief Анализатор предпочтений пользователя по его оценкам и любимым жанрам.
 */
class TasteAnalyzer {
public:
    /**
     * @brief Строит профиль вкусов на основе оценок пользователя и каталога фильмов.
     */
    TasteProfile analyze(const models::User& user,
                         const repositories::IMovieRepository& movieRepo) const;
};

} // namespace mr::services