#include "bignum.h"

#include "bn.h"
#include <cstring>
#include <iostream>
#include <algorithm>
#include <memory>
#include <time.h>
#include "random_c.h"
#include "strutils.h"
#ifdef _DEBUG
#include <iostream>
#endif


BigNumberContext::BigNumberContext(bool dostart)
    : started(false)
{
    pctx = BN_CTX_new();
    if (pctx == NULL)
        throw bignum_error("BigNumberCTX : BN_CTX_new() returned NULL");
    if (dostart)
        start();
}


BigNumberContext::~BigNumberContext()
{
    if (pctx != NULL) {
        if (started)
            end();
        BN_CTX_free(pctx);
    }
}

void BigNumberContext::start()
{
    BN_CTX_start(pctx);
    started = true;
}

void BigNumberContext::end()
{
    BN_CTX_end(pctx);
    started = false;
}

BigNumber::BigNumber()
    : _bn(BN_new())
    , _gotfromctx(false)
{
}

BigNumber::BigNumber(BigNumber const& bigNum)
    : _bn(BN_dup(bigNum._bn))
    , _gotfromctx(false)
{
}

BigNumber::BigNumber(bignum_st* a)
    : _bn(a)
    , _gotfromctx(false)
{
}

BigNumber::BigNumber(uint32_t val)
    : _bn(BN_new())
    , _gotfromctx(false)
{
    setUInt32(val);
}

BigNumber::BigNumber(BigNumberContext& ctx)
    : _bn(BN_CTX_get(ctx))
    , _gotfromctx(true)
{
}

BigNumber::~BigNumber()
{
    if (!_gotfromctx)
        BN_free(_bn);
}

void BigNumber::setUInt32(uint32_t val)
{
    BN_set_word(_bn, val);
}
void BigNumber::setUInt64(uint64_t val)
{
    setUInt32((uint32_t)(val >> 32));
    BN_lshift(_bn, _bn, 32);
    setUInt32((uint32_t)(val & 0xFFFFFFFF));
}
uint32_t BigNumber::getUInt32()
{
    return (uint32_t)BN_get_word(_bn);
}

std::string BigNumber::toHex(size_t fill) const
{
    char* ch = BN_bn2hex(_bn);
    std::string ret = ch;
    while (fill > ret.length())
        ret = "0" + ret;
    OPENSSL_free(ch);
    return to_lower(ret);
}
std::string BigNumber::toDec() const
{
    char* ch = BN_bn2dec(_bn);
    std::string ret = ch;
    OPENSSL_free(ch);
    return ret;
}
void BigNumber::hex2BN(char const* str)
{
    BN_hex2bn(&_bn, str);
}
void BigNumber::bin2BN(const uint8_t* data, int32_t size)
{
    uint8_t* array = new uint8_t[size];

    for (int32_t i = 0; i < size; i++)
        array[i] = data[size - 1 - i];

    BN_bin2bn(array, size, _bn);

    delete[] array;
}

uint32_t BigNumber::numBits() const
{
    return (uint32_t)BN_num_bits(_bn);
}

uint32_t BigNumber::numBytes() const
{
    return (uint32_t)(numBits() + 7) / 8;
}

bool BigNumber::rand(int bits, int top, int bottom)
{
    return BN_rand(_bn, bits, top, bottom) == 1;
}

bool BigNumber::rand(int bits)
{
    return rand(bits, -1, 0);
}

bool BigNumber::randRange(const BigNumber& range)
{
    return BN_rand_range(_bn, range._bn);
}

void BigNumber::setFromHex(const std::string& hex)
{
    BN_hex2bn(&_bn, hex.size() % 2 == 1 ? std::string("0" + hex).c_str() : hex.c_str());
}

void BigNumber::setNegative(bool neg)
{
    BN_set_negative(_bn, neg ? 1 : 0);
}

bool BigNumber::expand(int w)
{
    if (w <= _bn->dmax)
        return true;
    bignum_st* r = bn_expand2(_bn, w);
    if (r == nullptr)
        return false;
    _bn = r;
    return true;
}

bytearray BigNumber::toBytes() const
{
    bytearray ret(toBytes(nullptr));
    BN_bn2bin(_bn, ret.data());
    return ret;
}

size_t BigNumber::toBytes(uint8_t* output) const
{
    size_t ret = (size_t)BN_num_bytes(_bn);
    if (output) {
        BN_bn2bin(_bn, output);
    }
    return ret;
}

BigNumber BigNumber::fromHex(const std::string& hex)
{
    BigNumber ret;
    BN_hex2bn(&ret._bn, hex.c_str());
    return ret;
}

void BigNumber::setBytes(const uint8_t* from, size_t size)
{
    while (*from == 0 && size > 0) {
        from++; size--;
    }
    if (size) {
        BN_bin2bn(from, (int)size, _bn);
    }
    else {
        BN_set_word(_bn, 0);
    }
}

void BigNumber::setBytes(const bytearray& from)
{
    return setBytes(from.data(), from.size());
}

BigNumber BigNumber::fromBytes(const uint8_t* from, size_t size)
{
    BigNumber ret;
    ret.setBytes(from, size);
    return ret;
}

BigNumber BigNumber::fromBytes(const uint8_t* from, size_t size, BigNumberContext& ctx)
{
    BigNumber ret(ctx);
    ret.setBytes(from, size);
    return ret;
}

BigNumber BigNumber::fromBytes(const bytearray& from)
{
    return fromBytes(from.data(), from.size());
}

BigNumber BigNumber::fromBytes(const bytearray& from, BigNumberContext& ctx)
{
    return fromBytes(from.data(), from.size(), ctx);
}

