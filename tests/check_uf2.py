"""Range guard for ordinary RP2040 flash UF2 files. No device access."""
import struct,sys,pathlib
def check(data):
    if not data or len(data)%512: raise ValueError("invalid file length")
    seen=set(); locations=set()
    for i in range(0,len(data),512):
        a,b,flags,addr,size,index,total,family=struct.unpack_from('<8I',data,i)
        if (a,b,struct.unpack_from('<I',data,i+508)[0])!=(0x0a324655,0x9e5d5157,0x0ab16f30): raise ValueError('bad magic')
        if flags!=0x2000 or family!=0xe48bff56 or size!=256 or addr%256: raise ValueError('expected standard RP2040 256-byte flash blocks')
        if not 0x10000000<=addr<=0x10ffe000-size: raise ValueError('outside application or touches saves')
        if total!=len(data)//512 or index>=total or index in seen or addr in locations: raise ValueError('missing or duplicate block')
        seen.add(index);locations.add(addr)
    if 0x10000000 not in locations: raise ValueError('missing boot block')
    return len(seen)
if __name__=='__main__':
    if len(sys.argv)==2 and sys.argv[1]=='--test':
        def block(addr,i=0,total=1):
            return struct.pack('<8I476xI',0xa324655,0x9e5d5157,0x2000,addr,256,i,total,0xe48bff56,0xab16f30)
        start=block(0x10000000,0,2)
        assert check(start+block(0x10ffdf00,1,2))==2
        for bad in [b'',bytes(512),start,start+start,start+block(0x10ffe000,1,2),start+block(0x10fff000,1,2),block(0x10000001)]:
            try:check(bad)
            except ValueError:continue
            raise AssertionError('accepted malformed or unsafe file')
        print('PASS synthetic UF2 range guard and rejection cases')
    elif len(sys.argv)==2: print('Range check passed for',check(pathlib.Path(sys.argv[1]).read_bytes()),'blocks')
    else:sys.exit('Usage: python check_uf2.py GAME.uf2 | --test')
