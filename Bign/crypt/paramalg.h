#ifndef PARAMALG_H
#define PARAMALG_H

#include "bignum.h"

struct ParamAlg
{
    static BigNumber mul(const BigNumber &x, const BigNumber &y, const BigNumber &R, BigNumberContext &ctx);
    static BigNumber mulMod(const BigNumber &x, const BigNumber &y, const BigNumber &R, const BigNumber &p, BigNumberContext &ctx);
    static BigNumber powMod(const BigNumber &x, const BigNumber &y, const BigNumber &R, const BigNumber &p, BigNumberContext &ctx);
    static BigNumber modInv(const BigNumber &x, const BigNumber &R, const BigNumber &p, BigNumberContext &ctx);
};

#endif // PARAMALG_H
