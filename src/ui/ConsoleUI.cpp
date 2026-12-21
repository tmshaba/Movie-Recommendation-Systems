#include "ui/ConsoleUI.hpp"
#include "utils/Exceptions.hpp"
#include "utils/StringUtils.hpp"

#include <iomanip>
#include <iostream>
#include <sstream>
#include <utility>

namespace mr::ui {

ConsoleUI::ConsoleUI(const services::CatalogService& catalogService,
                     repositories::IUserRepository& userRepo,
                     std::vector<std::unique_ptr<services::IRecommender>> recommenders)
    : catalogService_(catalogService),
      userRepo_(userRepo),
      recommenders_(std::move(recommenders)) {
    if (recommenders_.empty()) {
        throw utils::ValidationException("Список алгоритмов рекомендаций не может быть пустым.");
    }
}

void ConsoleUI::run() {
    std::cout << "==============================================\n";
    std::cout << "   Система рекомендации фильмов (MovieRec)    \n";
    std::cout << "==============================================\n";

    selectOrCreateUser();
    if (!currentUser_.has_value()) {
        return;
    }

    bool running = true;
    while (running) {
        showMainMenu();
        int choice = readInt("Выберите пункт меню: ", 0, 8);

        switch (choice) {
            case 1:
                handleRecommendations();
                break;
            case 2:
                handleSearchMovies();
                break;
            case 3:
                handleRateMovie();
                break;
            case 4:
                handlePreferences();
                break;
            case 5:
                handleWatchlist();
                break;
            case 6:
                handleSwitchRecommender();
                break;
            case 7:
                handleShowProfile();
                break;
            case 8:
                selectOrCreateUser();
                if (!currentUser_.has_value()) {
                    running = false;
                }
                break;
            case 0:
                running = false;
                std::cout << "До встречи!\n";
                break;
            default:
                break;
        }
    }
}

void ConsoleUI::selectOrCreateUser() {
    const auto users = userRepo_.getAll();
    std::cout << "\n--- Выбор профиля ---\n";
    for (std::size_t i = 0; i < users.size(); ++i) {
        std::cout << (i + 1) << ". " << users[i].getUsername()
                  << " (оценок: " << users[i].getRatings().size() << ")\n";
    }
    std::cout << "0. Создать нового пользователя\n";

    int choice = readInt("Ваш выбор: ", 0, static_cast<int>(users.size()));

    if (choice == 0) {
        std::string name;
        while (true) {
            name = utils::trim(readLine("Введите имя нового пользователя: "));
            if (!name.empty()) {
                break;
            }
            std::cout << "Имя не может быть пустым.\n";
        }

        int maxId = 0;
        for (const auto& u : users) {
            if (u.getId() > maxId) {
                maxId = u.getId();
            }
        }

        models::User newUser(maxId + 1, name);

        std::string genresInput = readLine("Введите любимые жанры через запятую (или Enter, чтобы пропустить): ");
        for (const auto& g : utils::split(genresInput, ',', false)) {
            newUser.addFavoriteGenre(g);
        }

        userRepo_.add(newUser);
        userRepo_.saveAll();
        currentUser_ = newUser;
        std::cout << "Профиль '" << currentUser_->getUsername() << "' создан и сохранён!\n";
    } else {
        currentUser_ = users[static_cast<std::size_t>(choice - 1)];
        std::cout << "Добро пожаловать, " << currentUser_->getUsername() << "!\n";
    }
}

void ConsoleUI::showMainMenu() const {
    std::cout << "\n----------------------------------------------\n";
    std::cout << "Пользователь: " << currentUser_->getUsername() << "\n";
    std::cout << "Алгоритм:     " << recommenders_[activeRecommenderIndex_]->getName() << "\n";
    std::cout << "----------------------------------------------\n";
    std::cout << "1. Показать рекомендации\n";
    std::cout << "2. Каталог и поиск фильмов\n";
    std::cout << "3. Оценить фильм\n";
    std::cout << "4. Настроить любимые / игнорируемые жанры\n";
    std::cout << "5. Список «Посмотреть позже»\n";
    std::cout << "6. Сменить алгоритм рекомендаций\n";
    std::cout << "7. Мой профиль и оценки\n";
    std::cout << "8. Сменить пользователя\n";
    std::cout << "0. Выход\n";
}

void ConsoleUI::handleRecommendations() const {
    int count = readInt("Сколько фильмов порекомендовать (1..20)? ", 1, 20);
    const auto recs = recommenders_[activeRecommenderIndex_]->recommend(
        *currentUser_, static_cast<std::size_t>(count));

    if (recs.empty()) {
        std::cout << "\nПодходящих непросмотренных фильмов не найдено.\n";
        return;
    }

    std::cout << "\n=== Рекомендации для вас ===\n";
    for (std::size_t i = 0; i < recs.size(); ++i) {
        std::cout << (i + 1) << ". " << recs[i].movie.toString() << "\n"
                  << "   Балл совпадения: " << std::fixed << std::setprecision(2) << recs[i].score
                  << " | Причина: " << recs[i].reason << "\n";
    }
}

void ConsoleUI::handleSearchMovies() const {
    std::cout << "\n--- Каталог фильмов ---\n";
    std::cout << "1. Показать все фильмы\n";
    std::cout << "2. Поиск по названию\n";
    std::cout << "3. Поиск по режиссёру\n";
    std::cout << "4. Фильтр по жанру\n";
    std::cout << "0. Назад\n";

    int choice = readInt("Выбор: ", 0, 4);
    if (choice == 0) {
        return;
    }

    std::vector<models::Movie> found;
    if (choice == 1) {
        found = catalogService_.getAllMovies();
    } else if (choice == 2) {
        std::string query = readLine("Введите часть названия: ");
        found = catalogService_.searchByTitle(query);
    } else if (choice == 3) {
        std::string query = readLine("Введите имя режиссёра: ");
        found = catalogService_.searchByDirector(query);
    } else if (choice == 4) {
        std::string genre = readLine("Введите жанр: ");
        found = catalogService_.filterByGenre(genre);
    }

    printMovies(found);
}

void ConsoleUI::handleRateMovie() {
    int movieId = readInt("Введите ID фильма для оценки (0 - отмена): ", 0, 100000);
    if (movieId == 0) {
        return;
    }

    auto movieOpt = catalogService_.getMovieById(movieId);
    if (!movieOpt.has_value()) {
        std::cout << "Фильм с ID " << movieId << " не найден в каталоге.\n";
        return;
    }

    std::cout << "Выбран фильм: " << movieOpt->toString() << "\n";
    int score = readInt("Ваша оценка (1..10): ", 1, 10);

    currentUser_->rateMovie(movieId, score);
    userRepo_.update(*currentUser_);
    userRepo_.saveAll();
    std::cout << "Оценка " << score << "/10 сохранена!\n";
}

void ConsoleUI::handlePreferences() {
    std::cout << "\n--- Настройка жанров ---\n";
    std::cout << "1. Добавить любимый жанр\n";
    std::cout << "2. Удалить любимый жанр\n";
    std::cout << "3. Добавить игнорируемый жанр (не предлагать)\n";
    std::cout << "4. Удалить игнорируемый жанр\n";
    std::cout << "0. Назад\n";

    int choice = readInt("Выбор: ", 0, 4);
    if (choice == 0) {
        return;
    }

    std::string genre = utils::trim(readLine("Введите название жанра: "));
    if (genre.empty()) {
        std::cout << "Жанр не может быть пустым.\n";
        return;
    }

    if (choice == 1) {
        currentUser_->addFavoriteGenre(genre);
    } else if (choice == 2) {
        currentUser_->removeFavoriteGenre(genre);
    } else if (choice == 3) {
        currentUser_->addDislikedGenre(genre);
    } else if (choice == 4) {
        currentUser_->removeDislikedGenre(genre);
    }

    userRepo_.update(*currentUser_);
    userRepo_.saveAll();
    std::cout << "Настройки обновлены и сохранены.\n";
}

void ConsoleUI::handleWatchlist() {
    std::cout << "\n--- Список «Посмотреть позже» ---\n";
    const auto& list = currentUser_->getWatchlist();
    if (list.empty()) {
        std::cout << "(список пуст)\n";
    } else {
        for (int id : list) {
            auto movieOpt = catalogService_.getMovieById(id);
            if (movieOpt.has_value()) {
                std::cout << " * " << movieOpt->toString() << "\n";
            }
        }
    }

    std::cout << "\n1. Добавить фильм в список\n";
    std::cout << "2. Удалить фильм из списка\n";
    std::cout << "0. Назад\n";

    int choice = readInt("Выбор: ", 0, 2);
    if (choice == 0) {
        return;
    }

    int movieId = readInt("Введите ID фильма: ", 1, 100000);
    if (choice == 1) {
        if (!catalogService_.getMovieById(movieId).has_value()) {
            std::cout << "Фильм с таким ID не найден.\n";
            return;
        }
        currentUser_->addToWatchlist(movieId);
    } else {
        currentUser_->removeFromWatchlist(movieId);
    }

    userRepo_.update(*currentUser_);
    userRepo_.saveAll();
    std::cout << "Список обновлён и сохранён.\n";
}

void ConsoleUI::handleSwitchRecommender() {
    std::cout << "\n--- Выбор алгоритма рекомендаций ---\n";
    for (std::size_t i = 0; i < recommenders_.size(); ++i) {
        std::cout << (i + 1) << ". " << recommenders_[i]->getName()
                  << (i == activeRecommenderIndex_ ? " [АКТИВЕН]" : "") << "\n";
    }

    int choice = readInt("Выберите алгоритм: ", 1, static_cast<int>(recommenders_.size()));
    activeRecommenderIndex_ = static_cast<std::size_t>(choice - 1);
    std::cout << "Переключено на: " << recommenders_[activeRecommenderIndex_]->getName() << "\n";
}

void ConsoleUI::handleShowProfile() const {
    std::cout << "\n=== Профиль: " << currentUser_->getUsername() << " ===\n";
    std::cout << "Любимые жанры:     "
              << (currentUser_->getFavoriteGenres().empty()
                      ? "не указаны"
                      : utils::join(currentUser_->getFavoriteGenres(), ", "))
              << "\n";
    std::cout << "Игнорируемые:      "
              << (currentUser_->getDislikedGenres().empty()
                      ? "нет"
                      : utils::join(currentUser_->getDislikedGenres(), ", "))
              << "\n";

    std::cout << "Оценённые фильмы (" << currentUser_->getRatings().size() << "):\n";
    for (const auto& [movieId, score] : currentUser_->getRatings()) {
        auto movieOpt = catalogService_.getMovieById(movieId);
        std::string title = movieOpt.has_value() ? movieOpt->getTitle() : ("ID " + std::to_string(movieId));
        std::cout << " * [" << movieId << "] " << title << " — " << score << "/10\n";
    }
}

int ConsoleUI::readInt(const std::string& prompt, int minVal, int maxVal) const {
    while (true) {
        std::string line = utils::trim(readLine(prompt));
        if (std::cin.eof()) {
            return minVal;
        }

        std::istringstream iss(line);
        int value = 0;
        if ((iss >> value) && iss.eof() && value >= minVal && value <= maxVal) {
            return value;
        }
        std::cout << "Пожалуйста, введите целое число от " << minVal << " до " << maxVal << ".\n";
    }
}

std::string ConsoleUI::readLine(const std::string& prompt) const {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return "";
    }
    return line;
}

void ConsoleUI::printMovies(const std::vector<models::Movie>& movies) const {
    if (movies.empty()) {
        std::cout << "Фильмы не найдены.\n";
        return;
    }
    std::cout << "\nНайдено фильмов: " << movies.size() << "\n";
    for (const auto& movie : movies) {
        std::cout << " * " << movie.toString() << "\n";
    }
}

} // namespace mr::ui