// BignumApplication_x64.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "crypt/bignum.h"
#include "crypt/paramalg.h"

int main()
{

    BigNumberContext ctx(true);

    const std::string s_hex = "8f6b3963f30e57a2d005fc3fbb362d11bf0ff8b5eb193f4adb9c1ab149d02f42ce6f8e52e07b4cd0082b2b4c1f6263dd4602bd9c709fc1127ae37f179ed805d4beac3cb21b053984006d803faebca61db63e9892a96bdb4f8199d96aeec8b9e02328439418d5352c8bcda51d5dc370382497139c21ac93ba773b5cf490b96696";

    BigNumber g = BigNumber::fromHex(s_hex);

    std::cout << "g==" << std::hex << g.toHex() << std::endl;

    const std::string k_hex = "a02137836586d2c00bececaf14d9729527644e46ce87ec3e612a712308eb8812";

    BigNumber k = BigNumber::fromHex(k_hex);

    std::cout << "k==" << std::hex << k.toHex() << std::endl;

    const std::string r_hex = "4868cd715a93c7494d08cc52815319d803c020064556d158dd7847984fcad551";
    BigNumber r = BigNumber::fromHex(r_hex);
    std::cout << "r==" << std::hex << r.toHex() << std::endl;

    const std::string p_hex = "b25207f15cf573d257fa92a2282d98302e9b438dcb903b13f71a4cb95464a8418927764d5e1bf301340860027553c72f5570544ae69357b8e24a436ff2d8b9186c6903f57eac082bb6447d5c918825dad946e2e4a9c4efe7a1be86f1fc0815dc3e0261668c929229dac07137ef1597c6f6a61f2ba4798e2d6ec3ca41ab1dc00d";
    BigNumber p = BigNumber::fromHex(p_hex);
    std::cout << "p==" << std::hex << p.toHex() << std::endl;

    //BigNumber t1 = ParamAlg::powMod(g, k, r, p, ctx);
    //std::cout << "t1==" << std::hex << t1.toHex() << std::endl;

    BigNumber Ri = r;
    BigNumber X = g;

    BigNumber X1 = X.modMul(r, p, ctx);
    std::cout << "X1==" << std::hex << X1.toHex() << std::endl;

    BigNumber X2 = X1.add(1);
    std::cout << "X2==" << std::hex << X2.toHex() << std::endl;

    BigNumber X3 = X2.mod(p, ctx);
    std::cout << "X3==" << std::hex << X3.toHex() << std::endl;

    BigNumber X4 = X3.modExp(k, p, ctx);
    std::cout << "X4==" << std::hex << X4.toHex() << std::endl;

    std::cout << "Hello World!\n";
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
