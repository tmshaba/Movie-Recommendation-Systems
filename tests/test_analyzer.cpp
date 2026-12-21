#undef NDEBUG
#include <cassert>
#include <iostream>
#include <vector>

#include "repositories/IMovieRepository.hpp"
#include "services/TasteAnalyzer.hpp"

using namespace mr;

class MockMovieRepository : public repositories::IMovieRepository {
public:
    explicit MockMovieRepository(std::vector<models::Movie> movies)
        : movies_(std::move(movies)) {}

    std::vector<models::Movie> getAll() const override {
        return movies_;
    }

    std::optional<models::Movie> getById(int id) const override {
        for (const auto& m : movies_) {
            if (m.getId() == id) {
                return m;
            }
        }
        return std::nullopt;
    }

private:
    std::vector<models::Movie> movies_;
};

int main() {
    MockMovieRepository repo({
        models::Movie(1, "Интерстеллар", 2014, {"Фантастика", "Драма"}, "Кристофер Нолан", {"космос"}, 8.7),
        models::Movie(2, "Сияние", 1980, {"Ужасы"}, "Стэнли Кубрик", {"отель"}, 8.4)
    });

    models::User user(1, "Тест");
    user.rateMovie(1, 10); // Очень понравилась фантастика Нолана (+4 жанрам, +3.2 реж, +2 тегу)
    user.rateMovie(2, 2);  // Не понравились ужасы (-3 жанру)
    user.addFavoriteGenre("Фантастика"); // Доп. бонус +3.0

    services::TasteAnalyzer analyzer;
    services::TasteProfile profile = analyzer.analyze(user, repo);

    assert(profile.genreWeights["фантастика"] > 6.0);
    assert(profile.genreWeights["ужасы"] < 0.0);
    assert(profile.directorWeights["кристофер нолан"] > 0.0);
    assert(profile.tagWeights["космос"] > 0.0);

    std::cout << "[OK] test_analyzer passed!\n";
    return 0;
}