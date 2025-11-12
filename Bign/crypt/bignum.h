#ifndef BIGNUM_H
#define BIGNUM_H

#include <cstdint>
#include <string>
#include <stdexcept>
#include "types.h"

struct bignum_st;
struct bignum_ctx;

class bignum_error : public std::runtime_error
{
public:
    explicit bignum_error(const std::string& str) : std::runtime_error(str) {}
};

class BigNumberContext
{
    bool started;
protected:
    bignum_ctx* pctx;
    bignum_ctx* operator=(bignum_ctx* pnew) { return pctx = pnew; }
public:
    BigNumberContext(bool dostart = false);
    ~BigNumberContext();
    void start();
    void end();

    operator bignum_ctx* () { return pctx; }
    bignum_ctx& operator*() { return *pctx; }
    bignum_ctx** operator&() { return &pctx; }
    bool operator!() { return (pctx == NULL); }
};

class BigNumber
{
public:
    BigNumber();
    BigNumber(BigNumber const& bn);
    BigNumber(bignum_st* a);
    BigNumber(uint32_t);
    BigNumber(BigNumberContext& ctx);
    ~BigNumber();

    void setUInt32(uint32_t);
    void setUInt64(uint64_t);
    uint32_t getUInt32();

    std::string toHex(size_t fill = 0) const;
    std::string toDec() const;
    void hex2BN(const char* string);
    void bin2BN(const uint8_t* data, int32_t size);
    uint32_t numBits() const;
    uint32_t numBytes() const;

    bool rand(int bits, int top, int bottom);
    bool rand(int bits);
    bool randRange(const BigNumber& range);
    void setFromHex(const std::string& hex);
    void setBytes(const uint8_t* from, size_t size);
    void setBytes(const bytearray& from);
    void setNegative(bool neg);
    bool expand(int w);
    bytearray toBytes() const;
    size_t toBytes(uint8_t* output) const;
    static BigNumber fromHex(const std::string& hex);
    static BigNumber fromBytes(const uint8_t* from, size_t size);
    static BigNumber fromBytes(const uint8_t* from, size_t size, BigNumberContext& ctx);
    static BigNumber fromBytes(const bytearray& from);
    static BigNumber fromBytes(const bytearray& from, BigNumberContext& ctx);
    BigNumber modExp(BigNumber const& a, BigNumber const& b);
    BigNumber modExp(BigNumber const& a, BigNumber const& b, BigNumberContext& ctx);
    BigNumber add(BigNumber const& a, BigNumberContext& ctx) const;
    BigNumber add(BigNumber const& a) const;
    BigNumber add(uint32_t w) const;
    BigNumber sub(BigNumber const& a) const;
    BigNumber sub(uint32_t w) const;
    BigNumber mul(BigNumber const& a, BigNumberContext& ctx) const;
    BigNumber sqr(BigNumberContext& ctx) const;
    BigNumber div(BigNumber const& a, BigNumberContext& ctx) const;
    BigNumber mod(BigNumber const& a, BigNumberContext& ctx) const;
    BigNumber nnmod(BigNumber const& a, BigNumberContext& ctx) const;
    BigNumber modMul(BigNumber const& a, const BigNumber& p, BigNumberContext& ctx) const;
    BigNumber modAdd(BigNumber const& a, const BigNumber& p, BigNumberContext& ctx) const;
    BigNumber modInv(const BigNumber& p, BigNumberContext& ctx) const;
    bool equal(const BigNumber& a) const;
    int compare(const BigNumber& a) const;

    bool isZero() const;
    bool isOne() const;
    bool isNegative() const;
    bool isBitSet(int n) const;
    bool isOdd() const;
    bool isWord(uint32_t w) const;
    int32_t getBytes(void);

    bool operator==(const BigNumber& a) const;

    BigNumber& operator=(BigNumber const& a);
    BigNumber operator+=(BigNumber const& a);
    BigNumber operator+(BigNumber const& a)
    {
        BigNumber t(*this);
        return t += a;
    }
    BigNumber operator-=(BigNumber const& a);
    BigNumber operator-(BigNumber const& a)
    {
        BigNumber t(*this);
        return t -= a;
    }
    BigNumber operator*=(BigNumber const& a);
    BigNumber operator*(BigNumber const& a)
    {
        BigNumber t(*this);
        return t *= a;
    }
    BigNumber operator/=(BigNumber const& a);
    BigNumber operator/(BigNumber const& a)
    {
        BigNumber t(*this);
        return t /= a;
    }
    BigNumber operator%=(BigNumber const& a);
    BigNumber operator%(BigNumber const& a)
    {
        BigNumber t(*this);
        return t %= a;
    }

    // In-place right-shift operator
    //
    // @param shift  The number of bits for the shift
    //
    // @return  Reference to this BigNum shifted right as specified
    BigNumber& operator>>=(uint32_t shift);

    //    // Right-shift operator
    //    //
    //    // @param shift  The number of bits for the shift
    //    //
    //    BigNumber operator>>(uint32_t shift) const;

        // In-place left-shift operator
        //
        // @param shift  The number of bits for the shift
        //
        // @return  Reference to this BigNum shifted left as specified
    BigNumber& operator<<=(uint32_t shift);
    //    // Left-shift operator
    //    //
    //    // @param shift  The number of bits for the shift
    //    //
    //    BigNumber operator<<(uint32_t shift) const;

    struct bignum_st* bn() { return _bn; }
    struct bignum_st* bn() const { return _bn; }

    operator bignum_st* () { return _bn; }
    operator bignum_st* () const { return _bn; }
    operator const bignum_st* () { return _bn; }
    bignum_st& operator*() { return *_bn; }
    bignum_st** operator&() { return &_bn; }
    bool operator!() { return (_bn == NULL); }

protected:
    struct bignum_st* _bn = nullptr;
    bool _gotfromctx = false;
};

#endif // BIGNUM_H
