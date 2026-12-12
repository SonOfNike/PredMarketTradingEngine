#include "KalshiSigner.h"
#include <iostream>
#include <vector>

std::string KalshiSigner::sign_rsa_pss(const std::string& pem_path, const std::string& payload) {
    BIO* bio = BIO_new_file(pem_path.c_str(), "r");
    if (!bio) {
        std::cerr << "[SIGN ERROR] Could not open PEM key file at path: " << pem_path << "\n";
        return "";
    }

    EVP_PKEY* pkey = PEM_read_bio_PrivateKey(bio, nullptr, nullptr, nullptr);
    BIO_free(bio);
    if (!pkey) {
        std::cerr << "[SIGN ERROR] Failed to parse private key from PEM file.\n";
        return "";
    }

    EVP_MD_CTX* ctx = EVP_MD_CTX_new();
    EVP_PKEY_CTX* pkey_ctx = nullptr;
    std::string signature_base64;

    if (EVP_DigestSignInit(ctx, &pkey_ctx, EVP_sha256(), nullptr, pkey) <= 0) {
        std::cerr << "[SIGN ERROR] EVP_DigestSignInit failed.\n";
    } else {
        // Set PSS Padding, Salt Length = 32 (digest length), and MGF1 = SHA256
        EVP_PKEY_CTX_set_rsa_padding(pkey_ctx, RSA_PKCS1_PSS_PADDING);
        EVP_PKEY_CTX_set_rsa_pss_saltlen(pkey_ctx, RSA_PSS_SALTLEN_DIGEST);
        EVP_PKEY_CTX_set_rsa_mgf1_md(pkey_ctx, EVP_sha256());

        if (EVP_DigestSignUpdate(ctx, payload.c_str(), payload.size()) <= 0) {
            std::cerr << "[SIGN ERROR] EVP_DigestSignUpdate failed.\n";
        } else {
            size_t sig_len = 0;
            EVP_DigestSignFinal(ctx, nullptr, &sig_len); // Get signature size
            
            std::vector<unsigned char> sig(sig_len);
            if (EVP_DigestSignFinal(ctx, sig.data(), &sig_len) <= 0) {
                std::cerr << "[SIGN ERROR] EVP_DigestSignFinal failed.\n";
            } else {
                signature_base64 = base64_encode(sig.data(), sig_len);
            }
        }
    }

    EVP_MD_CTX_free(ctx);
    EVP_PKEY_free(pkey);

    if (signature_base64.empty()) {
        std::cerr << "[SIGN ERROR] Signature generation resulted in empty string.\n";
    }

    return signature_base64;
}

std::string KalshiSigner::base64_encode(const unsigned char* input, size_t length) {
    BIO* bmem = BIO_new(BIO_s_mem());
    BIO* b64 = BIO_new(BIO_f_base64());
    // NO_NL is mandatory so OpenSSL doesn't append '\n' characters inside the signature string
    BIO_set_flags(b64, BIO_FLAGS_BASE64_NO_NL);
    BIO* push = BIO_push(b64, bmem);

    BIO_write(push, input, static_cast<int>(length));
    BIO_flush(push);

    BUF_MEM* bptr;
    BIO_get_mem_ptr(push, &bptr);

    std::string result(bptr->data, bptr->length);
    BIO_free_all(push);
    return result;
}