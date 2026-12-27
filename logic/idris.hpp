#pragma once
#include <array>
#include <cstdint>
#include <cstddef>
namespace idris {
using byte=std::uint8_t;
using word=std::uint32_t;
constexpr word flash=0x10000000, slotA=0x10ffe000, slotB=0x10fff000;
static_assert(slotB+4096-flash == 16*1024*1024);
struct Keys { byte down{}, pressed{}, released{}; };
struct Buttons {
    Keys k{};
    std::array<byte,4> count{};
    // 1 kHz, active-high logical mask after inverting the physical GPIO.
    void sample(byte mask) {
        for (unsigned i=0;i<4;i++) {
            const byte b=1u<<i;
            if (!((mask^k.down)&b)) count[i]=0;
            else if (++count[i]==5) {
                k.down^=b;
                if (k.down&b) k.pressed|=b; else k.released|=b;
                count[i]=0;
            }
        }
    }
    // Call under a short interrupt guard when sample is an IRQ.
    Keys consume(){ auto out=k; k.pressed=k.released=0; return out; }
};
using Frame=std::array<byte,1024>;
inline void pixel(Frame& f,int x,int y) {
    if(x>=0 && x<128 && y>=0 && y<64) f[128*(y/8)+x]|=1u<<(y%8);
}
// All state changes from the main loop. Poll transfer completion AND SPI idle.
struct Display {
    Frame pages[2]{};
    unsigned back=0;
    bool sending=false;
    Frame& draw(){return pages[back];}
    const Frame* present(){
        if(sending) return nullptr;
        sending=true;
        auto ptr=&draw(); back^=1; return ptr;
    }
    void drained(){sending=false;}
};
struct Clock {
    std::uint64_t due{};
    unsigned remainder{};
    void tick(){due+=16666; remainder+=40; if(remainder>=60){remainder-=60;due++;}}
};
// Single-game save format. Two pages per erase sector. No native struct layout on disk.
using Page=std::array<byte,256>;
struct Record {Page data,commit;};
static_assert(sizeof(Record)==512);
inline void put(Page& a,unsigned pos,word w){for(unsigned i=0;i<4;i++) a[pos+i]=byte(w>>(8*i));}
inline word get(const Page& a,unsigned pos){
    word w=0; for(unsigned i=0;i<4;i++) w|=word(a[pos+i])<<(8*i);
    return w;
}
inline word crc(const Page& a){
    word w=~word(0);
    for(auto v:a){w^=v;for(int i=0;i<8;i++) w=(w>>1)^((w&1)?0xedb88320u:0u);}
    return ~w;
}
inline Record encode(word game, word seq,word score){
    Record r{};
    put(r.data,0,0x31524449);put(r.data,4,game);put(r.data,8,seq);put(r.data,12,score);
    put(r.commit,0,0x54494d43);put(r.commit,4,seq);put(r.commit,8,crc(r.data));
    return r;
}
inline bool valid(const Record& r,word game){
    if(get(r.data,0)!=0x31524449 || get(r.data,4)!=game) return false;
    return r.commit==encode(game,get(r.data,8),get(r.data,12)).commit && get(r.commit,8)==crc(r.data);
}
inline int newest(const Record& a,const Record& b,word game){
    if(!valid(a,game)) return valid(b,game)?1:-1;
    if(!valid(b,game)) return 0;
    const word delta=get(b.data,8)-get(a.data,8);
    return delta && delta<0x80000000u ? 1:0;
}
}
