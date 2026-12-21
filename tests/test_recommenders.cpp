#undef NDEBUG
#include <cassert>
#include <iostream>
#include <memory>
#include <vector>

#include "repositories/IMovieRepository.hpp"
#include "services/ContentRecommender.hpp"
#include "services/PopularityRecommender.hpp"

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
        models::Movie(2, "Начало", 2010, {"Фантастика", "Триллер"}, "Кристофер Нолан", {"сны"}, 8.8),
        models::Movie(3, "Оно", 2017, {"Ужасы"}, "Андрес Мускетти", {"страх"}, 7.3),
        models::Movie(4, "Мальчишник", 2009, {"Комедия"}, "Тодд Филлипс", {"юмор"}, 7.7),
        models::Movie(5, "Шоушенк", 1994, {"Драма"}, "Фрэнк Дарабонт", {"надежда"}, 9.3)
    });

    models::User user(1, "Алексей");
    user.rateMovie(1, 10);            // Уже смотрел (не должен предлагаться)
    user.addDislikedGenre("Ужасы");   // В чёрном списке (ID 3 не должен предлагаться)

    // Тестируем полиморфный вызов через интерфейс IRecommender
    std::unique_ptr<services::IRecommender> contentRec =
        std::make_unique<services::ContentRecommender>(repo);

    auto recs = contentRec->recommend(user, 2);
    assert(recs.size() == 2);

    // Фильм 1 (уже оценён) и фильм 3 (ужасы) не должны попасть в выдачу
    for (const auto& r : recs) {
        assert(r.movie.getId() != 1);
        assert(r.movie.getId() != 3);
        assert(!r.reason.empty());
    }

    // Первым должен быть "Начало" (Фантастика + Кристофер Нолан)
    assert(recs[0].movie.getId() == 2);

    // Тестируем PopularityRecommender через тот же интерфейс
    std::unique_ptr<services::IRecommender> popRec =
        std::make_unique<services::PopularityRecommender>(repo);

    auto popRecs = popRec->recommend(user, 2);
    assert(popRecs.size() == 2);
    // Самый рейтинговый непросмотренный и не-ужасы — "Шоушенк" (9.3)
    assert(popRecs[0].movie.getId() == 5);

    std::cout << "[OK] test_recommenders passed!\n";
    return 0;
}