#pragma once

#include <stdexcept>
#include <string>

namespace exept {

class DungeonExcept : public std::runtime_error {
public:
    explicit DungeonExcept(const std::string& message)
        : std::runtime_error(message) {}
};

} // namespace exept
