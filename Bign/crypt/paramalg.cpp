#include "paramalg.h"
#ifdef _DEBUG
#include <iostream>
#endif

BigNumber ParamAlg::mul(const BigNumber &x, const BigNumber &y, const BigNumber &R, BigNumberContext &ctx)
{
    BigNumber X = x;
    return X
        .mul(y, ctx)
        .mul(R, ctx)
        .add(x, ctx)
        .add(y, ctx);
}

BigNumber ParamAlg::mulMod(const BigNumber &x, const BigNumber &y, const BigNumber &R, const BigNumber &p, BigNumberContext &ctx)
{
    BigNumber t = ParamAlg::mul(x, y, R, ctx);
    return t.mod(p, ctx);
}

BigNumber ParamAlg::powMod(const BigNumber &x, const BigNumber &y, const BigNumber &R, const BigNumber &p, BigNumberContext &ctx)
{
    if (y.isZero()){
        return BigNumber(1);
    } else if (y.isOne()){
        return BigNumber(x);
    } else {
        BigNumber Ri = R;
        BigNumber X = x;
        return X
            .modMul(R, p, ctx)
            .add(1)
            .mod(p, ctx)
            .modExp(y, p, ctx)
            .sub(1)
            .modMul(Ri.modInv(p, ctx), p, ctx);
    }
}

BigNumber ParamAlg::modInv(const BigNumber &x, const BigNumber &R, const BigNumber &p, BigNumberContext &ctx)
{
    BigNumber d = p;
    return x
        .mul(R, ctx)
        .add(1)
        .mod(p, ctx)
        .modInv(p, ctx)
        .modMul(d.sub(x), p, ctx);
}
