#include "sorting.h"
#include "utils-basics.h"
#include "utils-eval.h"
#include "utils-matrices.h"
#include "utils-ptxt.h"

#include <cassert>
#include <omp.h>





Ciphertext<DCRTPoly> sort(
    Ciphertext<DCRTPoly> c,
    const size_t vectorLength,
    double leftBoundC,
    double rightBoundC,
     KeyPair<DCRTPoly> keyPair,
    CryptoContext<DCRTPoly> cryptoContext,
    int k,
    int tt
)
{
    Ciphertext<DCRTPoly> VR = replicateRow(transposeColumn(c, vectorLength, true), vectorLength);
    Ciphertext<DCRTPoly> VC = replicateColumn(c, vectorLength);




    Ciphertext<DCRTPoly> C = compare(
        VR,VC,
        -1, 1 , 
        196,
        0.0001
    );


    Ciphertext<DCRTPoly> R = sumRows(C, vectorLength);
    
    R=R+0.5;





    Ciphertext<DCRTPoly> M = indicator(
        R,
        0.5+k, 0.5+tt+k,
        -1.0 * vectorLength, 1.0 * vectorLength,
        196
    );



     return M;
}