#include <cassert>
#include <cmath>
#include <iostream>
#include "module_under_test.hpp"
using namespace TaskVariant;
int main() {
    int count = 0;
    auto good = [&](const std::string& json, double expected) {
        auto in = parse(json);
        assert(validate(in).empty());
        auto out = calculate(in);
        assert(std::abs(out.perimeter - expected) < 1e-9);
        assert(to_json(out).find("\"perimeter\":") != std::string::npos);
        ++count;
    };
    auto bad = [&](const std::string& json) { assert(!validate(parse(json)).empty()); ++count; };
    good(R"({"shape":"square","a":5})",20);
    good(R"({"shape":"rectangle","a":6,"b":4})",20);
    good(R"({"shape":"triangle","a":3,"b":4,"c":5})",12);
    good(R"({"shape":"circle","radius":2})",12.5663706143592);
    good(R"({"shape":"circle","diameter":4})",12.5663706143592);
    good(R"({"a":1.5,"shape":"square"})",6);
    good(R"({"shape":"square","a":1e2})",400);
    bad("{}"); bad("{"); bad(R"({"shape":"hexagon","a":1})");
    bad(R"({"shape":"square","a":0})"); bad(R"({"shape":"square","a":-1})");
    bad(R"({"shape":"rectangle","a":2})"); bad(R"({"shape":"triangle","a":1,"b":2,"c":3})");
    bad(R"({"shape":"circle","radius":2,"diameter":4})"); bad(R"({"shape":"circle"})");
    bad(R"({"shape":"square","a":"5"})"); bad(R"({"shape":"square","a":1,"a":2})");
    bad(R"({"shape":"square","a":1e999})"); bad(R"({"shape":"square","a":01})");
    assert(count == 20);
    std::cout << count << " checks passed\n";
}
