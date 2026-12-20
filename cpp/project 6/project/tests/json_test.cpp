#include "jsonscope/json.hpp"
#include <cstdlib>
#include <iostream>
#include <string_view>
void check(bool condition,const char* message){if(!condition){std::cerr<<"FAIL: "<<message<<'\\n';std::exit(1);}}
int main(){
 using jsonscope::validate;
 check(validate(R"({"name":"Ada","active":true,"items":[1,-2.5e+3,null]})").valid,"valid nested document");
 check(validate(" [] \\n\\t").valid,"whitespace and empty array");
 check(validate(R"("escaped \\" quote and \\u0041")").valid,"escaped string");
 check(!validate("{\\"a\\":1,}").valid,"trailing comma rejected");
 check(!validate("01").valid,"leading zero rejected");
 check(!validate("[1 2]").valid,"missing comma rejected");
 check(!validate("true false").valid,"trailing value rejected");
 check(!validate("\\"bad\\nstring\\"").valid,"raw control character rejected");
 check(!validate("1.").valid,"empty fraction rejected");
 check(!validate("1e+").valid,"empty exponent rejected");
 check(!validate("{\\"x\\" 1}").valid,"missing colon rejected");
 check(!validate("[").valid,"truncated array rejected");
 std::string deep(260,'[');deep+="0";deep.append(260,']');check(!validate(deep).valid,"nesting limit enforced");
 std::cout<<"All JsonScope tests passed\\n";
}
