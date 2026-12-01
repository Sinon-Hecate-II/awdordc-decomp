/* Split from main_020222D8.c; original range 0x020222D8–0x020227C8. */
#include "common.h"
static inline u32 CertificateTag(u8 tag) { return tag & 31; }
typedef struct CertificateTagBits { u8 number:5; u8 constructed:1; u8 category:2; } CertificateTagBits;

/* Verifies the signature carried in the current certificate: hash the handshake
 * messages it covers with the certificate's digest algorithm (MD5 or SHA1),
 * look the issuer's key up by name and check the signature with it.  Returns 0
 * when the chain checks out, otherwise the TLS_CERT_CHECK_* error bits. */
s32 TlsVerifyCertificateSignature(void *ctx);

/* Length of the name label starting at `p`: the bytes up to the next '.' or the
 * end of the string. */
s32 TlsLabelLength(s8 *p);

#pragma optimization_level 4
s32 TlsMatchWildcardName(s8 *p,s8 *q);
#pragma optimization_level reset
void TlsProcessCertificate(void *a, u8 *b);

#pragma opt_propagation off
/* Handle a ServerHello body: keep the server's random, resume the cached session when the
 * server echoed its id (otherwise cache the new id, dropping the old entry), and take the
 * server's hash algorithm from the cipher suite that follows the session id. */
void TlsProcessServerHello(s32 channel, u8 *body);
#pragma opt_propagation reset
/* Returns 1 when the cipher suite list the peer offered (`count` entries of
 * `entrySize` bytes holding big-endian suite ids) contains `suite`; SSLv2 lists
 * use 3-byte entries, later versions 2. */
s32 TlsListContainsSuite(u8 *list, s32 count, s32 entrySize, s32 suite);

/* Picks the first cipher suite this build prefers (gTlsCipherSuites) that the
 * peer's offered list, `count` entries of `stride` bytes each, also contains;
 * returns the chosen suite (which the handshake then records as its hash
 * algorithm) or 0 when none of the preferred suites is offered. */
s32 TlsPickCipherSuite(u8 *list,s32 count,s32 stride);

/* Returns 1 when the handshake's record version (its major and minor bytes) is
 * SSL 3.0 or a TLS version after it, i.e. major version 3. */
s32 TlsIsSsl3Version(s32 majorVersion, s32 minorVersion);

#pragma opt_propagation off
void TlsProcessClientHelloSslV2(u8 *p,u8 *q);
#pragma opt_propagation reset
/* Handle a ClientHello body: accept only an SSL 3.x record version, keep the
 * client's random, take its session id (restoring the matching cached session
 * when the id is the full 32 bytes, otherwise clearing the cache marker), then
 * pick one of the cipher suites the body offers and record it as the handshake's
 * hash algorithm; a picked suite moves the handshake to the ClientHello state. */
void TlsProcessClientHello(void *channel,u8 *body);

/* Decrypt one RSA block (the TLS premaster secret) with the CRT private key: exponentiate the
 * input modulo each prime, combine the two results with the Chinese Remainder Theorem and write
 * the 48-byte plaintext to out. */
void RsaCrtDecrypt(s32 out, s32 in, void *arg2);

/* One 16-byte chunk of the SSLv3 master-secret PRF: hash the chunk label, the
 * master secret and both handshake randoms with SHA1, then hash the master
 * secret and that digest with MD5 into `out`. */
