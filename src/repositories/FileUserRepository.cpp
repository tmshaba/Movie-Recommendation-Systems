#include "repositories/FileUserRepository.hpp"
#include "utils/Exceptions.hpp"
#include "utils/StringUtils.hpp"

#include <algorithm>
#include <fstream>
#include <locale>
#include <sstream>
#include <utility>

namespace mr::repositories {

namespace {

int parseIntStrict(const std::string& text, const std::string& fieldName, int lineNum) {
    std::istringstream iss(utils::trim(text));
    iss.imbue(std::locale::classic());
    int value = 0;
    if (!(iss >> value) || !iss.eof()) {
        throw utils::DataParseException(
            "Строка " + std::to_string(lineNum) + ": некорректное число в поле '" + fieldName + "'");
    }
    return value;
}

} // namespace

FileUserRepository::FileUserRepository(std::string filePath)
    : filePath_(std::move(filePath)) {
    loadFromFile();
}

void FileUserRepository::loadFromFile() {
    std::ifstream file(filePath_);
    if (!file.is_open()) {
        throw utils::FileOpenException(filePath_);
    }

    users_.clear();
    std::string rawLine;
    int lineNum = 0;

    while (std::getline(file, rawLine)) {
        ++lineNum;
        std::string line = utils::trim(rawLine);
        if (line.empty()) {
            continue;
        }

        auto tokens = utils::split(line, '|', true);
        if (tokens.size() != 6) {
            throw utils::DataParseException(
                "Строка " + std::to_string(lineNum) + " в users.csv: ожидалось 6 полей, получено " +
                std::to_string(tokens.size()));
        }

        // Пропускаем заголовок "id|username|..."
        if (lineNum == 1 && utils::toLower(utils::trim(tokens[0])) == "id") {
            continue;
        }

        int id = parseIntStrict(tokens[0], "id", lineNum);
        std::string username = utils::trim(tokens[1]);
        models::User user(id, std::move(username));

        // Любимые жанры
        for (const auto& genre : utils::split(tokens[2], ',', false)) {
            user.addFavoriteGenre(genre);
        }

        // Игнорируемые жанры
        for (const auto& genre : utils::split(tokens[3], ',', false)) {
            user.addDislikedGenre(genre);
        }

        // Оценки формата "idФильма:оценка;idФильма:оценка"
        for (const auto& entry : utils::split(tokens[4], ';', false)) {
            auto pair = utils::split(entry, ':', false);
            if (pair.size() != 2) {
                throw utils::DataParseException(
                    "Строка " + std::to_string(lineNum) + ": некорректный формат оценки '" + entry + "'");
            }
            int movieId = parseIntStrict(pair[0], "ratings.movieId", lineNum);
            int score = parseIntStrict(pair[1], "ratings.score", lineNum);
            user.rateMovie(movieId, score);
        }

        // Список «посмотреть позже»
        for (const auto& movieIdStr : utils::split(tokens[5], ',', false)) {
            int movieId = parseIntStrict(movieIdStr, "watchlist", lineNum);
            user.addToWatchlist(movieId);
        }

        users_.push_back(std::move(user));
    }
}

std::vector<models::User> FileUserRepository::getAll() const {
    return users_;
}

std::optional<models::User> FileUserRepository::getById(int id) const {
    for (const auto& user : users_) {
        if (user.getId() == id) {
            return user;
        }
    }
    return std::nullopt;
}

void FileUserRepository::add(const models::User& user) {
    if (getById(user.getId()).has_value()) {
        throw utils::ValidationException(
            "Пользователь с ID " + std::to_string(user.getId()) + " уже существует.");
    }
    users_.push_back(user);
}

void FileUserRepository::update(const models::User& user) {
    for (auto& existing : users_) {
        if (existing.getId() == user.getId()) {
            existing = user;
            return;
        }
    }
    throw utils::EntityNotFoundException(
        "Пользователь с ID " + std::to_string(user.getId()) + " не найден.");
}

void FileUserRepository::saveAll() const {
    std::ofstream file(filePath_, std::ios::trunc);
    if (!file.is_open()) {
        throw utils::FileOpenException(filePath_);
    }

    file << "id|username|favorite_genres|disliked_genres|ratings|watchlist\n";

    for (const auto& user : users_) {
        // Сортируем оценки по ID фильма для аккуратного и предсказуемого вывода
        std::vector<std::pair<int, int>> sortedRatings(
            user.getRatings().begin(), user.getRatings().end());
        std::sort(sortedRatings.begin(), sortedRatings.end(),
                  [](const auto& a, const auto& b) { return a.first < b.first; });

        std::vector<std::string> ratingStrings;
        ratingStrings.reserve(sortedRatings.size());
        for (const auto& [movieId, score] : sortedRatings) {
            ratingStrings.push_back(std::to_string(movieId) + ":" + std::to_string(score));
        }

        std::vector<std::string> watchlistStrings;
        watchlistStrings.reserve(user.getWatchlist().size());
        for (int movieId : user.getWatchlist()) {
            watchlistStrings.push_back(std::to_string(movieId));
        }

        file << user.getId() << "|"
             << user.getUsername() << "|"
             << utils::join(user.getFavoriteGenres(), ",") << "|"
             << utils::join(user.getDislikedGenres(), ",") << "|"
             << utils::join(ratingStrings, ";") << "|"
             << utils::join(watchlistStrings, ",") << "\n";
    }
}

} // namespace mr::repositories