BigNumber BigNumber::modExp(BigNumber const& bn1, BigNumber const& bn2)
{
    BigNumber ret;
    BigNumberContext ctx;
    BN_mod_exp(ret._bn, _bn, bn1._bn, bn2._bn, ctx);
    return ret;
}

BigNumber BigNumber::modExp(const BigNumber& a, const BigNumber& b, BigNumberContext& ctx)
{
    BigNumber ret(ctx);
    BN_mod_exp(ret._bn, _bn, a._bn, b._bn, ctx);
    std::cout << "ret==" << std::hex << ret.toHex() << std::endl;
    return ret;
}

BigNumber BigNumber::add(const BigNumber& a, BigNumberContext& ctx) const
{
    BigNumber ret(ctx);
    BN_uadd(ret._bn, _bn, a._bn);
    return ret;
}

BigNumber BigNumber::add(const BigNumber& a) const
{
    BN_add(_bn, _bn, a._bn);
    return *this;
}

BigNumber BigNumber::add(uint32_t w) const
{
    BN_add_word(_bn, w);
    return *this;
}

BigNumber BigNumber::sub(const BigNumber& a) const
{
    BN_sub(_bn, _bn, a._bn);
    return *this;
}

BigNumber BigNumber::sub(uint32_t w) const
{
    BN_sub_word(_bn, w);
    return *this;
}

BigNumber BigNumber::mul(const BigNumber& a, BigNumberContext& ctx) const
{
    BigNumber ret(ctx);
    BN_mul(ret._bn, _bn, a._bn, ctx);
    return ret;
}

BigNumber BigNumber::sqr(BigNumberContext& ctx) const
{
    BigNumber ret(ctx);
    BN_sqr(ret._bn, _bn, ctx);
    return ret;
}

BigNumber BigNumber::div(const BigNumber& a, BigNumberContext& ctx) const
{
    BN_div(_bn, nullptr, _bn, a._bn, ctx);
    return *this;
}

BigNumber BigNumber::mod(const BigNumber& a, BigNumberContext& ctx) const
{
    BN_mod(_bn, _bn, a._bn, ctx);
    return *this;
}

BigNumber BigNumber::nnmod(const BigNumber& a, BigNumberContext& ctx) const
{
    BN_nnmod(_bn, _bn, a._bn, ctx);
    return *this;
}

BigNumber BigNumber::modMul(const BigNumber& a, const BigNumber& p, BigNumberContext& ctx) const
{
    BN_mod_mul(_bn, _bn, a._bn, p._bn, ctx);
    return *this;
}

BigNumber BigNumber::modAdd(const BigNumber& a, const BigNumber& p, BigNumberContext& ctx) const
{
    BN_mod_add(_bn, _bn, a._bn, p._bn, ctx);
    return *this;
}

BigNumber BigNumber::modInv(const BigNumber& p, BigNumberContext& ctx) const
{
    BN_mod_inverse(_bn, _bn, p._bn, ctx);
    return *this;
}

bool BigNumber::equal(const BigNumber& a) const
{
    return BN_cmp(_bn, a._bn) == 0;
}

int BigNumber::compare(const BigNumber& a) const
{
    return BN_ucmp(_bn, a._bn);
}

bool BigNumber::isBitSet(int n) const
{
    return BN_is_bit_set(_bn, n) == 1;
}

bool BigNumber::isOdd() const
{
    return BN_is_odd(_bn) == 1;
}

bool BigNumber::isWord(uint32_t w) const
{
    return BN_is_word(_bn, w) == 1;
}

bool BigNumber::isZero() const
{
    return BN_is_zero(_bn);
}

bool BigNumber::isOne() const
{
    return BN_is_one(_bn);
}

bool BigNumber::isNegative() const
{
    return BN_is_negative(_bn);
}
int32_t BigNumber::getBytes(void)
{
    return BN_num_bytes(_bn);
}

bool BigNumber::operator==(const BigNumber& a) const
{
    return BN_cmp(_bn, a._bn) == 0;
}

BigNumber& BigNumber::operator=(BigNumber const& a)
{
    if (this == &a)
        return *this;

    BN_copy(_bn, a._bn);
    return *this;
}
BigNumber BigNumber::operator+=(BigNumber const& a)
{
    BN_uadd(_bn, _bn, a._bn);
    return *this;
}
BigNumber BigNumber::operator-=(BigNumber const& a)
{
    BN_usub(_bn, _bn, a._bn);
    return *this;
}
BigNumber BigNumber::operator*=(BigNumber const& a)
{
    BigNumberContext ctx;
    BN_mul(_bn, _bn, a._bn, ctx);

    return *this;
}
BigNumber BigNumber::operator/=(BigNumber const& a)
{
    BigNumberContext ctx;
    BN_div(_bn, nullptr, _bn, a._bn, ctx);
    return *this;
}
BigNumber BigNumber::operator%=(BigNumber const& a)
{
    BigNumberContext ctx;
    BN_mod(_bn, _bn, a._bn, ctx);
    return *this;
}
BigNumber& BigNumber::operator>>=(uint32_t shift)
{
    BN_rshift(_bn, _bn, shift);
    return *this;
}

BigNumber& BigNumber::operator<<=(uint32_t shift)
{
    BN_lshift(_bn, _bn, shift);
    return *this;
}
/*
BIGNUM* bn_expand2(BIGNUM* b, int words) {
    if (words > b->dmax) {
        BN_ULONG* a = (BN_ULONG*)OPENSSL_malloc(sizeof(BN_ULONG) * words);
        if (a == NULL)
            return NULL;

        if (b->d != NULL) {
            memcpy(a, b->d, sizeof(BN_ULONG) * b->top);
            OPENSSL_free(b->d);
        }

        b->d = a;
        b->dmax = words;
    }
    return b;
}*/