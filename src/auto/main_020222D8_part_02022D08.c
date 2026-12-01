/* Split from main_020222D8.c; original range 0x02022D08–0x02022E78. */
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
void TlsProcessServerHello(s32 channel, u8 *body) {
    void TlsSessionCacheDiscard(s32);
    s32 hadCachedSession, sessionIdLen;

    MI_CpuCopy8(body + 2, channel + TLS_RANDOM_B, 0x20);
    hadCachedSession = M2C_FIELD(channel, u8 *, TLS_SESSION_CACHED);
    sessionIdLen = body[0x22];
    body += 0x23;
    if (hadCachedSession && sessionIdLen == 0x20 && !ByteCompareN(channel + TLS_SESSION_ID, body, 0x20)) M2C_FIELD(channel, u8 *, TLS_SESSION_RESUMED) = 1;
    else {
        if (hadCachedSession) TlsSessionCacheDiscard(channel);
        if (!sessionIdLen) M2C_FIELD(channel, u8 *, TLS_SESSION_CACHED) = 0;
        else {MI_CpuCopy8(body, channel + TLS_SESSION_ID, 0x20);M2C_FIELD(channel, u8 *, TLS_SESSION_CACHED) = 1;}
        M2C_FIELD(channel, u8 *, TLS_SESSION_RESUMED) = 0;
    }
    M2C_FIELD(channel, u16 *, TLS_HASH_ALGORITHM) = (body[sessionIdLen] << 8) + (body + sessionIdLen)[1];
    M2C_FIELD(channel, u8 *, TLS_STATE) = 2;
}
#pragma opt_propagation reset
/* Returns 1 when the cipher suite list the peer offered (`count` entries of
 * `entrySize` bytes holding big-endian suite ids) contains `suite`; SSLv2 lists
 * use 3-byte entries, later versions 2. */
s32 TlsListContainsSuite(u8 *list, s32 count, s32 entrySize, s32 suite) {
    s32 i, value;
    for (i = 0; i < count; i++, list += entrySize) {
        value = list[0];
        value = (value << 8) + list[1];
        if (entrySize == 3) value = list[2] + (value << 8);
        if (value == suite) return 1;
    }
    return 0;
}

/* Picks the first cipher suite this build prefers (gTlsCipherSuites) that the
 * peer's offered list, `count` entries of `stride` bytes each, also contains;
 * returns the chosen suite (which the handshake then records as its hash
 * algorithm) or 0 when none of the preferred suites is offered. */
s32 TlsPickCipherSuite(u8 *list,s32 count,s32 stride) {
extern u16 gTlsCipherSuites[];
u32 i=0;
do {
if(TlsListContainsSuite(list,count,stride,gTlsCipherSuites[i]))return gTlsCipherSuites[i];
i++;
}while(i<2);
return 0;
}

/* Returns 1 when the handshake's record version (its major and minor bytes) is
 * SSL 3.0 or a TLS version after it, i.e. major version 3. */
s32 TlsIsSsl3Version(s32 majorVersion, s32 minorVersion) {
    if (majorVersion == TLS_PROTOCOL_MAJOR_SSL3) {
        return 1;
    }
    return 0;
}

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
