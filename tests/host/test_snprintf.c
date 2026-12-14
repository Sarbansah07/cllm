/*
 * Host-side unit tests for the kernel's snprintf/vsnprintf (src/string.c).
 *
 * Build with -fno-builtin so the compiler does not fold the calls using the
 * host libc's semantics; the kernel implementation is what gets exercised.
 */

#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <limits.h>
#include "string.h"

static int passed = 0;
static int failed = 0;

static void check(const char* name, const char* got, int got_ret,
                  const char* want) {
    int want_ret = (int)strlen(want);
    if (strcmp(got, want) == 0 && got_ret == want_ret) {
        printf("  %-40s PASS\n", name);
        passed++;
    } else {
        printf("  %-40s FAIL: got \"%s\" (%d), want \"%s\" (%d)\n",
               name, got, got_ret, want, want_ret);
        failed++;
    }
}

#define CHECK(want, ...) do { \
    char buf_[128]; \
    int ret_ = snprintf(buf_, sizeof(buf_), __VA_ARGS__); \
    check(#__VA_ARGS__, buf_, ret_, want); \
} while (0)

int main(void) {
    printf("snprintf unit tests\n");
    printf("===================\n");

    // Basic conversions
    CHECK("hello world", "hello %s", "world");
    CHECK("(null)", "%s", (const char*)NULL);
    CHECK("42 -42 7", "%d %i %u", 42, -42, 7u);
    CHECK("ff FF 17", "%x %X %o", 255u, 255u, 15u);
    CHECK("abc", "%c%c%c", 'a', 'b', 'c');
    CHECK("100%", "%d%%", 100);
    CHECK("-2147483648", "%d", INT_MIN);
    CHECK("4294967295", "%u", UINT_MAX);

    // Length modifiers
    CHECK("1234567890", "%lld", 1234567890LL);
    CHECK("-9223372036854775808", "%lld", LLONG_MIN);
    CHECK("9223372036854775807", "%lld", LLONG_MAX);
    CHECK("18446744073709551615", "%llu", ULLONG_MAX);
    CHECK("123456789abcdef0", "%llx", 0x123456789abcdef0ULL);
    CHECK("-5 6", "%ld %lu", -5L, 6UL);
    CHECK("12345", "%zu", (size_t)12345);
    CHECK("255 -1", "%hhu %hd", 0x1FF, 0xFFFF);

    // Width, zero padding, justification
    CHECK("0806", "%04x", 0x806u);
    CHECK("0800", "%04x", 0x800u);
    CHECK("00000000deadbeef", "%016llx", 0xdeadbeefULL);
    CHECK("chatcmpl-0000000000000001", "%s-%016llx", "chatcmpl", 1ULL);
    CHECK("0000002a", "%08x", 42u);
    CHECK("   42", "%5d", 42);
    CHECK("42   |", "%-5d|", 42);
    CHECK("-0042", "%05d", -42);
    CHECK("  -42", "%5d", -42);
    CHECK("+7", "%+d", 7);
    CHECK("   ab", "%5s", "ab");
    CHECK("ab   |", "%-5s|", "ab");
    CHECK("x    |", "%-5c|", 'x');
    CHECK("   12", "%*d", 5, 12);

    // Precision and alternate form
    CHECK("00042", "%.5d", 42);
    CHECK("hel", "%.3s", "hello");
    CHECK("0x1f", "%#x", 31u);
    CHECK("0", "%#x", 0u);

    // Unsupported conversions are emitted literally without consuming args
    CHECK("%q 5", "%q %d", 5);
    CHECK("end%", "end%");

    // Truncation: return value is the untruncated length
    {
        char small[6];
        int ret = snprintf(small, sizeof(small), "%lld", 1234567890LL);
        if (strcmp(small, "12345") == 0 && ret == 10) {
            printf("  %-40s PASS\n", "truncation keeps NUL and full length");
            passed++;
        } else {
            printf("  %-40s FAIL: got \"%s\" (%d)\n",
                   "truncation keeps NUL and full length", small, ret);
            failed++;
        }
    }

    printf("===================\n");
    printf("Results: %d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
