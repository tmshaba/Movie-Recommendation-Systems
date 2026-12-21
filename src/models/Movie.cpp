#include "models/Movie.hpp"
#include "utils/Exceptions.hpp"
#include "utils/StringUtils.hpp"

#include <iomanip>
#include <sstream>
#include <utility>

namespace mr::models {

Movie::Movie(int id,
             std::string title,
             int year,
             std::vector<std::string> genres,
             std::string director,
             std::vector<std::string> tags,
             double rating)
    : id_(id),
      title_(utils::trim(title)),
      year_(year),
      genres_(std::move(genres)),
      director_(utils::trim(director)),
      tags_(std::move(tags)),
      rating_(rating) {
    if (id_ <= 0) {
        throw utils::ValidationException("ID фильма должен быть больше нуля.");
    }
    if (title_.empty()) {
        throw utils::ValidationException("Название фильма не может быть пустым.");
    }
    if (year_ < 1888 || year_ > 2100) {
        throw utils::ValidationException("Некорректный год выхода фильма: " + std::to_string(year_));
    }
    if (rating_ < 0.0 || rating_ > 10.0) {
        throw utils::ValidationException("Рейтинг фильма должен быть в диапазоне [0, 10].");
    }
}

int Movie::getId() const {
    return id_;
}

const std::string& Movie::getTitle() const {
    return title_;
}

int Movie::getYear() const {
    return year_;
}

const std::vector<std::string>& Movie::getGenres() const {
    return genres_;
}

const std::string& Movie::getDirector() const {
    return director_;
}

const std::vector<std::string>& Movie::getTags() const {
    return tags_;
}

double Movie::getRating() const {
    return rating_;
}

bool Movie::hasGenre(const std::string& genre) const {
    const std::string target = utils::toLower(utils::trim(genre));
    for (const auto& g : genres_) {
        if (utils::toLower(utils::trim(g)) == target) {
            return true;
        }
    }
    return false;
}

bool Movie::hasTag(const std::string& tag) const {
    const std::string target = utils::toLower(utils::trim(tag));
    for (const auto& t : tags_) {
        if (utils::toLower(utils::trim(t)) == target) {
            return true;
        }
    }
    return false;
}

std::string Movie::toString() const {
    std::ostringstream oss;
    oss << "[" << id_ << "] " << title_ << " (" << year_ << ")"
        << " | Реж.: " << (director_.empty() ? "Не указан" : director_)
        << " | Жанры: " << utils::join(genres_, ", ")
        << " | Рейтинг: " << std::fixed << std::setprecision(1) << rating_;
    return oss.str();
}

} // namespace mr::models