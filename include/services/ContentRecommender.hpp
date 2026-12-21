#pragma once

#include "repositories/IMovieRepository.hpp"
#include "services/IRecommender.hpp"
#include "services/TasteAnalyzer.hpp"

namespace mr::services {

/**
 * @brief Контентная система рекомендаций (по совпадению жанров, режиссёров и тегов).
 */
class ContentRecommender : public IRecommender {
public:
    explicit ContentRecommender(const repositories::IMovieRepository& movieRepo);

    std::string getName() const override;

    std::vector<models::Recommendation> recommend(
        const models::User& user,
        std::size_t count) const override;

private:
    const repositories::IMovieRepository& movieRepo_;
    TasteAnalyzer analyzer_;
};

} // namespace mr::services