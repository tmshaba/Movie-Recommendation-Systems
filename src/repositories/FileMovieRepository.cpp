#include "repositories/FileMovieRepository.hpp"
#include "utils/Exceptions.hpp"
#include "utils/StringUtils.hpp"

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
            "Строка " + std::to_string(lineNum) + ": некорректное целое число в поле '" + fieldName + "'");
    }
    return value;
}

double parseDoubleStrict(const std::string& text, const std::string& fieldName, int lineNum) {
    std::istringstream iss(utils::trim(text));
    iss.imbue(std::locale::classic());
    double value = 0.0;
    if (!(iss >> value) || !iss.eof()) {
        throw utils::DataParseException(
            "Строка " + std::to_string(lineNum) + ": некорректное дробное число в поле '" + fieldName + "'");
    }
    return value;
}

std::vector<std::string> parseList(const std::string& text) {
    auto items = utils::split(text, ',', false);
    for (auto& item : items) {
        item = utils::trim(item);
    }
    return items;
}

} // namespace

FileMovieRepository::FileMovieRepository(std::string filePath)
    : filePath_(std::move(filePath)) {
    loadFromFile();
}

void FileMovieRepository::loadFromFile() {
    std::ifstream file(filePath_);
    if (!file.is_open()) {
        throw utils::FileOpenException(filePath_);
    }

    movies_.clear();
    std::string rawLine;
    int lineNum = 0;

    while (std::getline(file, rawLine)) {
        ++lineNum;
        std::string line = utils::trim(rawLine);
        if (line.empty()) {
            continue;
        }

        auto tokens = utils::split(line, '|', true);
        if (tokens.size() != 7) {
            throw utils::DataParseException(
                "Строка " + std::to_string(lineNum) + " в movies.csv: ожидалось 7 полей, получено " +
                std::to_string(tokens.size()));
        }

        // Пропускаем заголовок таблицы "id|title|..."
        if (lineNum == 1 && utils::toLower(utils::trim(tokens[0])) == "id") {
            continue;
        }

        int id = parseIntStrict(tokens[0], "id", lineNum);
        std::string title = utils::trim(tokens[1]);
        int year = parseIntStrict(tokens[2], "year", lineNum);
        std::vector<std::string> genres = parseList(tokens[3]);
        std::string director = utils::trim(tokens[4]);
        std::vector<std::string> tags = parseList(tokens[5]);
        double rating = parseDoubleStrict(tokens[6], "rating", lineNum);

        movies_.emplace_back(id,
                             std::move(title),
                             year,
                             std::move(genres),
                             std::move(director),
                             std::move(tags),
                             rating);
    }
}

std::vector<models::Movie> FileMovieRepository::getAll() const {
    return movies_;
}

std::optional<models::Movie> FileMovieRepository::getById(int id) const {
    for (const auto& movie : movies_) {
        if (movie.getId() == id) {
            return movie;
        }
    }
    return std::nullopt;
}

} // namespace mr::repositories