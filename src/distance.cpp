#include "distance.h"
#include "utils-basics.h"
#include "utils-eval.h"
#include "utils-matrices.h"
#include "utils-ptxt.h"

#include <cassert>
#include <omp.h>

Ciphertext<DCRTPoly> distance(
    Ciphertext<DCRTPoly> a,
    Ciphertext<DCRTPoly> b,
    // Ciphertext<DCRTPoly> temp,
    const size_t vectorLength,
    KeyPair<DCRTPoly> keyPair,
    CryptoContext<DCRTPoly> cryptoContext
) { 
    Ciphertext<DCRTPoly> c1=a-b;
    Ciphertext<DCRTPoly> c2=cryptoContext->EvalMult(c1,c1);


    std::vector<double> Mask(128*128);
    for(size_t i=0;i<128 ; i++){
       Mask[i*128]=1;
    }

    Plaintext MA;
    MA = cryptoContext->MakeCKKSPackedPlaintext(Mask);
    c1=sumColumns(c2, vectorLength);

    c1 = cryptoContext->EvalMult(c1, MA);
    c1 = c1*0.005;


    return c1;
}