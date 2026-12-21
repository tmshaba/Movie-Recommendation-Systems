#pragma once

#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

namespace mr::models {

/**
 * @brief Модель профиля пользователя и его предпочтений.
 */
class User {
public:
    /**
     * @brief Создаёт пользователя с базовыми данными.
     * @throws mr::utils::ValidationException Если id <= 0 или имя пустое.
     */
    User(int id, std::string username);

    int getId() const;
    const std::string& getUsername() const;
    const std::vector<std::string>& getFavoriteGenres() const;
    const std::vector<std::string>& getDislikedGenres() const;
    const std::unordered_map<int, int>& getRatings() const;
    const std::vector<int>& getWatchlist() const;

    /**
     * @brief Ставит или обновляет оценку фильму (от 1 до 10).
     * @throws mr::utils::ValidationException Если оценка вне диапазона [1, 10].
     */
    void rateMovie(int movieId, int score);

    /**
     * @brief Проверяет, оценивал ли пользователь данный фильм.
     */
    bool hasRated(int movieId) const;

    /**
     * @brief Возвращает оценку пользователя для фильма, если она есть.
     */
    std::optional<int> getRatingFor(int movieId) const;

    /**
     * @brief Добавляет жанр в список любимых (без дубликатов).
     */
    void addFavoriteGenre(const std::string& genre);

    /**
     * @brief Удаляет жанр из списка любимых.
     */
    void removeFavoriteGenre(const std::string& genre);

    /**
     * @brief Добавляет жанр в список игнорируемых (чёрный список).
     */
    void addDislikedGenre(const std::string& genre);

    /**
     * @brief Удаляет жанр из списка игнорируемых.
     */
    void removeDislikedGenre(const std::string& genre);

    bool isGenreFavorite(const std::string& genre) const;
    bool isGenreDisliked(const std::string& genre) const;

    /**
     * @brief Добавляет фильм в список «посмотреть позже» (без дубликатов).
     */
    void addToWatchlist(int movieId);

    /**
     * @brief Удаляет фильм из списка «посмотреть позже».
     */
    void removeFromWatchlist(int movieId);

    bool isInWatchlist(int movieId) const;

private:
    int id_;
    std::string username_;
    std::vector<std::string> favoriteGenres_;
    std::vector<std::string> dislikedGenres_;
    std::unordered_map<int, int> ratings_; ///< Ключ: ID фильма, значение: оценка (1..10)
    std::vector<int> watchlist_;
};

} // namespace mr::models