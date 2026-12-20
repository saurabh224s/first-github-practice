#include "linescout/search.hpp"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>

namespace {
void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}
}

int main() {
    {
        std::istringstream input("alpha\nBeta alpha\ngamma\n");
        std::ostringstream output;
        linescout::SearchResult result;
        require(linescout::search(input, output, "alpha", {}, result), "read succeeds");
        require(result.lines_read == 3, "counts input lines");
        require(result.matching_lines == 2, "counts matching lines");
        require(output.str() == "1:alpha\n2:Beta alpha\n", "prints line numbers and content");
    }
    {
        std::istringstream input("Alpha\nbeta\n");
        std::ostringstream output;
        linescout::SearchResult result;
        require(linescout::search(input, output, "alpha", {true}, result), "case-insensitive read succeeds");
        require(result.matching_lines == 1, "case-insensitive match");
        require(output.str() == "1:Alpha\n", "case-insensitive output");
    }
    {
        std::istringstream input("");
        std::ostringstream output;
        linescout::SearchResult result;
        require(linescout::search(input, output, "x", {}, result), "empty input succeeds");
        require(result.lines_read == 0 && result.matching_lines == 0, "empty input counts zero");
    }
    {
        std::istringstream input("one\ntwo\n");
        std::ostringstream output;
        linescout::SearchResult result;
        require(linescout::search(input, output, "", {}, result), "empty query succeeds");
        require(result.matching_lines == 2, "empty query matches every line");
    }
    {
        std::istringstream input("first\\nsecond\\nlast");
        std::ostringstream output;
        linescout::SearchResult result{99, 99};
        require(linescout::search(input, output, "last", {}, result), "unterminated final line succeeds");
        require(result.lines_read == 3 && result.matching_lines == 1, "final unterminated line is counted");
        require(output.str() == "3:last\\n", "final unterminated line is printed with its number");
    }
    {
        std::istringstream input("alpha\\nbeta\\n");
        std::ostringstream output;
        linescout::SearchResult result;
        require(linescout::search(input, output, "longer than every line", {}, result), "long query search succeeds");
        require(result.lines_read == 2 && result.matching_lines == 0, "long query has no matches");
        require(output.str().empty(), "no-match search emits no output");
    }
    {
        std::istringstream input("Alpha\\n");
        std::ostringstream output;
        linescout::SearchResult result{8, 9};
        require(linescout::search(input, output, "a", {}, result), "result-reset search succeeds");
        require(result.lines_read == 1 && result.matching_lines == 1, "search resets result counters");
    }
    return 0;
}
