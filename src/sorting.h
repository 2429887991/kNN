#pragma once

#include "openfhe.h"


using namespace lbcrypto;


Ciphertext<DCRTPoly> sort(
    Ciphertext<DCRTPoly> c,
    // Ciphertext<DCRTPoly> subMask,
    // Ciphertext<DCRTPoly> matrix,
    const size_t vectorLength,
    double leftBoundC,
    double rightBoundC,
    KeyPair<DCRTPoly> keyPair,
    CryptoContext<DCRTPoly> cryptoContext,
    int k,
    int tt
);


