#include "services/TasteAnalyzer.hpp"
#include "utils/StringUtils.hpp"

namespace mr::services {

TasteProfile TasteAnalyzer::analyze(const models::User& user,
                                    const repositories::IMovieRepository& movieRepo) const {
    TasteProfile profile;

    // 1. Учитываем историю оценок пользователя
    for (const auto& [movieId, score] : user.getRatings()) {
        auto movieOpt = movieRepo.getById(movieId);
        if (!movieOpt.has_value()) {
            continue;
        }
        const auto& movie = *movieOpt;

        if (score >= 7) {
            // Оценка 7..10 даёт вес от +1.0 до +4.0
            double weight = static_cast<double>(score - 6);

            for (const auto& genre : movie.getGenres()) {
                profile.genreWeights[utils::toLower(utils::trim(genre))] += weight;
            }
            if (!movie.getDirector().empty()) {
                profile.directorWeights[utils::toLower(utils::trim(movie.getDirector()))] += weight * 0.8;
            }
            for (const auto& tag : movie.getTags()) {
                profile.tagWeights[utils::toLower(utils::trim(tag))] += weight * 0.5;
            }
        } else if (score <= 4) {
            // Оценка 1..4 даёт штраф от -1.0 до -4.0
            double penalty = static_cast<double>(5 - score);

            for (const auto& genre : movie.getGenres()) {
                profile.genreWeights[utils::toLower(utils::trim(genre))] -= penalty;
            }
            for (const auto& tag : movie.getTags()) {
                profile.tagWeights[utils::toLower(utils::trim(tag))] -= penalty * 0.5;
            }
        }
    }

    // 2. Добавляем бонус за явно выбранные любимые жанры (помогает при холодном старте)
    for (const auto& favGenre : user.getFavoriteGenres()) {
        profile.genreWeights[utils::toLower(utils::trim(favGenre))] += 3.0;
    }

    return profile;
}

} // namespace mr::services