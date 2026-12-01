/* Split from main_020222D8.c; original range 0x02022970–0x02022A78. */
#include "common.h"
static inline u32 CertificateTag(u8 tag) { return tag & 31; }
typedef struct CertificateTagBits { u8 number:5; u8 constructed:1; u8 category:2; } CertificateTagBits;

/* Verifies the signature carried in the current certificate: hash the handshake
 * messages it covers with the certificate's digest algorithm (MD5 or SHA1),
 * look the issuer's key up by name and check the signature with it.  Returns 0
 * when the chain checks out, otherwise the TLS_CERT_CHECK_* error bits. */
s32 TlsVerifyCertificateSignature(void *ctx) {
    void MD5_Init(void *);
    void MD5_Update(void *, void *, s32);
    void MD5_Final(void *, s32);
    void SHA1_Init(void *);
    void SHA1_Update(void *, void *, s32);
    void SHA1_Final(void *, void *);
    s32 FindNamedRsaKey(void *, void *);
    s32 VerifyRsaSignature(void *, void *);
    s32 errors;
    s32 t0, t1;
    register s32 key asm("r1");
    if (*(u8 *)((u8 *)ctx + TLS_CERT_DATE_VALID) != 0) {
        errors = 0;
    } else {
        errors = TLS_CERT_CHECK_DATE;
    }
    if (*(s32 *)((u8 *)ctx + TLS_CERT_KEY_ALGORITHM) == -1) {
        return errors | TLS_CERT_CHECK_NO_KEY;
    }
    switch (*(s32 *)((u8 *)ctx + TLS_CERT_SIGNATURE_ALGORITHM)) {
    case 3:
        MD5_Init((u8 *)ctx + TLS_MD5_CTX);
        t0 = *(s32 *)((u8 *)ctx + TLS_SIGNED_MESSAGE_START);
        MD5_Update((u8 *)ctx + TLS_MD5_CTX, (void *)t0, *(s32 *)((u8 *)ctx + TLS_SIGNED_MESSAGE_END) - t0);
        MD5_Final((u8 *)ctx + TLS_MD5_CTX, (s32)((u8 *)ctx + TLS_DIGEST));
        *(s32 *)((u8 *)ctx + TLS_DIGEST_LEN) = 0x10;
        break;
    case 4:
        SHA1_Init((u8 *)ctx + TLS_SHA1_CTX);
        t1 = *(s32 *)((u8 *)ctx + TLS_SIGNED_MESSAGE_START);
        SHA1_Update((u8 *)ctx + TLS_SHA1_CTX, (void *)t1, *(s32 *)((u8 *)ctx + TLS_SIGNED_MESSAGE_END) - t1);
        SHA1_Final((u8 *)ctx + TLS_SHA1_CTX, (u8 *)ctx + TLS_DIGEST);
        *(s32 *)((u8 *)ctx + TLS_DIGEST_LEN) = 0x14;
        break;
    default:
        return errors | TLS_CERT_CHECK_UNSUPPORTED;
    }
    key = FindNamedRsaKey(ctx, (u8 *)ctx + TLS_ISSUER_NAME);
    if (key == 0) {
        return errors | TLS_CERT_CHECK_NO_SIGNATURE;
    }
    return errors | VerifyRsaSignature(ctx, (void *)key);
}

/* Length of the name label starting at `p`: the bytes up to the next '.' or the
 * end of the string. */
s32 TlsLabelLength(s8 *p) {
    s8 *start = p;
    s32 c;
    while ((c = *p) != '.' && c != 0) p++;
    return p - start;
}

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
s32 VerifyRsaSignature(void *arg0, void *arg1);
