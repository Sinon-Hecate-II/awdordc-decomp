/* Split from main_020222D8.c; original range 0x020227C8–0x02022970. */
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
s32 func_020222d8(void *ctx,u8 **input,s32 depth,s32 index,s32 mode);
/* Verify the RSA signature carried in the current TLS handshake message: exponentiate it with
 * the named public key, then check the recovered PKCS#1 v1.5 block (00 01 ff..ff 00 30 ...)
 * ends in the handshake digest. Returns 0 when it verifies, 2 when the key or signature is
 * missing or does not check out. */
s32 VerifyRsaSignature(void *arg0, void *arg1) {
    extern u32 gAlloc[];
    extern u32 gFree[];
    void BigNumFromBytes(void *, void *, void *, s32);
    s32 BoostThreadPriority(void);
    void func_020269dc(void *, void *, s32, s32, void *);
    void RestoreThreadPriority(s32);
    void BigNumToBytes(void *, void *, s32, s32);
    s32 ByteCompareN(void *, void *, s32);
    NamedRsaKey *key;
    u8 *work;
    s32 limbs;
    u8 *sig;
    u8 *exp;
    u8 *mod;
    s32 savedPriority;
    s32 keyLen;
    s32 i;
    s32 length;
    key = (NamedRsaKey *)arg1;
    if (!*(u32 *)((u8 *)arg0 + TLS_SIGNATURE) || !*(u32 *)((u8 *)arg0 + TLS_SIGNATURE_LEN) ||
        !key->exponent || !key->exponentLength ||
        !key->modulus || !(length = key->modulusLength)) {
        return 2;
    }
    limbs = (length * 2) / 2;
    {
        void *(*alloc)(u32) = (void *(*)(u32))gAlloc[0];
        work = (u8 *)alloc((u32)(limbs * 8));
    }
    if (work == 0) {
        return 2;
    }
    sig = work + limbs * 2;
    exp = sig + limbs * 2;
    mod = exp + limbs * 2;
    BigNumFromBytes(sig, *(void **)((u8 *)arg0 + TLS_SIGNATURE), *(void **)((u8 *)arg0 + TLS_SIGNATURE_LEN), limbs);
    BigNumFromBytes(exp, key->exponent, (void *)key->exponentLength, limbs);
    BigNumFromBytes(mod, key->modulus, (void *)key->modulusLength, limbs);
    savedPriority = BoostThreadPriority();
    func_020269dc(work, sig, (s32)exp, limbs, mod);
    RestoreThreadPriority(savedPriority);
    BigNumToBytes(sig, work, key->modulusLength, limbs);
    savedPriority = work[limbs * 2];
    limbs = 0;
    if (savedPriority != 0 || sig[1] != 1) {
        limbs = 2;
        goto done;
    }
    keyLen = key->modulusLength;
    i = 2;
    while (i < keyLen) {
        if (sig[i] != 0xff) break;
        i++;
    }
    if (i + 1 >= keyLen) goto bad;
    if (sig[i] != 0 || sig[i + 1] != 0x30) goto bad;
    {
        s32 digestLen = *(s32 *)((u8 *)arg0 + TLS_DIGEST_LEN);
        if (!ByteCompareN((u8 *)arg0 + TLS_DIGEST, sig + keyLen - digestLen, digestLen)) goto done;
    }
bad:
    limbs = 2;
done:
    {
        void (*freefn)(void *) = (void (*)(void *))gFree[0];
        freefn(work);
    }
    return limbs;
}
