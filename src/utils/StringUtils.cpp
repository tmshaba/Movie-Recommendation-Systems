#include "utils/StringUtils.hpp"

#include <cctype>
#include <sstream>

namespace mr::utils {

std::vector<std::string> split(const std::string& str, char delimiter, bool keepEmpty) {
    std::vector<std::string> tokens;
    std::size_t start = 0;

    while (true) {
        std::size_t pos = str.find(delimiter, start);
        if (pos == std::string::npos) {
            std::string token = str.substr(start);
            if (keepEmpty || !token.empty()) {
                tokens.push_back(token);
            }
            break;
        }

        std::string token = str.substr(start, pos - start);
        if (keepEmpty || !token.empty()) {
            tokens.push_back(token);
        }
        start = pos + 1;
    }

    return tokens;
}

std::string join(const std::vector<std::string>& items, const std::string& delimiter) {
    std::ostringstream oss;
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (i > 0) {
            oss << delimiter;
        }
        oss << items[i];
    }
    return oss.str();
}

std::string trim(const std::string& str) {
    const std::string whitespace = " \t\r\n";
    std::size_t first = str.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return "";
    }
    std::size_t last = str.find_last_not_of(whitespace);
    return str.substr(first, last - first + 1);
}

std::string toLower(const std::string& str) {
    std::string result;
    result.reserve(str.size());

    for (std::size_t i = 0; i < str.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(str[i]);

        // Латиница (ASCII)
        if (c < 0x80) {
            result.push_back(static_cast<char>(std::tolower(c)));
            continue;
        }

        // Кириллица в UTF-8 (2-байтовые символы, начинающиеся с 0xD0)
        if (c == 0xD0 && i + 1 < str.size()) {
            unsigned char next = static_cast<unsigned char>(str[i + 1]);

            if (next == 0x81) { // 'Ё' -> 'ё'
                result.push_back(static_cast<char>(0xD1));
                result.push_back(static_cast<char>(0x91));
                ++i;
                continue;
            }
            if (next >= 0x90 && next <= 0x9F) { // 'А'..'П' -> 'а'..'п'
                result.push_back(static_cast<char>(0xD0));
                result.push_back(static_cast<char>(next + 0x20));
                ++i;
                continue;
            }
            if (next >= 0xA0 && next <= 0xAF) { // 'Р'..'Я' -> 'р'..'я'
                result.push_back(static_cast<char>(0xD1));
                result.push_back(static_cast<char>(next - 0x20));
                ++i;
                continue;
            }
        }

        result.push_back(static_cast<char>(c));
    }

    return result;
}

bool containsIgnoreCase(const std::string& text, const std::string& query) {
    if (query.empty()) {
        return true;
    }
    return toLower(text).find(toLower(query)) != std::string::npos;
}

} // namespace mr::utils