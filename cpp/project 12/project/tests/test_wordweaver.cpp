#include "wordweaver.hpp"
#include <sstream>
#include <stdexcept>
#include <iostream>
void check(bool condition, const char* message) { if (!condition) throw std::runtime_error(message); }
int main() {
    { std::istringstream in("Red red BLUE blue blue"); const auto f=wordweaver::count_words(in); check(f.at("red")==2,"case folding"); check(f.at("blue")==3,"frequency"); }
    { std::istringstream in("can't CAN'T end' 'start"); const auto f=wordweaver::count_words(in); check(f.at("can't")==2,"internal apostrophe"); check(f.at("end")==1 && f.at("start")==1,"trim boundary apostrophes"); }
    { std::istringstream in(""); check(wordweaver::count_words(in).empty(),"empty input"); }
    { std::istringstream in("one\\ntwo\\tthree, four!"); const auto f=wordweaver::count_words(in); check(f.size()==4,"punctuation separators"); }
    { std::istringstream in("last"); check(wordweaver::count_words(in).at("last")==1,"unterminated final token"); }
    std::cout << "all WordWeaver tests passed\\n";
}
