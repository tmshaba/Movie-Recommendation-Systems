#pragma once

#include "repositories/IMovieRepository.hpp"

#include <string>
#include <vector>

namespace mr::repositories {

/**
 * @brief Реализация хранилища фильмов на основе текстового файла с разделителем '|'.
 */
class FileMovieRepository : public IMovieRepository {
public:
    /**
     * @brief Открывает файл и сразу загружает все фильмы в память.
     * @throws mr::utils::FileOpenException Если файл не найден.
     * @throws mr::utils::DataParseException Если строка в файле повреждена.
     */
    explicit FileMovieRepository(std::string filePath);

    std::vector<models::Movie> getAll() const override;
    std::optional<models::Movie> getById(int id) const override;

private:
    void loadFromFile();

    std::string filePath_;
    std::vector<models::Movie> movies_;
};

} // namespace mr::repositories