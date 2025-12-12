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

    /// doppelte strings werden nicht hinzugefügt.
    /// Wenn ein bereits vorhandener String als value genommen wird,
    /// wird der schon vorhandene Stringadresse return
    /// @param value hinzuzufügender String
    /// @return referenz auf auf String im unordered_set
    const std::string &addString(const std::string &value);
    const std::string &addString(std::string &&value);

    const std::string addString(const std::string &value, bool returnHash);

    const std::string addString(std::string &&value, bool returnHash);

private:
    std::unordered_set<std::string> m_strings;
    std::unordered_set<std::string>::hasher m_hasher {m_strings.hash_function()};
    std::mutex m_mutex;
};


#endif //NP_LOGGER_STRINGPOOL_H
