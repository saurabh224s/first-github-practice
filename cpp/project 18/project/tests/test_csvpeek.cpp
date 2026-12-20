#include "csvpeek/csvpeek.hpp"
#include <iostream>
#include <sstream>
#include <string>
bool check(bool condition, const char* message) {
    if (!condition) std::cerr << "FAIL: " << message << '\n';
    return condition;
}
int main() {
    bool ok = true;
    {
        std::istringstream in("name,age\nAda,37\n");
        const auto r = csvpeek::parse(in);
        ok &= check(r.ok && r.rows.size() == 2, "basic rows");
        ok &= check(r.rows[0].size() == 2 && r.rows[1][0] == "Ada", "basic fields");
    }
    {
        std::istringstream in("id,note\n1,\"hello, world\"\n2,\"say \"\"yes\"\"\"\n");
        const auto r = csvpeek::parse(in);
        ok &= check(r.ok && r.rows[1][1] == "hello, world", "quoted comma");
        ok &= check(r.ok && r.rows[2][1] == "say \"yes\"", "escaped quote");
    }
    {
        std::istringstream in("a,,c\n");
        const auto r = csvpeek::parse(in);
        ok &= check(r.ok && r.rows[0].size() == 3 && r.rows[0][1].empty(), "empty field");
    }
    {
        std::istringstream in("a,b");
        const auto r = csvpeek::parse(in);
        ok &= check(r.ok && r.rows.size() == 1 && r.rows[0].size() == 2, "no final newline");
    }
    {
        std::istringstream in("a,\"unfinished");
        const auto r = csvpeek::parse(in);
        ok &= check(!r.ok && r.error.line == 1, "unterminated quote");
    }
    {
        std::istringstream in("a,\"x\"oops\n");
        const auto r = csvpeek::parse(in);
        ok &= check(!r.ok, "characters after closing quote");
    }
    {
        std::istringstream in("a,unquoted\\"quote\\\"\n");
        const auto r = csvpeek::parse(in);
        ok &= check(!r.ok, "quote inside unquoted field");
    }
    {
        std::istringstream in("a,\\"\\"\n");
        const auto r = csvpeek::parse(in);
        ok &= check(r.ok && r.rows[0][1].empty(), "empty quoted field");
    }
    return ok ? 0 : 1;
}
