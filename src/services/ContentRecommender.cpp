#include "services/ContentRecommender.hpp"
#include "utils/StringUtils.hpp"

#include <algorithm>

namespace mr::services {

namespace {

double findWeight(const std::unordered_map<std::string, double>& weights, const std::string& key) {
    auto it = weights.find(utils::toLower(utils::trim(key)));
    return (it != weights.end()) ? it->second : 0.0;
}

} // namespace

ContentRecommender::ContentRecommender(const repositories::IMovieRepository& movieRepo)
    : movieRepo_(movieRepo) {}

std::string ContentRecommender::getName() const {
    return "Персональный подбор (по вашим вкусам)";
}

std::vector<models::Recommendation> ContentRecommender::recommend(
    const models::User& user,
    std::size_t count) const {
    if (count == 0) {
        return {};
    }

    TasteProfile profile = analyzer_.analyze(user, movieRepo_);
    const auto allMovies = movieRepo_.getAll();

    std::vector<models::Recommendation> results;
    results.reserve(allMovies.size());

    for (const auto& movie : allMovies) {
        if (user.hasRated(movie.getId())) {
            continue;
        }

        bool hasDislikedGenre = false;
        for (const auto& genre : movie.getGenres()) {
            if (user.isGenreDisliked(genre)) {
                hasDislikedGenre = true;
                break;
            }
        }
        if (hasDislikedGenre) {
            continue;
        }

        double score = 0.0;
        std::vector<std::string> matchedGenres;
        std::vector<std::string> matchedTags;
        bool directorMatched = false;

        for (const auto& genre : movie.getGenres()) {
            double w = findWeight(profile.genreWeights, genre);
            score += w;
            if (w > 0.0) {
                matchedGenres.push_back(genre);
            }
        }

        if (!movie.getDirector().empty()) {
            double w = findWeight(profile.directorWeights, movie.getDirector());
            score += w;
            if (w > 0.0) {
                directorMatched = true;
            }
        }

        for (const auto& tag : movie.getTags()) {
            double w = findWeight(profile.tagWeights, tag);
            score += w;
            if (w > 0.0) {
                matchedTags.push_back(tag);
            }
        }

        score += movie.getRating() * 0.3;

        std::vector<std::string> reasonParts;
        if (!matchedGenres.empty()) {
            reasonParts.push_back("жанры: " + utils::join(matchedGenres, ", "));
        }
        if (directorMatched) {
            reasonParts.push_back("режиссёр: " + movie.getDirector());
        }
        if (!matchedTags.empty()) {
            reasonParts.push_back("теги: " + utils::join(matchedTags, ", "));
        }

        std::string reason = reasonParts.empty()
                                 ? "высокий общий рейтинг"
                                 : utils::join(reasonParts, "; ");

        results.push_back(models::Recommendation{movie, score, std::move(reason)});
    }

    std::sort(results.begin(), results.end(),
              [](const models::Recommendation& a, const models::Recommendation& b) {
                  if (a.score != b.score) {
                      return a.score > b.score;
                  }
                  if (a.movie.getRating() != b.movie.getRating()) {
                      return a.movie.getRating() > b.movie.getRating();
                  }
                  return a.movie.getId() < b.movie.getId();
              });

    if (results.size() > count) {
        results.erase(results.begin() + static_cast<std::ptrdiff_t>(count), results.end());
    }

    return results;
}

} // namespace mr::services