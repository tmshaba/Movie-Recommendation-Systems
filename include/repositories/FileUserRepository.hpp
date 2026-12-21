#pragma once

#include "repositories/IUserRepository.hpp"

#include <string>
#include <vector>

namespace mr::repositories {

/**
 * @brief Реализация хранилища пользователей на основе файла data/users.csv.
 */
class FileUserRepository : public IUserRepository {
public:
    explicit FileUserRepository(std::string filePath);

    std::vector<models::User> getAll() const override;
    std::optional<models::User> getById(int id) const override;
    void add(const models::User& user) override;
    void update(const models::User& user) override;
    void saveAll() const override;

private:
    void loadFromFile();

    std::string filePath_;
    std::vector<models::User> users_;
};

} // namespace mr::repositories