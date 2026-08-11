/*
 * Copyright (C) 2019-2025 by Sukchan Lee <acetcom@gmail.com>
 *
 * This file is part of Open5GS.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

/*
 * HMAC test vectors from RFC 2202 (HMAC-SHA-1) and
 * RFC 4231 (HMAC-SHA-224/256/384/512).
 */

#include "ogs-crypt.h"
#include "core/abts.h"

#define MAX_KEY_SIZE 131
#define MAX_MESSAGE_SIZE 54

typedef struct hmac_test_s {
    uint8_t key[MAX_KEY_SIZE];
    uint32_t key_size;
    uint8_t message[MAX_MESSAGE_SIZE];
    uint32_t message_size;

    const char *sha1;
    const char *sha224;
    const char *sha256;
    const char *sha384;
    const char *sha512;
} hmac_test_t;

/* RFC 4231 test case 1 and RFC 2202 test case 1 */
static hmac_test_t test_case1 = {
    .key = {
        0x0b,0x0b,0x0b,0x0b,0x0b,0x0b,0x0b,0x0b,0x0b,0x0b,
        0x0b,0x0b,0x0b,0x0b,0x0b,0x0b,0x0b,0x0b,0x0b,0x0b
    },
    .key_size = 20,
    .message = "Hi There",
    .message_size = 8,

    .sha1 = "b617318655057264e28bc0b6fb378c8ef146be00",
    .sha224 = "896fb1128abbdf196832107cd49df33f47b4b1169912ba4f53684b22",
    .sha256 = "b0344c61d8db38535ca8afceaf0bf12b881dc200c9833da726e9376c2e32"
              "cff7",
    .sha384 = "afd03944d84895626b0825f4ab46907f15f9dadbe4101ec682aa034c7ceb"
              "c59cfaea9ea9076ede7f4af152e8b2fa9cb6",
    .sha512 = "87aa7cdea5ef619d4ff0b4241a1d6cb02379f4e2ce4ec2787ad0b30545e1"
              "7cdedaa833b7d6b8a702038b274eaea3f4e4be9d914eeb61f1702e696c20"
              "3a126854",
};

/* RFC 4231 test case 2 and RFC 2202 test case 2 */
static hmac_test_t test_case2 = {
    .key = "Jefe",
    .key_size = 4,
    .message = "what do ya want for nothing?",
    .message_size = 28,

    .sha1 = "effcdf6ae5eb2fa2d27416d5f184df9c259a7c79",
    .sha224 = "a30e01098bc6dbbf45690f3a7e9e6d0f8bbea2a39e6148008fd05e44",
    .sha256 = "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec"
              "3843",
    .sha384 = "af45d2e376484031617f78d2b58a6b1b9c7ef464f5a01b47e42ec3736322"
              "445e8e2240ca5e69e2c78b3239ecfab21649",
    .sha512 = "164b7a7bfcf819e2e395fbe73b56e0a387bd64222e831fd610270cd7ea25"
              "05549758bf75c05a994a6d034f65f8f0e6fdcaeab1a34d4a6b4b636e070a"
              "38bce737",
};

/* RFC 4231 test case 4 and RFC 2202 test case 4 */
static hmac_test_t test_case4 = {
    .key = {
        0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0a,
        0x0b,0x0c,0x0d,0x0e,0x0f,0x10,0x11,0x12,0x13,0x14,
        0x15,0x16,0x17,0x18,0x19
    },
    .key_size = 25,
    .message = {
        0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,
        0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,
        0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,
        0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,
        0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd,0xcd
    },
    .message_size = 50,

    .sha1 = "4c9007f4026250c6bc8414f9bf50c86c2d7235da",
    .sha224 = "6c11506874013cac6a2abc1bb382627cec6a90d86efc012de7afec5a",
    .sha256 = "82558a389a443c0ea4cc819899f2083a85f0faa3e578f8077a2e3ff46729"
              "665b",
    .sha384 = "3e8a69b7783c25851933ab6290af6ca77a9981480850009cc5577c6e1f57"
              "3b4e6801dd23c4a7d679ccf8a386c674cffb",
    .sha512 = "b0ba465637458c6990e5a8c5f61d4af7e576d97ff94b872de76f8050361e"
              "e3dba91ca5c11aa25eb4d679275cc5788063a5f19741120c4f2de2adebeb"
              "10a298dd",
};

