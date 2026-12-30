/* SPDX-License-Identifier: GPL-3.0-only */
#include <math.h>
#include <stdint.h>
#include <stdio.h>

float d8_test_exp2_cr(float x);
float d8_test_fraction(float x);

static uint32_t ordered(float x)
{
    union { float f; uint32_t u; } v;
    v.f = x;
    return (v.u & 0x80000000u) ? ~v.u : (v.u | 0x80000000u);
}

static int check_fraction(float x)
{
    union { float f; uint32_t u; } expected, actual;
    if (x < -126.0f) x = -126.0f;
    if (x > 127.0f) x = 127.0f;
    int n = (int)floorf(x + 0.5f);
    expected.f = x - (float)n;
    actual.f = d8_test_fraction(x);
    if (expected.u != actual.u) {
        printf("FAIL: fraction(% .9g): got %08x, expected %08x\\n",
               (double)x, actual.u, expected.u);
        return 1;
    }
    return 0;
}

static int check(float x)
{
    float actual = d8_test_exp2_cr(x);
    float input = x < -126.0f ? -127.0f : (x > 127.0f ? 127.0f : x);
    float expected = x < -126.0f ? 0.0f : exp2f(input);
    uint32_t a = ordered(actual), e = ordered(expected);
    uint32_t distance = a > e ? a - e : e - a;
    if (distance > 1u) {
        printf("FAIL: exp2(% .9g): got % .9g, expected % .9g (ULP distance %u)\n",
               (double)x, (double)actual, (double)expected, distance);
        return 1;
    }
    return 0;
}

int main(void)
{
    static const float edges[] = {
        -200.0f, -126.00001f, -126.0f, -125.99999f, -100.5f,
        -2.5f, -1.5f, -0.5f, -0.0f, 0.0f, 0.5f, 1.5f, 2.5f,
        63.5f, 126.5f, 127.0f, 127.00001f, 200.0f
    };
    uint32_t state = 0x8086a5u;
    unsigned i;
    for (i = 0; i < sizeof(edges) / sizeof(edges[0]); ++i)
        if (check(edges[i]) || check_fraction(edges[i])) return 1;
    for (i = 0; i < 100000u; ++i) {
        float x;
        state = state * 1664525u + 1013904223u;
        x = -126.0f + (float)(state >> 8) * (253.0f / 16777215.0f);
        if (check(x) || check_fraction(x)) return 1;
    }
    puts("8W8 exp2 rounding and exact fractional reduction: boundaries and 100000 values passed");
    return 0;
}
