#ifndef _UTZ_COMMON_H_
#define _UTZ_COMMON_H_

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

inline void increment_modulo(int* value, int mod)
{
    *value = (*value + 1) % mod;
}

#endif // _UTZ_COMMON_H_