void TlsComputeMasterSecretChunk(s32 out,u8 *label,u8 *session);
#pragma scheduling off
s32 func_020222d8(void *ctx,u8 **input,s32 depth,s32 index,s32 mode) {
s32 MI_CpuCopy8(); s32 ParseAsn1Length(u8**); void AppendCommaSeparatedName(void*,u8*,s32);
u32 ParseAsn1Time(u8*); s32 ByteCompareN(void*,void*,s32); s32 StringLength(void*);
extern char *data_020fb004[6];
u8 *start=*input; u8 *p=start+1; u8 tag=*start; s32 len=ParseAsn1Length(&p); s32 i; u8 *end; u32 date; u32 sw;
if (!(len >= 0 && len <= 2000)) return 1;
sw=tag&31;
switch(sw){
case 2:
if(M2C_FIELD(ctx,u8*,0x5ad)){
if(index==0){
while(*p==0){p++;len--;}
switch(mode){
case 0:if(len<=256){MI_CpuCopy8(p,(u8*)ctx+0x494,len);M2C_FIELD(ctx,s32*,0x594)=len;}break;
case 2:M2C_FIELD(ctx,s32*,0x484)=len;M2C_FIELD(ctx,u8**,0x488)=p;break;
}
}else if(index==1){
while(*p==0){p++;len--;}
switch(mode){
case 0:if(len<=8){MI_CpuCopy8(p,(u8*)ctx+0x598,len);M2C_FIELD(ctx,s32*,0x5a0)=len;}break;
case 2:M2C_FIELD(ctx,s32*,0x48c)=len;M2C_FIELD(ctx,u8**,0x490)=p;break;
}
}
}
p+=len;break;
case 3:
if(depth==1 && mode!=2){M2C_FIELD(ctx,u8**,0x5a4)=p+1;M2C_FIELD(ctx,s32*,0x5a8)=len-1;}
if(M2C_FIELD(ctx,u8*,0x5ad)){
p++;if(func_020222d8(ctx,&p,depth,0,mode))return 1;M2C_FIELD(ctx,u8*,0x5ad)=0;
}else p+=len;
break;
case 6: {
u8 *oid=p; char *name;
for(i=0;i<6;i++){
name=data_020fb004[i];
if(ByteCompareN(oid,name,StringLength(name))==0){
switch(i){
case 1:case 2:if(mode==0)M2C_FIELD(ctx,s32*,0x45c)=i;M2C_FIELD(ctx,u8*,0x5ad)=i;break;
case 3:case 4:if(mode!=2)M2C_FIELD(ctx,s32*,0x458)=i;break;
case 5:if(mode!=2)M2C_FIELD(ctx,u8*,0x5ae)=i;break;
}
break;
}}
p+=len;break;
}
case 12:case 19:case 20:case 22:
if(mode!=2){
if(M2C_FIELD(ctx,u8*,0x5ac)){
AppendCommaSeparatedName((u8*)ctx+0x6b0,p,len);
if(M2C_FIELD(ctx,u8*,0x5ae)==5 && len<=79){MI_CpuCopy8(p,(u8*)ctx+0x7b0,len);M2C_FIELD((u8*)ctx+len,u8*,0x7b0)=0;}
}else AppendCommaSeparatedName((u8*)ctx+0x5b0,p,len);
}
M2C_FIELD(ctx,u8*,0x5ae)=0;p+=len;break;
case 23:case 24:
if(mode!=2){
date=ParseAsn1Time(p);
if(index==0){if(M2C_FIELD(ctx,u32*,0x80c)>=date)M2C_FIELD(ctx,u8*,0x5af)=1;}
else if(M2C_FIELD(ctx,u32*,0x80c)>date)M2C_FIELD(ctx,u8*,0x5af)=0;
}
p+=len;M2C_FIELD(ctx,u8*,0x5ac)=1;break;
case 16:
if(depth==0 && index==0 && mode!=2)M2C_FIELD(ctx,u8**,0x460)=p;
end=p+len;i=0;
while(p<end){s32 result=func_020222d8(ctx,&p,depth+1,i,mode);i++;if(result)return 1;}
if(depth==1 && index==0 && mode!=2)M2C_FIELD(ctx,u8**,0x464)=p;
break;
case 17:
end=p+len;
while(p<end)if(func_020222d8(ctx,&p,depth+1,0,mode))return 1;
break;
default:
if(tag==160){end=p+len;while(p<end)if(func_020222d8(ctx,&p,depth+1,0,mode))return 1;}
else p+=len;
break;
}
*input=p;return 0;
}
/* Verify the RSA signature carried in the current TLS handshake message: exponentiate it with
 * the named public key, then check the recovered PKCS#1 v1.5 block (00 01 ff..ff 00 30 ...)
 * ends in the handshake digest. Returns 0 when it verifies, 2 when the key or signature is
 * missing or does not check out. */
s32 VerifyRsaSignature(void *arg0, void *arg1);
