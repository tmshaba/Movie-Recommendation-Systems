#pragma once

#include "models/Movie.hpp"

#include <string>

namespace mr::models {

/**
 * @brief Результат рекомендации одного фильма с оценкой релевантности и объяснением.
 */
struct Recommendation {
    Movie movie;         ///< Рекомендуемый фильм
    double score;        ///< Расчётный балл совпадения со вкусом пользователя
    std::string reason;  ///< Пояснение причины рекомендации для пользователя
};

} // namespace mr::models