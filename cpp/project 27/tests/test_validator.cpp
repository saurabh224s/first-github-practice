#include "validator.hpp"
#include <cstdlib>
#include <iostream>
void check(bool condition, const char* name) { if (!condition) { std::cerr << "FAIL: " << name << '\n'; std::exit(1); } }
int main() {
  using delimcheck::validate;
  check(validate("([]){}").valid, "nested delimiters");
  check(validate("call(\"not ) a closer\", '[x]') // } ignored").valid, "strings and comments");
  check(validate("{\"key\": [1, 2]}").valid, "quoted content");
  check(validate("").valid, "empty input");
  auto r = validate(")"); check(!r.valid && r.diagnostic->offset == 0, "unexpected closer");
  r = validate("([)]"); check(!r.valid && r.diagnostic->expected == ']' && r.diagnostic->offset == 2, "mismatch");
  r = validate("abc["); check(!r.valid && r.diagnostic->kind == delimcheck::ErrorKind::unclosed_opener, "unclosed opener");
  r = validate("'unfinished"); check(!r.valid && r.diagnostic->kind == delimcheck::ErrorKind::unterminated_string, "unterminated quote");
  r = validate("() // comment\n )"); check(r.valid, "line comment");
  std::cout << "all DelimCheck tests passed\n";
}
