//
// Created by pat on 11/22/25.
//

#ifndef NP_LOGGER_STRINGPOOL_H
#define NP_LOGGER_STRINGPOOL_H
#include <mutex>
#include <string>
#include <unordered_set>

///
///@brief Stringpool zum Verwalten von Strings, nur einzigartige Strings werden hinzugefügt
class StringPool {
public:
    StringPool() = default;

    StringPool(const StringPool&) = delete;
    StringPool& operator=(const StringPool&) = delete;

    StringPool(StringPool&&) = delete;
    StringPool& operator=(StringPool&&) = delete;

    ~StringPool() = default;

    ///
    /// @return string mit Pool Infos wie Anzahl an Elementen, etc
    std::string getPoolInformation() const;

    ///
    /// @return alle Strings von m_strings mit Adressen
    std::string getAllKeyValuePairs() const;

    std::string addString(const std::string &value, bool returnHash);

private:
    std::unordered_set<std::string> m_strings;
    std::unordered_set<std::string>::hasher m_hasher {m_strings.hash_function()};
    mutable std::mutex m_mutex;
};


#endif //NP_LOGGER_STRINGPOOL_H
