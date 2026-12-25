import struct,sys
def blocks(d):
    o=0;out=[]
    while o+4<=len(d):
        n=struct.unpack_from('<I',d,o)[0]; out.append(d[o+4:o+4+n]); o+=4+n
    return out
def model(m):
    nTex,nNode,nMesh,nSpr,nPrim,nAnim,pC,pE,s10,s14=struct.unpack_from('<8H2i',m,0)
    o=0x18; tex=[struct.unpack_from('<2H',m,o+4*i) for i in range(nTex)]; o+=4*nTex
    nodeo=o; o+=0xBC*nNode; mesho=o; o+=0x4C*nMesh; spro=o; o+=0x20*nSpr; primo=o; o+=0x18*nPrim; animo=o; o+=0x1C*nAnim
    blobB=o; blobA=blobB+s10; blobC=blobA+s14
    return dict(nTex=nTex,nNode=nNode,nMesh=nMesh,nSpr=nSpr,nPrim=nPrim,nAnim=nAnim,pC=pC,pE=pE,s10=s10,s14=s14,tex=tex,nodeo=nodeo,mesho=mesho,spro=spro,primo=primo,animo=animo,blobB=blobB,blobA=blobA,blobC=blobC,size=len(m))
if __name__=='__main__':
    d=open(sys.argv[1],'rb').read(); b=blocks(d); m=b[1]; h=model(m)
    print({k:(hex(v) if isinstance(v,int) and k.endswith('o') or k.startswith('blob') else v) for k,v in h.items()})
    for i in range(h['nNode']):
        o=h['nodeo']+0xBC*i; w=struct.unpack_from('<5i',m,o); part=m[o+0x14]
        pos=struct.unpack_from('<3i',m,o+0x6C)
        print('node',i,'next',w[1]//0xBC if w[1]>=0 else -1,'child',w[2]//0xBC if w[2]>=0 else -1,'par',w[3]//0xBC if w[3]>=0 else -1,'mesh',w[4]//0x4C if w[4]>=0 else -1,'part',part,'p0',hex(w[0]&0xffffffff),'pos',[round(p/65536,3) for p in pos],'tail',m[o+0xA8:o+0xBC].hex())
    for i in range(h['nMesh']):
        o=h['mesho']+0x4C*i
        print('mesh',i,m[o:o+0x1C].hex(), [struct.unpack_from('<2i',m,o+0x1C+16*j)+(m[o+0x1C+16*j+8:o+0x1C+16*j+16].hex(),) for j in range(3)])
