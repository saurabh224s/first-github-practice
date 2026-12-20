#include "jsonscope/json.hpp"
#include <cctype>
namespace jsonscope {
namespace {
class Parser {
 std::string_view s; std::size_t p{}; std::string error;
 void ws(){ while(p<s.size() && (s[p]==' '||s[p]=='\\n'||s[p]=='\\r'||s[p]=='\\t')) ++p; }
 bool fail(const char* m){ if(error.empty()) error=m; return false; }
 bool take(char c){ ws(); if(p<s.size()&&s[p]==c){++p;return true;} return false; }
 bool literal(std::string_view v){ if(s.substr(p,v.size())==v){p+=v.size();return true;} return fail("invalid literal"); }
 bool string(){ if(!take('"')) return fail("expected string"); while(p<s.size()){ unsigned char c=static_cast<unsigned char>(s[p++]); if(c=='"') return true; if(c<0x20) return fail("unescaped control character"); if(c=='\\\\'){ if(p==s.size()) return fail("incomplete escape"); char e=s[p++]; if(e=='u'){ for(int i=0;i<4;++i) if(p==s.size()||!std::isxdigit(static_cast<unsigned char>(s[p++]))) return fail("invalid unicode escape"); } else if(e!='"'&&e!='\\\\'&&e!='/'&&e!='b'&&e!='f'&&e!='n'&&e!='r'&&e!='t') return fail("invalid escape"); } } return fail("unterminated string"); }
 bool number(){ std::size_t start=p; if(p<s.size()&&s[p]=='-') ++p; if(p==s.size()) return fail("incomplete number"); if(s[p]=='0') ++p; else { if(s[p]<'1'||s[p]>'9') return fail("invalid number"); while(p<s.size()&&std::isdigit(static_cast<unsigned char>(s[p]))) ++p; } if(p<s.size()&&s[p]=='.'){++p; std::size_t d=p; while(p<s.size()&&std::isdigit(static_cast<unsigned char>(s[p])))++p; if(d==p)return fail("fraction requires digits");} if(p<s.size()&&(s[p]=='e'||s[p]=='E')){++p;if(p<s.size()&&(s[p]=='+'||s[p]=='-'))++p;std::size_t d=p;while(p<s.size()&&std::isdigit(static_cast<unsigned char>(s[p])))++p;if(d==p)return fail("exponent requires digits");} return p>start; }
 bool value(unsigned depth){ if(depth>256)return fail("maximum nesting depth exceeded"); ws(); if(p==s.size())return fail("expected value"); char c=s[p]; if(c=='"')return string(); if(c=='{')return object(depth+1); if(c=='[')return array(depth+1); if(c=='t')return literal("true"); if(c=='f')return literal("false"); if(c=='n')return literal("null"); if(c=='-'||(c>='0'&&c<='9'))return number(); return fail("unexpected token"); }
 bool object(unsigned d){++p;ws();if(take('}'))return true;for(;;){if(!string())return false;if(!take(':'))return fail("expected ':'");if(!value(d))return false;if(take('}'))return true;if(!take(','))return fail("expected ',' or '}'");}}
 bool array(unsigned d){++p;ws();if(take(']'))return true;for(;;){if(!value(d))return false;if(take(']'))return true;if(!take(','))return fail("expected ',' or ']'");}}
public: explicit Parser(std::string_view input):s(input){} Result run(){if(!value(0))return {false,p,error};ws();if(p!=s.size())return {false,p,"trailing characters"};return {true,p,"valid JSON"};}
};
}
Result validate(std::string_view input){return Parser(input).run();}
}
