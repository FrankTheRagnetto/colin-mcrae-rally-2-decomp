import struct
def parse(t):
    idw,flag=struct.unpack_from('<2I',t,0); o=8; clut=None; bpp=[4,8,16,24][flag&3]
    if flag&8:
        n,x,y,w,h=struct.unpack_from('<I4H',t,o); clut=(x,y,w,h,[struct.unpack_from('<H',t,o+12+2*i)[0] for i in range(w*h)]); o+=n
    n,x,y,w,h=struct.unpack_from('<I4H',t,o); pix=t[o+12:o+n]
    return dict(id=idw,flag=flag,bpp=bpp,clut=clut,x=x,y=y,w=w,h=h,pix=pix,end=o+n)
if __name__=='__main__':
    import sys; from bfl import blocks
    b=blocks(open(sys.argv[1],'rb').read())
    for i,t in enumerate(b):
        if len(t)>8 and t[:4]==b'\x10\0\0\0':
            p=parse(t); c=p['clut']; print(i,len(t),'bpp',p['bpp'],'at',p['x'],p['y'],'w(words)',p['w'],'h',p['h'],'clut',c and c[:4],'end',p['end'])