/* RFC 4231 test case 6 : key longer than the hash block size */
static hmac_test_t test_case6 = {
    .key = {
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,0xaa,
        0xaa
    },
    .key_size = 131,
    .message = "Test Using Larger Than Block-Size Key - Hash Key First",
    .message_size = 54,

    .sha1 = "90d0dace1c1bdc957339307803160335bde6df2b",
    .sha224 = "95e9a0db962095adaebe9b2d6f0dbce2d499f112f2d2b7273fa6870e",
    .sha256 = "60e431591ee0b67f0d8a26aacbf5b77f8e0bc6213728c5140546040f0ee3"
              "7f54",
    .sha384 = "4ece084485813e9088d2c63a041bc5b44f9ef1012a2b588f3cd11f05033a"
              "c4c60c2ef6ab4030fe8296248df163f44952",
    .sha512 = "80b24263c7c1a3ebb71493c1dd7be8b49b46d1f41b4aeec1121b013783f8"
              "f3526b56d037e05f2598bd0fd2215d6a1e5295e64f73f63f0aec8b915a98"
              "5d786598",
};

static hmac_test_t *hmac_tests[] = {
    &test_case1, &test_case2, &test_case4, &test_case6,
};
static int num_of_hmac_tests = sizeof(hmac_tests)/sizeof(hmac_tests[0]);

static void expected_mac(const char *hex, uint8_t *mac, uint32_t mac_size)
{
    ogs_hex_from_string(hex, mac, mac_size);
}

static void hmac_sha1_test(abts_case *tc, void *data)
{
    uint8_t mac[OGS_SHA1_DIGEST_SIZE], expected[OGS_SHA1_DIGEST_SIZE];
    int i;

    for (i = 0; i < num_of_hmac_tests; i++) {
        hmac_test_t *test = hmac_tests[i];

        expected_mac(test->sha1, expected, sizeof(expected));

        memset(mac, 0, sizeof(mac));
        ogs_hmac_sha1(test->key, test->key_size,
                test->message, test->message_size, mac, sizeof(mac));
        ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, sizeof(mac)));
    }
}

static void hmac_sha2_test(abts_case *tc, void *data)
{
    uint8_t mac[OGS_SHA512_DIGEST_SIZE], expected[OGS_SHA512_DIGEST_SIZE];
    int i;

    for (i = 0; i < num_of_hmac_tests; i++) {
        hmac_test_t *test = hmac_tests[i];

        expected_mac(test->sha224, expected, OGS_SHA224_DIGEST_SIZE);
        memset(mac, 0, sizeof(mac));
        ogs_hmac_sha224(test->key, test->key_size,
                test->message, test->message_size,
                mac, OGS_SHA224_DIGEST_SIZE);
        ABTS_INT_EQUAL(tc, 0,
                memcmp(expected, mac, OGS_SHA224_DIGEST_SIZE));

        expected_mac(test->sha256, expected, OGS_SHA256_DIGEST_SIZE);
        memset(mac, 0, sizeof(mac));
        ogs_hmac_sha256(test->key, test->key_size,
                test->message, test->message_size,
                mac, OGS_SHA256_DIGEST_SIZE);
        ABTS_INT_EQUAL(tc, 0,
                memcmp(expected, mac, OGS_SHA256_DIGEST_SIZE));

        expected_mac(test->sha384, expected, OGS_SHA384_DIGEST_SIZE);
        memset(mac, 0, sizeof(mac));
        ogs_hmac_sha384(test->key, test->key_size,
                test->message, test->message_size,
                mac, OGS_SHA384_DIGEST_SIZE);
        ABTS_INT_EQUAL(tc, 0,
                memcmp(expected, mac, OGS_SHA384_DIGEST_SIZE));

        expected_mac(test->sha512, expected, OGS_SHA512_DIGEST_SIZE);
        memset(mac, 0, sizeof(mac));
        ogs_hmac_sha512(test->key, test->key_size,
                test->message, test->message_size,
                mac, OGS_SHA512_DIGEST_SIZE);
        ABTS_INT_EQUAL(tc, 0,
                memcmp(expected, mac, OGS_SHA512_DIGEST_SIZE));
    }
}

