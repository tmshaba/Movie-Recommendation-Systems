#include "models/User.hpp"
#include "utils/Exceptions.hpp"
#include "utils/StringUtils.hpp"

#include <algorithm>

namespace mr::models {

User::User(int id, std::string username)
    : id_(id), username_(utils::trim(username)) {
    if (id_ <= 0) {
        throw utils::ValidationException("ID пользователя должен быть больше нуля.");
    }
    if (username_.empty()) {
        throw utils::ValidationException("Имя пользователя не может быть пустым.");
    }
}

int User::getId() const {
    return id_;
}

const std::string& User::getUsername() const {
    return username_;
}

const std::vector<std::string>& User::getFavoriteGenres() const {
    return favoriteGenres_;
}

const std::vector<std::string>& User::getDislikedGenres() const {
    return dislikedGenres_;
}

const std::unordered_map<int, int>& User::getRatings() const {
    return ratings_;
}

const std::vector<int>& User::getWatchlist() const {
    return watchlist_;
}

void User::rateMovie(int movieId, int score) {
    if (movieId <= 0) {
        throw utils::ValidationException("ID фильма должен быть больше нуля.");
    }
    if (score < 1 || score > 10) {
        throw utils::ValidationException("Оценка должна быть от 1 до 10.");
    }
    ratings_[movieId] = score;
}

bool User::hasRated(int movieId) const {
    return ratings_.find(movieId) != ratings_.end();
}

std::optional<int> User::getRatingFor(int movieId) const {
    auto it = ratings_.find(movieId);
    if (it == ratings_.end()) {
        return std::nullopt;
    }
    return it->second;
}

void User::addFavoriteGenre(const std::string& genre) {
    std::string clean = utils::trim(genre);
    if (clean.empty() || isGenreFavorite(clean)) {
        return;
    }
    favoriteGenres_.push_back(clean);
}

void User::removeFavoriteGenre(const std::string& genre) {
    std::string target = utils::toLower(utils::trim(genre));
    favoriteGenres_.erase(
        std::remove_if(favoriteGenres_.begin(), favoriteGenres_.end(),
                       [&target](const std::string& item) {
                           return utils::toLower(utils::trim(item)) == target;
                       }),
        favoriteGenres_.end());
}

void User::addDislikedGenre(const std::string& genre) {
    std::string clean = utils::trim(genre);
    if (clean.empty() || isGenreDisliked(clean)) {
        return;
    }
    dislikedGenres_.push_back(clean);
}

void User::removeDislikedGenre(const std::string& genre) {
    std::string target = utils::toLower(utils::trim(genre));
    dislikedGenres_.erase(
        std::remove_if(dislikedGenres_.begin(), dislikedGenres_.end(),
                       [&target](const std::string& item) {
                           return utils::toLower(utils::trim(item)) == target;
                       }),
        dislikedGenres_.end());
}

bool User::isGenreFavorite(const std::string& genre) const {
    std::string target = utils::toLower(utils::trim(genre));
    for (const auto& item : favoriteGenres_) {
        if (utils::toLower(utils::trim(item)) == target) {
            return true;
        }
    }
    return false;
}

bool User::isGenreDisliked(const std::string& genre) const {
    std::string target = utils::toLower(utils::trim(genre));
    for (const auto& item : dislikedGenres_) {
        if (utils::toLower(utils::trim(item)) == target) {
            return true;
        }
    }
    return false;
}

void User::addToWatchlist(int movieId) {
    if (movieId <= 0 || isInWatchlist(movieId)) {
        return;
    }
    watchlist_.push_back(movieId);
}

void User::removeFromWatchlist(int movieId) {
    watchlist_.erase(
        std::remove(watchlist_.begin(), watchlist_.end(), movieId),
        watchlist_.end());
}

bool User::isInWatchlist(int movieId) const {
    return std::find(watchlist_.begin(), watchlist_.end(), movieId) != watchlist_.end();
}

} // namespace mr::models