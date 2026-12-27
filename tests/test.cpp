#include "../logic/idris.hpp"
#include <cassert>
#include <cstdio>
using namespace idris;
int main(){
 Buttons b;
 for(int i=0;i<40;i++) b.sample(i%2);
 assert(!b.consume().pressed);
 for(int i=0;i<5;i++) b.sample(9);
 for(int i=0;i<5;i++) b.sample(0);
 auto keys=b.consume(); assert(keys.pressed==9 && keys.released==9 && !keys.down);
 assert(!b.consume().pressed);
 Display d;
 pixel(d.draw(),-1,0);pixel(d.draw(),128,0);pixel(d.draw(),127,63);
 auto p=d.present();assert(p && (*p)[1023]==128);
 d.draw().fill(42);assert(!d.present() && (*p)[1023]==128);d.drained();
 assert(d.present()!=p);
 Clock c;for(unsigned i=0;i<216000;i++) c.tick();assert(c.due==3600000000ULL);
 puts("PASS bounce, short chord, edges, page packing, busy frame, one hour of simulated ticks");
 auto a=encode(8,0xffffffffu,10),n=encode(8,0,12);
 assert(newest(a,n,8)==1 && newest(a,n,10)==-1);
 for(int i=0;i<512;i++){
    auto bad=n;
    (i<256?bad.data:bad.commit)[i%256]^=1;
    assert(newest(a,bad,8)==0);
 }
 Record dst;dst.data.fill(255);dst.commit.fill(255);
 for(int i=0;i<512;i++){
    assert(newest(a,dst,8)==0);
    if(i<256)dst.data[i]=n.data[i];else dst.commit[i-256]=n.commit[i-256];
 }
 assert(newest(a,dst,8)==1);
 puts("PASS sequence wrap, game mismatch, 512 one-bit corruption cases and 512 interrupted programming prefixes");
}
