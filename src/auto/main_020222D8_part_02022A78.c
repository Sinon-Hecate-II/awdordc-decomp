/* Split from main_020222D8.c; original range 0x02022A78–0x02022D08. */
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
s32 TlsMatchWildcardName(s8 *p,s8 *q) {
s32 a,b,c,d;
again:
while((d=*p++)==(c=*q++)) { if(d==0)return 0; }
if(c!=0x2a)return 1;
p--;a=TlsLabelLength(p);b=TlsLabelLength(q);
if(b>a)return 1;
p+=a-b;
goto again;
}
#pragma optimization_level reset
void TlsProcessCertificate(void *a, u8 *b) {
s32 func_020222d8(void *,u8 **,s32,s32,s32);
void GetRtcDate(s32 *);
s32 VerifyRsaSignature(void *,void *);
s32 date[4]; u8 low; s32 result; u32 remaining; s32 i; u8 *next; u32 n;
n=b[0]; remaining=b[1]; remaining=b[2]+(((n<<8)+remaining)<<8);b+=3;
M2C_FIELD(a,s32 *,0x45c)=-1;
GetRtcDate(date);
M2C_FIELD(a,s32 *,0x80c)=date[2]+((date[0]+2000<<16)+(date[1]<<8));
low=0;M2C_FIELD(a,u8 *,0x6b0)=low;
M2C_FIELD(a,s32 *,0x5a0)=low;M2C_FIELD(a,s32 *,0x594)=low;i=low;
do {
n=b[0];n=(n<<8)+b[1];n=(n<<8)+b[2];b+=3;
M2C_FIELD(a,s32 *,0x458)=-1;
M2C_FIELD(a,u8 *,0x5ad)=0;M2C_FIELD(a,u8 *,0x5ac)=0;M2C_FIELD(a,u8 *,0x5af)=0;M2C_FIELD(a,u8 *,0x6b0)=0;M2C_FIELD(a,u8 *,0x5b0)=0;M2C_FIELD(a,u8 *,0x7b0)=0;
M2C_FIELD(a,u8 **,0x804)=b;M2C_FIELD(a,u32 *,0x808)=n;
remaining-=n+3;
if(((s32 (*)(void *,u8 **,s32,s32,u8))func_020222d8)(a,&b,0,0,low)!=0 || M2C_FIELD(a,u32 *,0x594)<51 || M2C_FIELD(a,s32 *,0x5a0)==0){M2C_FIELD(a,u8 *,0x455)=9;return;}
result=TlsVerifyCertificateSignature(a);
if(i==0 && M2C_FIELD(a,s8 **,0x800)!=0 && TlsMatchWildcardName(M2C_FIELD(a,s8 **,0x800),(s8 *)a+0x7b0))result|=0x4000;
low=(u8)result;
if(low==1 && remaining){
next=b+3;M2C_FIELD(a,u8 *,0x5ad)=0;
if(func_020222d8(a,&next,0,0,2)){M2C_FIELD(a,u8 *,0x455)=9;return;}
result=(result&~255)|VerifyRsaSignature(a,(u8 *)a+0x480);
}
if(M2C_FIELD(a,s32 (**)(s32,void *,s32),0x810))result=M2C_FIELD(a,s32 (**)(s32,void *,s32),0x810)(result,a,i);
i++;
}while(low && result==0 && remaining && (low=1));
if(result==0)M2C_FIELD(a,u8 *,0x455)=3;else M2C_FIELD(a,u8 *,0x455)=9;
}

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
s32 func_020222d8(void *ctx,u8 **input,s32 depth,s32 index,s32 mode);
/* Verify the RSA signature carried in the current TLS handshake message: exponentiate it with
 * the named public key, then check the recovered PKCS#1 v1.5 block (00 01 ff..ff 00 30 ...)
 * ends in the handshake digest. Returns 0 when it verifies, 2 when the key or signature is
 * missing or does not check out. */
s32 VerifyRsaSignature(void *arg0, void *arg1);