/* The message can be fed in several chunks, and a context can be reused
 * for another message after ogs_hmac_*_reinit() */
static void hmac_incremental_test(abts_case *tc, void *data)
{
    uint8_t mac[OGS_SHA512_DIGEST_SIZE], expected[OGS_SHA512_DIGEST_SIZE];

    ogs_hmac_sha1_ctx sha1_ctx;
    ogs_hmac_sha224_ctx sha224_ctx;
    ogs_hmac_sha256_ctx sha256_ctx;
    ogs_hmac_sha384_ctx sha384_ctx;
    ogs_hmac_sha512_ctx sha512_ctx;

    ogs_hmac_sha1_init(&sha1_ctx, test_case1.key, test_case1.key_size);
    ogs_hmac_sha1_update(&sha1_ctx, test_case1.message, 3);
    ogs_hmac_sha1_update(&sha1_ctx,
            test_case1.message + 3, test_case1.message_size - 3);
    ogs_hmac_sha1_final(&sha1_ctx, mac, OGS_SHA1_DIGEST_SIZE);
    expected_mac(test_case1.sha1, expected, OGS_SHA1_DIGEST_SIZE);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, OGS_SHA1_DIGEST_SIZE));

    memset(mac, 0, sizeof(mac));
    ogs_hmac_sha1_reinit(&sha1_ctx);
    ogs_hmac_sha1_update(&sha1_ctx, test_case1.message,
            test_case1.message_size);
    ogs_hmac_sha1_final(&sha1_ctx, mac, OGS_SHA1_DIGEST_SIZE);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, OGS_SHA1_DIGEST_SIZE));

    memset(mac, 0, sizeof(mac));
    ogs_hmac_sha224_init(&sha224_ctx, test_case2.key, test_case2.key_size);
    ogs_hmac_sha224_update(&sha224_ctx, test_case2.message, 10);
    ogs_hmac_sha224_update(&sha224_ctx,
            test_case2.message + 10, test_case2.message_size - 10);
    ogs_hmac_sha224_final(&sha224_ctx, mac, OGS_SHA224_DIGEST_SIZE);
    expected_mac(test_case2.sha224, expected, OGS_SHA224_DIGEST_SIZE);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, OGS_SHA224_DIGEST_SIZE));

    memset(mac, 0, sizeof(mac));
    ogs_hmac_sha256_init(&sha256_ctx, test_case2.key, test_case2.key_size);
    ogs_hmac_sha256_update(&sha256_ctx, test_case2.message, 10);
    ogs_hmac_sha256_update(&sha256_ctx,
            test_case2.message + 10, test_case2.message_size - 10);
    ogs_hmac_sha256_final(&sha256_ctx, mac, OGS_SHA256_DIGEST_SIZE);
    expected_mac(test_case2.sha256, expected, OGS_SHA256_DIGEST_SIZE);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, OGS_SHA256_DIGEST_SIZE));

    memset(mac, 0, sizeof(mac));
    ogs_hmac_sha256_reinit(&sha256_ctx);
    ogs_hmac_sha256_update(&sha256_ctx, test_case2.message,
            test_case2.message_size);
    ogs_hmac_sha256_final(&sha256_ctx, mac, OGS_SHA256_DIGEST_SIZE);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, OGS_SHA256_DIGEST_SIZE));

    memset(mac, 0, sizeof(mac));
    ogs_hmac_sha384_init(&sha384_ctx, test_case4.key, test_case4.key_size);
    ogs_hmac_sha384_update(&sha384_ctx, test_case4.message, 20);
    ogs_hmac_sha384_update(&sha384_ctx,
            test_case4.message + 20, test_case4.message_size - 20);
    ogs_hmac_sha384_final(&sha384_ctx, mac, OGS_SHA384_DIGEST_SIZE);
    expected_mac(test_case4.sha384, expected, OGS_SHA384_DIGEST_SIZE);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, OGS_SHA384_DIGEST_SIZE));

    memset(mac, 0, sizeof(mac));
    ogs_hmac_sha384_reinit(&sha384_ctx);
    ogs_hmac_sha384_update(&sha384_ctx, test_case4.message,
            test_case4.message_size);
    ogs_hmac_sha384_final(&sha384_ctx, mac, OGS_SHA384_DIGEST_SIZE);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, OGS_SHA384_DIGEST_SIZE));

    memset(mac, 0, sizeof(mac));
    ogs_hmac_sha512_init(&sha512_ctx, test_case6.key, test_case6.key_size);
    ogs_hmac_sha512_update(&sha512_ctx, test_case6.message, 30);
    ogs_hmac_sha512_update(&sha512_ctx,
            test_case6.message + 30, test_case6.message_size - 30);
    ogs_hmac_sha512_final(&sha512_ctx, mac, OGS_SHA512_DIGEST_SIZE);
    expected_mac(test_case6.sha512, expected, OGS_SHA512_DIGEST_SIZE);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, OGS_SHA512_DIGEST_SIZE));

    memset(mac, 0, sizeof(mac));
    ogs_hmac_sha512_reinit(&sha512_ctx);
    ogs_hmac_sha512_update(&sha512_ctx, test_case6.message,
            test_case6.message_size);
    ogs_hmac_sha512_final(&sha512_ctx, mac, OGS_SHA512_DIGEST_SIZE);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, OGS_SHA512_DIGEST_SIZE));
}

