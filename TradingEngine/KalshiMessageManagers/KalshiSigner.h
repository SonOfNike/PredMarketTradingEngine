#pragma once

#include <string>
#include <openssl/pem.h>
#include <openssl/evp.h>
#include <openssl/rsa.h>
#include <openssl/bio.h>

class KalshiSigner {
public:
    static std::string sign_rsa_pss(const std::string& pem_path, const std::string& payload);

private:
    static std::string base64_encode(const unsigned char* input, size_t length);
};