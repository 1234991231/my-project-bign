#include "random_c.h"
#ifdef _WIN32
#include <windows.h>
#else
#include <stdio.h>
#endif
extern "C"
{
int rand_bytes(unsigned char *buf, int len)
{
    int ret = 0;
#ifdef _WIN32
    HCRYPTPROV hProvider = 0;
    if (CryptAcquireContext(&hProvider, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT)) {
        if (CryptGenRandom(hProvider, len, buf) != 0) {
            ret = 1;
        }
        CryptReleaseContext(hProvider, 0);
    }
#else
    const char* randomfiles[] = { "/dev/urandom","/dev/random","/dev/srandom" };
    FILE* fd;
    int i, n = 0, count = sizeof(randomfiles) / sizeof(randomfiles[0]);
    for (i = 0; i < count; i++) {
        if ((fd = fopen(randomfiles[i], "r"))) {
            size_t r;
            do {
                r = fread(buf + n, 1, len - n, fd);
                if (r > 0)
                    n += r;
            } while (n < len);
            fclose(fd);
            ret = 1;
            break;
        }
    }
#endif
    return ret;
}
}