/* RFC 4231 section 4.6 : truncated output of the first 128 bits */
static void hmac_truncated_test(abts_case *tc, void *data)
{
    const uint8_t key[20] = {
        0x0c,0x0c,0x0c,0x0c,0x0c,0x0c,0x0c,0x0c,0x0c,0x0c,
        0x0c,0x0c,0x0c,0x0c,0x0c,0x0c,0x0c,0x0c,0x0c,0x0c
    };
    const uint8_t message[] = "Test With Truncation";

    uint8_t mac[OGS_SHA256_DIGEST_SIZE];
    uint8_t expected[OGS_SHA256_DIGEST_SIZE];

    expected_mac("a3b6167473100ee06e0c796c2955552b", mac, 16);
    memcpy(expected, mac, 16);

    memset(mac, 0, sizeof(mac));
    ogs_hmac_sha256(key, sizeof(key), message, sizeof(message) - 1, mac, 16);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, 16));

    expected_mac("4c1a03424b55e07fe7f27be1", mac, 12);
    memcpy(expected, mac, 12);

    memset(mac, 0, sizeof(mac));
    ogs_hmac_sha1(key, sizeof(key), message, sizeof(message) - 1, mac, 12);
    ABTS_INT_EQUAL(tc, 0, memcmp(expected, mac, 12));
}

abts_suite *test_hmac(abts_suite *suite)
{
    suite = ADD_SUITE(suite)

    abts_run_test(suite, hmac_sha1_test, NULL);
    abts_run_test(suite, hmac_sha2_test, NULL);
    abts_run_test(suite, hmac_incremental_test, NULL);
    abts_run_test(suite, hmac_truncated_test, NULL);

    return suite;
}
