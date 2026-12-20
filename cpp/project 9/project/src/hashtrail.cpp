#include "hashtrail.hpp"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>
namespace hashtrail {
namespace {
constexpr std::array<std::uint32_t,64> K{
0x428a2f98,0x71374491,0xb5c0fbcf,0xe9b5dba5,0x3956c25b,0x59f111f1,0x923f82a4,0xab1c5ed5,
0xd807aa98,0x12835b01,0x243185be,0x550c7dc3,0x72be5d74,0x80deb1fe,0x9bdc06a7,0xc19bf174,
0xe49b69c1,0xefbe4786,0x0fc19dc6,0x240ca1cc,0x2de92c6f,0x4a7484aa,0x5cb0a9dc,0x76f988da,
0x983e5152,0xa831c66d,0xb00327c8,0xbf597fc7,0xc6e00bf3,0xd5a79147,0x06ca6351,0x14292967,
0x27b70a85,0x2e1b2138,0x4d2c6dfc,0x53380d13,0x650a7354,0x766a0abb,0x81c2c92e,0x92722c85,
0xa2bfe8a1,0xa81a664b,0xc24b8b70,0xc76c51a3,0xd192e819,0xd6990624,0xf40e3585,0x106aa070,
0x19a4c116,0x1e376c08,0x2748774c,0x34b0bcb5,0x391c0cb3,0x4ed8aa4a,0x5b9cca4f,0x682e6ff3,
0x748f82ee,0x78a5636f,0x84c87814,0x8cc70208,0x90befffa,0xa4506ceb,0xbef9a3f7,0xc67178f2};
constexpr std::uint32_t rotr(std::uint32_t x,unsigned n){return (x>>n)|(x<<(32-n));}
void block(std::array<std::uint32_t,8>& h,const std::uint8_t* p){
 std::array<std::uint32_t,64>w{};
 for(int i=0;i<16;++i)w[i]=(std::uint32_t(p[i*4])<<24)|(std::uint32_t(p[i*4+1])<<16)|(std::uint32_t(p[i*4+2])<<8)|p[i*4+3];
 for(int i=16;i<64;++i){auto x=rotr(w[i-15],7)^rotr(w[i-15],18)^(w[i-15]>>3);auto y=rotr(w[i-2],17)^rotr(w[i-2],19)^(w[i-2]>>10);w[i]=w[i-16]+x+w[i-7]+y;}
 auto a=h[0],b=h[1],c=h[2],d=h[3],e=h[4],f=h[5],g=h[6],z=h[7];
 for(int i=0;i<64;++i){auto s1=rotr(e,6)^rotr(e,11)^rotr(e,25);auto ch=(e&f)^(~e&g);auto t1=z+s1+ch+K[i]+w[i];auto s0=rotr(a,2)^rotr(a,13)^rotr(a,22);auto maj=(a&b)^(a&c)^(b&c);auto t2=s0+maj;z=g;g=f;f=e;e=d+t1;d=c;c=b;b=a;a=t1+t2;}
 h[0]+=a;h[1]+=b;h[2]+=c;h[3]+=d;h[4]+=e;h[5]+=f;h[6]+=g;h[7]+=z;
}
}
Digest sha256(std::string_view input){
 std::array<std::uint32_t,8> h{0x6a09e667,0xbb67ae85,0x3c6ef372,0xa54ff53a,0x510e527f,0x9b05688c,0x1f83d9ab,0x5be0cd19};
 const auto* data=reinterpret_cast<const std::uint8_t*>(input.data());std::size_t full=input.size()/64;
 for(std::size_t i=0;i<full;++i)block(h,data+i*64);
 std::array<std::uint8_t,128> tail{};auto rem=input.size()%64;for(std::size_t i=0;i<rem;++i)tail[i]=data[full*64+i];tail[rem]=0x80;
 auto count=rem<56?1:2;std::uint64_t bits=static_cast<std::uint64_t>(input.size())*8;
 for(int i=0;i<8;++i)tail[count*64-1-i]=static_cast<std::uint8_t>(bits>>(i*8));
 for(int i=0;i<count;++i)block(h,tail.data()+i*64);
 Digest out{};for(int i=0;i<8;++i)for(int j=0;j<4;++j)out[i*4+j]=static_cast<std::uint8_t>(h[i]>>(24-j*8));return out;
}
Digest sha256_file(const std::filesystem::path& path){std::ifstream in(path,std::ios::binary);if(!in)throw std::runtime_error("cannot open file: "+path.string());std::string bytes((std::istreambuf_iterator<char>(in)),{});if(in.bad())throw std::runtime_error("error reading file: "+path.string());return sha256(bytes);}
std::string to_hex(const Digest& d){std::ostringstream out;out<<std::hex<<std::setfill('0');for(auto b:d)out<<std::setw(2)<<static_cast<unsigned>(b);return out.str();}
bool is_hex_digest(std::string_view s){if(s.size()!=64)return false;for(char c:s)if(!((c>='0'&&c<='9')||(c>='a'&&c<='f')||(c>='A'&&c<='F')))return false;return true;}
}
