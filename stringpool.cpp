//
// Created by pat on 11/22/25.
//

#include "stringpool.h"
#include <format>
#include <iostream>

std::string StringPool::getPoolInformation() const {
    return
            std::format(
                "size: {}\n"
                "bucket_count: {}\n"
                "load_factor: {:.2f}\n"
                "max_load_factor: {:.2f}\n",
                m_strings.size(),
                m_strings.bucket_count(),
                m_strings.load_factor(),
                m_strings.max_load_factor()
            );
}

std::string StringPool::getAllKeyValuePairs() const {
    std::string result{};
    result.reserve(m_strings.size() * 32);
    for (const auto &item: m_strings) {
        result += std::format("{} --> {}\n", static_cast<void const*>(item.data()), item);
    }
    return result;
}

const std::string &StringPool::addString(const std::string &value) {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (auto it = m_strings.find(value); it != m_strings.end()) {
        return *it; // existierender String
    }

    auto result = m_strings.insert(value);
    return *(result.first); // neu gespeicherter String
}

// Überladung für temporäre Strings
const std::string &StringPool::addString(std::string &&value) {
    std::lock_guard<std::mutex> lock(m_mutex);

    if (auto it = m_strings.find(value); it != m_strings.end()) {
        return *it; // existierender String
    }
    auto result = m_strings.insert(std::move(value));
    return *(result.first);
}