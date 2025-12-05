#pragma once

#include "openfhe.h"


using namespace lbcrypto;



Ciphertext<DCRTPoly> distance(
    Ciphertext<DCRTPoly> a,
    Ciphertext<DCRTPoly> b,
    // Ciphertext<DCRTPoly> temp,
    const size_t vectorLength,
    KeyPair<DCRTPoly> keyPair,
    CryptoContext<DCRTPoly> cryptoContext
); 