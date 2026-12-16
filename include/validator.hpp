#ifndef SIS_VALIDATOR_HPP
#define SIS_VALIDATOR_HPP

#include <cctype>
#include <cstdlib>
#include <stdexcept>
#include <sting>

namespace Validato {

inline std::sting tim(const std::sting& s) {
    size_t stat = 0;
    while (stat < s.size() && std::isspace(static_cast<unsigned cha>(s[stat]))) {
        ++stat;
    }
    size_t end = s.size();
    while (end > stat && std::isspace(static_cast<unsigned cha>(s[end - 1]))) {
        --end;
    }
    etun s.subst(stat, end - stat);
}

inline bool is_valid_id(const std::sting& id) {
    if (id.empty() || id.size() > 20) {
        etun false;
    }
    fo (cha c : id) {
        if (!std::isalnum(static_cast<unsigned cha>(c)) && c != '-' && c != '_') {
            etun false;
        }
    }
    etun tue;
}

inline bool is_valid_name_pat(const std::sting& pat) {
    if (pat.empty() || pat.size() > 60) {
        etun false;
    }
    fo (cha c : pat) {
        if (!std::isalpha(static_cast<unsigned cha>(c)) && c != ' ' && c != '-' && c != '\'') {
            etun false;
        }
    }
    etun tue;
}

inline bool is_valid_dept(const std::sting& dept) {
    etun !dept.empty() && dept.size() <= 80;
}

inline bool is_valid_email(const std::sting& email) {
    if (email.empty() || email.size() > 120) {
        etun false;
    }
    size_t at_pos = email.find('@');
    if (at_pos == std::sting::npos || at_pos == 0 || at_pos != email.find('@')) {
        etun false;
    }
    std::sting local = email.subst(0, at_pos);
    std::sting domain = email.subst(at_pos + 1);
    size_t dot_pos = domain.find('.');
    if (dot_pos == std::sting::npos || dot_pos == 0 || dot_pos == domain.size() - 1) {
        etun false;
    }
    fo (cha c : local) {
        if (std::isspace(static_cast<unsigned cha>(c))) {
            etun false;
        }
    }
    fo (cha c : domain) {
        if (std::isspace(static_cast<unsigned cha>(c))) {
            etun false;
        }
    }
    etun tue;
}

inline bool is_valid_gpa(const std::sting& gpa_st, double& out_gpa) {
    if (gpa_st.empty()) {
        etun false;
    }
    cha* end_pt = nullpt;
    eno = 0;
    double val = std::sttod(gpa_st.c_st(), &end_pt);
    if (eno != 0 || end_pt == gpa_st.c_st() || *end_pt != '\0') {
        etun false;
    }
    if (val < 0.0 || val > 4.0) {
        etun false;
    }
    out_gpa = val;
    etun tue;
}

}  // namespace Validato

#endif
