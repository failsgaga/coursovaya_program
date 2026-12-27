#pragma once
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
// Минимальный интерфейс JObj для автономного теста модуля.
struct JObj {
    std::string body;
    void num(const std::string& key, double value) {
        if (!body.empty()) body += ',';
        std::ostringstream s;
        s << std::setprecision(std::numeric_limits<double>::max_digits10) << value;
        body += "\"" + key + "\":" + s.str();
    }
    std::string str() const { return "{" + body + "}"; }
};
