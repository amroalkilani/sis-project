#ifndef SIS_VALIDATOR_HPP
#define SIS_VALIDATOR_HPP

#include <cctype>
#include <cstdlib>
#include <stdexcept>
#include <string>

namespace Validator {

inline std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

inline bool is_valid_id(const std::string& id) {
    if (id.empty() || id.size() > 20) {
        return false;
    }
    for (char c : id) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-' && c != '_') {
            return false;
        }
    }
    return true;
}

inline bool is_valid_name_part(const std::string& part) {
    if (part.empty() || part.size() > 60) {
        return false;
    }
    for (char c : part) {
        if (!std::isalpha(static_cast<unsigned char>(c)) && c != ' ' && c != '-' && c != '\'') {
            return false;
        }
    }
    return true;
}

inline bool is_valid_dept(const std::string& dept) {
    return !dept.empty() && dept.size() <= 80;
}

inline bool is_valid_email(const std::string& email) {
    if (email.empty() || email.size() > 120) {
        return false;
    }
    size_t at_pos = email.find('@');
    if (at_pos == std::string::npos || at_pos == 0 || at_pos != email.rfind('@')) {
        return false;
    }
    std::string local = email.substr(0, at_pos);
    std::string domain = email.substr(at_pos + 1);
    size_t dot_pos = domain.find('.');
    if (dot_pos == std::string::npos || dot_pos == 0 || dot_pos == domain.size() - 1) {
        return false;
    }
    for (char c : local) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    for (char c : domain) {
        if (std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

inline bool is_valid_gpa(const std::string& gpa_str, double& out_gpa) {
    if (gpa_str.empty()) {
        return false;
    }
    char* end_ptr = nullptr;
    errno = 0;
    double val = std::strtod(gpa_str.c_str(), &end_ptr);
    if (errno != 0 || end_ptr == gpa_str.c_str() || *end_ptr != '\0') {
        return false;
    }
    if (val < 0.0 || val > 4.0) {
        return false;
    }
    out_gpa = val;
    return true;
}

}  // namespace Validator

#endif
