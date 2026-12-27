#pragma once
#include <cmath>
#include <limits>
#include <set>
#include <string>
#include <cstdlib>
#include <cerrno>
#include "../../json.hpp"

namespace TaskVariant {

struct Input {
    std::string shape;
    double a = 0, b = 0, c = 0, radius = 0, diameter = 0;
    bool has_a = false, has_b = false, has_c = false;
    bool has_radius = false, has_diameter = false;
    std::string error;
};

struct Output {
    double perimeter = 0;
};

// Чтение плоского JSON-объекта со строками и числами.
class Reader {
    const std::string& s;
    std::size_t p = 0;
public:
    explicit Reader(const std::string& body) : s(body) {}
    void ws() { while (p < s.size() && (s[p]==' ' || s[p]=='\t' || s[p]=='\n' || s[p]=='\r')) ++p; }
    bool take(char c) { ws(); if (p < s.size() && s[p] == c) { ++p; return true; } return false; }
    bool end() { ws(); return p == s.size(); }
    bool string(std::string& out) {
        ws();
        if (p >= s.size() || s[p++] != '"') return false;
        out.clear();
        while (p < s.size()) {
            unsigned char ch = static_cast<unsigned char>(s[p++]);
            if (ch == '"') return true;
            if (ch < 32) return false;
            if (ch == '\\') {
                if (p >= s.size()) return false;
                char esc = s[p++];
                if (esc == '"' || esc == '\\' || esc == '/') out += esc;
                else if (esc == 'n') out += '\n';
                else if (esc == 'r') out += '\r';
                else if (esc == 't') out += '\t';
                else if (esc == 'b') out += '\b';
                else if (esc == 'f') out += '\f';
                else return false;
            } else out += static_cast<char>(ch);
        }
        return false;
    }
    bool number(double& value) {
        ws();
        std::size_t start = p;
        if (p < s.size() && s[p] == '-') ++p;
        if (p >= s.size()) return false;
        if (s[p] == '0') ++p;
        else {
            if (s[p] < '1' || s[p] > '9') return false;
            while (p < s.size() && s[p] >= '0' && s[p] <= '9') ++p;
        }
        if (p < s.size() && s[p] == '.') {
            ++p; std::size_t first = p;
            while (p < s.size() && s[p] >= '0' && s[p] <= '9') ++p;
            if (p == first) return false;
        }
        if (p < s.size() && (s[p] == 'e' || s[p] == 'E')) {
            ++p;
            if (p < s.size() && (s[p] == '+' || s[p] == '-')) ++p;
            std::size_t first = p;
            while (p < s.size() && s[p] >= '0' && s[p] <= '9') ++p;
            if (p == first) return false;
        }
        std::string token = s.substr(start, p - start);
        char* tail = nullptr;
        errno = 0;
        value = std::strtod(token.c_str(), &tail);
        return errno != ERANGE && tail && *tail == '\0' && std::isfinite(value);
    }
};

inline Input parse(const std::string& body) {
    Input in;
    Reader r(body);
    auto fail = [&]() { in.error = "Invalid JSON object or field"; return in; };
    if (!r.take('{')) return fail();
    std::set<std::string> seen;
    if (!r.take('}')) {
        while (true) {
            std::string key;
            if (!r.string(key) || !seen.insert(key).second || !r.take(':')) return fail();
            if (key == "shape") {
                if (!r.string(in.shape)) return fail();
            } else {
                double* value = nullptr;
                bool* present = nullptr;
                if (key == "a") { value = &in.a; present = &in.has_a; }
                else if (key == "b") { value = &in.b; present = &in.has_b; }
                else if (key == "c") { value = &in.c; present = &in.has_c; }
                else if (key == "radius") { value = &in.radius; present = &in.has_radius; }
                else if (key == "diameter") { value = &in.diameter; present = &in.has_diameter; }
                else return fail();
                if (!r.number(*value)) return fail();
                *present = true;
            }
            if (r.take('}')) break;
            if (!r.take(',')) return fail();
        }
    }
    if (!r.end()) return fail();
    return in;
}

inline std::string validate(const Input& in) {
    if (!in.error.empty()) return in.error;
    auto positive = [](double x) { return std::isfinite(x) && x > 0; };
    if (in.shape == "square") {
        if (!in.has_a || !positive(in.a) || in.has_b || in.has_c || in.has_radius || in.has_diameter)
            return "Square requires only positive a";
    } else if (in.shape == "rectangle") {
        if (!in.has_a || !in.has_b || !positive(in.a) || !positive(in.b) || in.has_c || in.has_radius || in.has_diameter)
            return "Rectangle requires only positive a and b";
    } else if (in.shape == "triangle") {
        if (!in.has_a || !in.has_b || !in.has_c || !positive(in.a) || !positive(in.b) || !positive(in.c) || in.has_radius || in.has_diameter)
            return "Triangle requires only positive a, b and c";
        if (!(in.a + in.b > in.c && in.a + in.c > in.b && in.b + in.c > in.a))
            return "Triangle inequality is not satisfied";
    } else if (in.shape == "circle") {
        if (in.has_a || in.has_b || in.has_c || in.has_radius == in.has_diameter)
            return "Circle requires exactly one of radius or diameter";
        if (!positive(in.has_radius ? in.radius : in.diameter))
            return "Circle size must be positive";
    } else return "Unknown shape";
    // Не допускаем переполнение при вычислении результата.
    const double limit = std::numeric_limits<double>::max() / 16.0;
    if (in.a > limit || in.b > limit || in.c > limit || in.radius > limit || in.diameter > limit)
        return "Size is too large";
    return "";
}

inline double squarePerimeter(double a) { return 4 * a; }
inline double rectanglePerimeter(double a, double b) { return 2 * (a + b); }
inline double trianglePerimeter(double a, double b, double c) { return a + b + c; }
inline double circlePerimeter(double size, bool isRadius) {
    constexpr double pi = 3.14159265358979323846;
    return isRadius ? 2 * pi * size : pi * size;
}

inline Output calculate(const Input& in) {
    Output out;
    if (in.shape == "square") out.perimeter = squarePerimeter(in.a);
    else if (in.shape == "rectangle") out.perimeter = rectanglePerimeter(in.a, in.b);
    else if (in.shape == "triangle") out.perimeter = trianglePerimeter(in.a, in.b, in.c);
    else if (in.shape == "circle")
        out.perimeter = circlePerimeter(in.has_radius ? in.radius : in.diameter, in.has_radius);
    return out;
}

inline std::string to_json(const Output& out) {
    JObj obj;
    obj.num("perimeter", out.perimeter);
    return obj.str();
}

} // namespace TaskVariant
