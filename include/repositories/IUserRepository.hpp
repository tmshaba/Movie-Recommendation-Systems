#pragma once

#include "models/User.hpp"

#include <optional>
#include <vector>

namespace mr::repositories {

/**
 * @brief Абстрактный интерфейс хранилища пользователей.
 */
class IUserRepository {
public:
    virtual ~IUserRepository() = default;

    virtual std::vector<models::User> getAll() const = 0;
    virtual std::optional<models::User> getById(int id) const = 0;

    /**
     * @brief Добавляет нового пользователя в хранилище.
     */
    virtual void add(const models::User& user) = 0;

    /**
     * @brief Обновляет данные существующего пользователя (по его ID).
     * @throws mr::utils::EntityNotFoundException Если пользователь с таким ID не найден.
     */
    virtual void update(const models::User& user) = 0;

    /**
     * @brief Сохраняет текущее состояние всех пользователей на диск.
     */
    virtual void saveAll() const = 0;
};

} // namespace mr::repositories