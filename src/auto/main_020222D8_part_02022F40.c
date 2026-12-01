/* Split from main_020222D8.c; original range 0x02022F40–0x020232B8. */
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
void TlsProcessClientHello(void *channel,u8 *body) {
s32 MI_CpuCopy8(); void TlsRestoreSessionById(void *);
u32 sessionIdLen; u8 *cursor; u16 cipherSuite;
if(TlsIsSsl3Version(body[0],body[1])==0)return;
MI_CpuCopy8(body+2,(u8 *)channel+TLS_RANDOM_A,TLS_RANDOM_SIZE);
sessionIdLen=body[0x22];cursor=body+0x23;
if(sessionIdLen!=TLS_RANDOM_SIZE)M2C_FIELD(channel,u8 *,TLS_SESSION_CACHED)=0;
else {MI_CpuCopy8(cursor,(u8 *)channel+TLS_SESSION_ID,TLS_RANDOM_SIZE);TlsRestoreSessionById(channel);}
cursor+=sessionIdLen;
cipherSuite=TlsPickCipherSuite(cursor+2,((cursor[0]<<8)+cursor[1])/2,2);
M2C_FIELD(channel,u16 *,TLS_HASH_ALGORITHM)=cipherSuite;
if(cipherSuite)M2C_FIELD(channel,u8 *,TLS_STATE)=TLS_STATE_CLIENT_HELLO;
}

/* Decrypt one RSA block (the TLS premaster secret) with the CRT private key: exponentiate the
 * input modulo each prime, combine the two results with the Chinese Remainder Theorem and write
 * the 48-byte plaintext to out. */
void RsaCrtDecrypt(s32 out, s32 in, void *arg2) {
    s32 BoostThreadPriority(void);
    void RestoreThreadPriority(s32);
    s32 BigNumSign(u16 *, s32);
    void BigNumAdd(u16 *, u16 *, u16 *, s32);
    void BigNumNeg(u16 *, s32);
    void BigNumSub(u16 *, u16 *, u16 *, s32);
    void BigNumMul(u16 *, u16 *, u16 *, s32);
    void BigNumDivMod(u16 *, u16 *, u16 *, u16 *, s32, u16 *);
    void BigNumModPow(void *, void *, void *, s32, void *);
    void BigNumFromBytes(void *, void *, void *, s32);
    void BigNumToBytes(void *, void *, s32, s32);
    extern u32 gAlloc[];
    extern u32 gFree[];

    s32 limbs;
    u16 *base, *exp, *q, *m1, *m2, *mod, *result, *work;
    RsaCrtKey *key;
    s32 savedPriority, n, twiceN;

    if (arg2 == 0) return;
    key = (RsaCrtKey *)arg2;
    if (key->modulus.length == 0) return;
    n = key->modulus.length;
    twiceN = n * 2;
    {
        u32 ut;
        s32 sum;
        ut = (u32)twiceN;
        sum = twiceN + (s32)(ut >> 31);
        limbs = (sum >> 1) + 1;
    }
    base = (u16 *)((void *(*)(u32))gAlloc[0])((u32)(limbs * 0x14));
    if (base == 0) return;
    exp = base + limbs;
    q = exp + limbs;
    m1 = q + limbs;
    m2 = m1 + limbs;
    mod = m2 + limbs;
    result = mod + limbs;
    work = result + limbs;
    BigNumFromBytes(base, (void *)in, (void *)(s32)key->modulus.length, limbs);
    BigNumFromBytes(exp, (void *)key->dP.bytes, (void *)key->dP.length, limbs);
    BigNumFromBytes(mod, (void *)key->p.bytes, (void *)key->p.length, limbs);
    savedPriority = BoostThreadPriority();
    BigNumModPow(m1, base, exp, limbs, mod);
    BigNumFromBytes(exp, (void *)key->dQ.bytes, (void *)key->dQ.length, limbs);
    BigNumFromBytes(mod, (void *)key->q.bytes, (void *)key->q.length, limbs);
    BigNumModPow(m2, base, exp, limbs, mod);
    RestoreThreadPriority(savedPriority);
    BigNumSub(base, m1, m2, limbs);
    BigNumFromBytes(exp, (void *)key->qInv.bytes, (void *)key->qInv.length, limbs);
    BigNumMul(q, base, exp, limbs);
    BigNumFromBytes(exp, (void *)key->q.bytes, (void *)key->q.length, limbs);
    BigNumMul(base, q, exp, limbs);
    BigNumAdd(q, base, m2, limbs);
    BigNumFromBytes(exp, (void *)key->modulus.bytes, (void *)key->modulus.length, limbs);
    if (BigNumSign(q, limbs) < 0) {
        BigNumNeg(q, limbs);
        BigNumDivMod((u16 *)0, q, exp, result, limbs, work);
        BigNumSub(result, exp, result, limbs);
    } else {
        BigNumDivMod((u16 *)0, q, exp, result, limbs, work);
    }
    BigNumToBytes((void *)out, result, 0x30, limbs);
    ((void (*)(void *))gFree[0])((void *)base);
}

/* One 16-byte chunk of the SSLv3 master-secret PRF: hash the chunk label, the
 * master secret and both handshake randoms with SHA1, then hash the master
 * secret and that digest with MD5 into `out`. */
void TlsComputeMasterSecretChunk(s32 out,u8 *label,u8 *session) {
void MD5_Init(void *); void MD5_Update(void *,void *,s32); void MD5_Final(void *,s32);
void SHA1_Init(void *); void SHA1_Update(void *,void *,s32);void SHA1_Final(void *,void *);
s32 StringLength(void *);
u8 sha1[20];
SHA1_Init(session+TLS_SHA1_CTX);
SHA1_Update(session+TLS_SHA1_CTX,label,StringLength(label));
SHA1_Update(session+TLS_SHA1_CTX,session,TLS_MASTER_SECRET_SIZE);
SHA1_Update(session+TLS_SHA1_CTX,session+TLS_RANDOM_A,TLS_RANDOM_SIZE*2);
SHA1_Final(session+TLS_SHA1_CTX,sha1);
MD5_Init(session+TLS_MD5_CTX);
MD5_Update(session+TLS_MD5_CTX,session,TLS_MASTER_SECRET_SIZE);
MD5_Update(session+TLS_MD5_CTX,sha1,20);
MD5_Final(session+TLS_MD5_CTX,out);
}
#pragma scheduling off
s32 func_020222d8(void *ctx,u8 **input,s32 depth,s32 index,s32 mode);
/* Verify the RSA signature carried in the current TLS handshake message: exponentiate it with
 * the named public key, then check the recovered PKCS#1 v1.5 block (00 01 ff..ff 00 30 ...)
 * ends in the handshake digest. Returns 0 when it verifies, 2 when the key or signature is
 * missing or does not check out. */
s32 VerifyRsaSignature(void *arg0, void *arg1);
