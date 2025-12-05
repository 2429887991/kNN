#include "utils-eval.h"



Ciphertext<DCRTPoly> compare(
    const Ciphertext<DCRTPoly> &c1,
    const Ciphertext<DCRTPoly> &c2,
    const double a,
    const double b,
    const uint32_t degree,
    const double error
)
{
    return c1->GetCryptoContext()->EvalChebyshevFunction(
        [error](double x) -> double { 
            if      (x > error)   return 1;
            else if (x >= -error) return 0.5;
            else                  return 0;
        },
        c1 - c2,
        a, b, degree
    );
}


Ciphertext<DCRTPoly> equal(
    const Ciphertext<DCRTPoly> &c1,
    const Ciphertext<DCRTPoly> &c2,
    const double a,
    const double b,
    const uint32_t degree,
    const double error
)
{
    return c1->GetCryptoContext()->EvalChebyshevFunction(
        [error](double x) -> double { 
            if      (x > error)   return 0;
            else if (x >= -error) return 1.0;
            else                  return 0;
        },
        c1 - c2,
        a, b, degree
    );
}




Ciphertext<DCRTPoly> signAdv(
    Ciphertext<DCRTPoly> &c,
    const size_t dg,
    const size_t df
)
{
    // f3(x) = (35 x - 35 x^3 + 21 x^5 - 5 x^7) / 16
    std::vector<double> coeffF3 = {0, 35.0 / 16.0, 0, -35.0 / 16.0, 0, 21.0 / 16.0, 0, -5.0 / 16.0};
    std::vector<double> coeffF3_final = {0.5, 35.0 / 32.0, 0, -35.0 / 32.0, 0, 21.0 / 32.0, 0, -5.0 / 32.0};
    // g3(x) = (4589 x - 16577 x^3 + 25614 x^5 - 12860 x^7) / 1024
    std::vector<double> coeffG3 = {0, 4589.0 / 1024.0, 0, -16577.0 / 1024.0, 0, 25614.0 / 1024.0, 0, -12860.0 / 1024.0};

    for (size_t d = 0; d < dg; d++)
        c = c->GetCryptoContext()->EvalPolyLinear(c, coeffG3);
    for (size_t d = 0; d < df - 1; d++)
        c = c->GetCryptoContext()->EvalPolyLinear(c, coeffF3);
    c = c->GetCryptoContext()->EvalPolyLinear(c, coeffF3_final);
    return c;
}


Ciphertext<DCRTPoly> compareAdv(
    const Ciphertext<DCRTPoly> &c1,
    const Ciphertext<DCRTPoly> &c2,
    const size_t dg,
    const size_t df
)
{
    auto c = c1 - c2;
    return signAdv(c, dg, df);
}





Ciphertext<DCRTPoly> indicator(
    const Ciphertext<DCRTPoly> &c,
    const double a1,
    const double b1,
    const double a,
    const double b,
    const uint32_t degree
)
{
    return c->GetCryptoContext()->EvalChebyshevFunction(
        [a1,b1](double x) -> double {
            return (x < a1 || x > b1) ? 0 : 1; },
        c,
        a, b, degree
    );
    
}




