#undef NDEBUG
#include <cassert>
#include <iostream>

#include "models/Movie.hpp"
#include "models/User.hpp"
#include "utils/Exceptions.hpp"
#include "utils/StringUtils.hpp"

using namespace mr;

void testStringUtils() {
    // Проверка split с пустыми токенами и без них
    auto tokensKeep = utils::split("4|Гость|Комедия|||", '|', true);
    assert(tokensKeep.size() == 6);
    assert(tokensKeep[0] == "4");
    assert(tokensKeep[1] == "Гость");
    assert(tokensKeep[5].empty());

    auto tokensSkip = utils::split("a,,b,", ',', false);
    assert(tokensSkip.size() == 2);

    // Проверка trim с Windows переносом строки \r\n
    assert(utils::trim("  Интерстеллар \r\n") == "Интерстеллар");

    // Проверка русского регистра (UTF-8)
    assert(utils::toLower("ИНТЕРСТЕЛЛАР") == "интерстеллар");
    assert(utils::toLower("ЁЖИК") == "ёжик");
    assert(utils::containsIgnoreCase("Бегущий по лезвию", "ЛЕЗВИЮ"));
}

void testMovieValidationAndHelpers() {
    models::Movie movie(1, "Интерстеллар", 2014,
                        {"Фантастика", "Драма"}, "Кристофер Нолан",
                        {"космос", "время"}, 8.7);

    assert(movie.getId() == 1);
    assert(movie.hasGenre("фантастика"));
    assert(!movie.hasGenre("Ужасы"));
    assert(movie.hasTag("КОСМОС"));

    bool threw = false;
    try {
        models::Movie bad(0, "Тест", 2020, {}, "Реж", {}, 5.0);
    } catch (const utils::ValidationException&) {
        threw = true;
    }
    assert(threw);

    threw = false;
    try {
        models::Movie badRating(1, "Тест", 2020, {}, "Реж", {}, 11.0);
    } catch (const utils::ValidationException&) {
        threw = true;
    }
    assert(threw);
}

void testUserModel() {
    models::User user(1, "Алексей");
    assert(!user.hasRated(1));
    assert(!user.getRatingFor(1).has_value());

    user.rateMovie(1, 9);
    assert(user.hasRated(1));
    assert(user.getRatingFor(1).value() == 9);

    // Некорректная оценка должна бросать исключение
    bool threw = false;
    try {
        user.rateMovie(2, 15);
    } catch (const utils::ValidationException&) {
        threw = true;
    }
    assert(threw);

    // Дубликаты жанров не добавляются
    user.addFavoriteGenre("Фантастика");
    user.addFavoriteGenre("фантастика");
    assert(user.getFavoriteGenres().size() == 1);
    assert(user.isGenreFavorite("ФАНТАСТИКА"));

    user.addDislikedGenre("Ужасы");
    assert(user.isGenreDisliked("ужасы"));
    user.removeDislikedGenre("УЖАСЫ");
    assert(!user.isGenreDisliked("Ужасы"));

    user.addToWatchlist(5);
    user.addToWatchlist(5);
    assert(user.getWatchlist().size() == 1);
    user.removeFromWatchlist(5);
    assert(user.getWatchlist().empty());
}

int main() {
    testStringUtils();
    testMovieValidationAndHelpers();
    testUserModel();
    std::cout << "[OK] test_models passed!\n";
    return 0;
}