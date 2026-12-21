#pragma once

#include "models/Movie.hpp"
#include "models/User.hpp"
#include "repositories/IUserRepository.hpp"
#include "services/CatalogService.hpp"
#include "services/IRecommender.hpp"

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace mr::ui {

/**
 * @brief Консольный пользовательский интерфейс (меню и взаимодействие с пользователем).
 */
class ConsoleUI {
public:
    /**
     * @brief Принимает готовые сервисы, хранилище пользователей и список стратегий рекомендаций.
     */
    ConsoleUI(const services::CatalogService& catalogService,
              repositories::IUserRepository& userRepo,
              std::vector<std::unique_ptr<services::IRecommender>> recommenders);

    /**
     * @brief Запускает главный цикл приложения.
     */
    void run();

private:
    void selectOrCreateUser();
    void showMainMenu() const;

    void handleRecommendations() const;
    void handleSearchMovies() const;
    void handleRateMovie();
    void handlePreferences();
    void handleWatchlist();
    void handleSwitchRecommender();
    void handleShowProfile() const;

    int readInt(const std::string& prompt, int minVal, int maxVal) const;
    std::string readLine(const std::string& prompt) const;
    void printMovies(const std::vector<models::Movie>& movies) const;

    const services::CatalogService& catalogService_;
    repositories::IUserRepository& userRepo_;
    std::vector<std::unique_ptr<services::IRecommender>> recommenders_;
    std::size_t activeRecommenderIndex_ = 0;
    std::optional<models::User> currentUser_;
};

} // namespace mr::ui