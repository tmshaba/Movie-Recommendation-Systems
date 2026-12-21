#include "services/PopularityRecommender.hpp"

#include <algorithm>
#include <iomanip>
#include <sstream>

namespace mr::services {

PopularityRecommender::PopularityRecommender(const repositories::IMovieRepository& movieRepo)
    : movieRepo_(movieRepo) {}

std::string PopularityRecommender::getName() const {
    return "Популярные фильмы (по общему рейтингу)";
}

std::vector<models::Recommendation> PopularityRecommender::recommend(
    const models::User& user,
    std::size_t count) const {
    if (count == 0) {
        return {};
    }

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

        std::ostringstream oss;
        oss << "высокий рейтинг в каталоге (" << std::fixed << std::setprecision(1)
            << movie.getRating() << ")";

        results.push_back(models::Recommendation{movie, movie.getRating(), oss.str()});
    }

    std::sort(results.begin(), results.end(),
              [](const models::Recommendation& a, const models::Recommendation& b) {
                  if (a.score != b.score) {
                      return a.score > b.score;
                  }
                  return a.movie.getId() < b.movie.getId();
              });

    if (results.size() > count) {
        results.erase(results.begin() + static_cast<std::ptrdiff_t>(count), results.end());
    }   
    
    return results;
}

} // namespace mr::services