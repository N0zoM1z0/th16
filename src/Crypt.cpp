#include <stdlib.h>
#include <string.h>

#include "Crypt.h"

// Each block is filled from both ends towards the middle: the first half of
// the ciphertext lands on every other byte from the end of the block, the
// second half on the bytes in between. A trailing partial block shorter
// than a quarter block, and an odd final byte, stay unencrypted.

// The block cursor stays in memory while end survives both half-block passes.
// Keep the remainder input separate from the selected unencrypted tail.
// See docs/knowledge/crypt-cursor-context.md.
// FUNCTION: TH16 0x402220
u8 *LTCG_FASTCALL zun_decrypt(u8 *data, i32 size, u8 key, u8 step, i32 block, i32 limit)
{
    i32 remainder = size % block;
    i32 tail;
    if (remainder < block / 4)
    {
        tail = remainder;
    }
    else
    {
        tail = 0;
    }
    u8 *volatile out = data;
    i32 copy_size = limit > size ? size : limit;
    u8 *tmp = (u8 *)malloc(copy_size);
    u8 *in = tmp;
    if (tmp == NULL)
    {
        return data;
    }
    i32 remaining = (size & ~1) - tail;
    memcpy(tmp, data, copy_size);

    while (remaining > 0 && limit > 0)
    {
        if (remaining < block)
        {
            block = remaining;
        }
        u8 *end = out + block;
        out = end;
        u8 *p = end - 1;
        for (i32 i = (block + 1) / 2; i > 0; i--)
        {
            *p = *in ^ key;
            p -= 2;
            key += step;
            in++;
        }
        p = end - 2;
        for (i32 i = block / 2; i > 0; i--)
        {
            *p = *in ^ key;
            p -= 2;
            key += step;
            in++;
        }
        remaining -= block;
        limit -= block;
    }
    free(tmp);
    return data;
}

// FUNCTION: TH16 0x402330
u8 *LTCG_FASTCALL zun_encrypt(u8 *data, i32 size, u8 key, u8 step, i32 block, i32 limit)
{
    i32 remainder = size % block;
    i32 tail;
    if (remainder < block / 4)
    {
        tail = remainder;
    }
    else
    {
        tail = 0;
    }
    u8 *out = data;
    i32 copy_size = limit > size ? size : limit;
    u8 *tmp = (u8 *)malloc(copy_size);
    u8 *volatile in = tmp;
    if (tmp == NULL)
    {
        return data;
    }
    i32 remaining = (size & ~1) - tail;
    memcpy(tmp, data, copy_size);

    while (remaining > 0 && limit > 0)
    {
        if (remaining < block)
        {
            block = remaining;
        }
        u8 *end = in + block;
        in = end;
        u8 *p = end - 1;
        for (i32 i = (block + 1) / 2; i > 0; i--)
        {
            *out = *p ^ key;
            p -= 2;
            key += step;
            out++;
        }
        p = end - 2;
        for (i32 i = block / 2; i > 0; i--)
        {
            *out = *p ^ key;
            p -= 2;
            key += step;
            out++;
        }
        remaining -= block;
        limit -= block;
    }
    free(tmp);
    return data;
}
