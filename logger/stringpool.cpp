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
    result += std::format("{:-^40}[END OF LOG]{:-^40}\n{:#^25}\n", "", "", "");
    for (const auto &item: m_strings) {
        result += std::format("Key: {}\nValue: {}\n", m_hasher(item), item);
    }
    return result;
}

const std::string StringPool::addString(const std::string &value, bool returnHash) {
   // std::lock_guard lock(m_mutex);

    auto [it, inserted] = m_strings.insert(value);
    if (returnHash) {
        // immer Hash vom Element im Pool
        return std::format("{}", m_hasher(*it));
    }
    return *it;
}

const std::string StringPool::addString(std::string &&value, bool returnHash) {
    //std::lock_guard lock(m_mutex);

    auto [it, inserted] = m_strings.insert(std::move(value));
    if (returnHash) {
        // immer Hash vom Element im Pool
        return std::format("{}", m_hasher(*it));
    }
    return *it;
}