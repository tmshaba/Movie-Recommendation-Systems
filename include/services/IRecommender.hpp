#pragma once

#include "models/Recommendation.hpp"
#include "models/User.hpp"

#include <cstddef>
#include <string>
#include <vector>

namespace mr::services {

/**
 * @brief Базовый интерфейс стратегии рекомендаций (паттерн «Стратегия»).
 */
class IRecommender {
public:
    virtual ~IRecommender() = default;

    /**
     * @brief Возвращает человекочитаемое название алгоритма для отображения в меню.
     */
    virtual std::string getName() const = 0;

    /**
     * @brief Подбирает до count лучших непросмотренных фильмов для пользователя.
     */
    virtual std::vector<models::Recommendation> recommend(
        const models::User& user,
        std::size_t count) const = 0;
};

} // namespace mr::services