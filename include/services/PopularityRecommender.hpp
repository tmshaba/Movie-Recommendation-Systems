#pragma once

#include "repositories/IMovieRepository.hpp"
#include "services/IRecommender.hpp"

namespace mr::services {

/**
 * @brief Простая стратегия рекомендаций на основе общего рейтинга фильмов.
 */
class PopularityRecommender : public IRecommender {
public:
    explicit PopularityRecommender(const repositories::IMovieRepository& movieRepo);

    std::string getName() const override;

    std::vector<models::Recommendation> recommend(
        const models::User& user,
        std::size_t count) const override;

private:
    const repositories::IMovieRepository& movieRepo_;
};

} // namespace mr::services