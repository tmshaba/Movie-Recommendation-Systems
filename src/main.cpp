#include "repositories/FileMovieRepository.hpp"
#include "repositories/FileUserRepository.hpp"
#include "services/CatalogService.hpp"
#include "services/ContentRecommender.hpp"
#include "services/PopularityRecommender.hpp"
#include "ui/ConsoleUI.hpp"
#include "utils/Exceptions.hpp"

#include <iostream>
#include <memory>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    try {
        mr::repositories::FileMovieRepository movieRepo("data/movies.csv");
        mr::repositories::FileUserRepository userRepo("data/users.csv");

        mr::services::CatalogService catalogService(movieRepo);

        std::vector<std::unique_ptr<mr::services::IRecommender>> recommenders;
        recommenders.push_back(std::make_unique<mr::services::ContentRecommender>(movieRepo));
        recommenders.push_back(std::make_unique<mr::services::PopularityRecommender>(movieRepo));

        mr::ui::ConsoleUI ui(catalogService, userRepo, std::move(recommenders));
        ui.run();
    } catch (const mr::utils::AppException& ex) {
        std::cerr << "Ошибка приложения: " << ex.what() << "\n";
        std::cerr << "Подсказка: запускайте программу из корневой папки проекта (где лежит папка data/).\n";
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "Непредвиденная ошибка: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}