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

#include "ogs-core.h"
#include "core/abts.h"

static void test_path(abts_case *tc, void *data)
{
    char dir[OGS_MAX_FILEPATH_LEN];

    ogs_path_remove_last_component(dir, "/etc/open5gs/amf.yaml");
    ABTS_STR_EQUAL(tc, "/etc/open5gs", dir);

    ogs_path_remove_last_component(dir, "/etc/open5gs/");
    ABTS_STR_EQUAL(tc, "/etc", dir);

    ogs_path_remove_last_component(dir, "/etc/open5gs///");
    ABTS_STR_EQUAL(tc, "/etc", dir);

    ogs_path_remove_last_component(dir, "amf.yaml");
    ABTS_STR_EQUAL(tc, "", dir);

    ogs_path_remove_last_component(dir, "/amf.yaml");
    ABTS_STR_EQUAL(tc, "", dir);

    ogs_path_remove_last_component(dir, "");
    ABTS_STR_EQUAL(tc, "", dir);

    ABTS_TRUE(tc, ogs_path_is_absolute("/etc/open5gs/amf.yaml") == true);
    ABTS_TRUE(tc, ogs_path_is_absolute("etc/open5gs/amf.yaml") == false);
    ABTS_TRUE(tc, ogs_path_is_absolute("./amf.yaml") == false);
    ABTS_TRUE(tc, ogs_path_is_absolute("") == false);
}

static void test_trim(abts_case *tc, void *data)
{
    char str1[] = "  hello world \t\n";
    char str2[] = "no-space";
    char str3[] = "     ";
    char str4[] = "";
    char str5[] = "///usr/bin///";
    char str6[] = "xxx";

    ABTS_STR_EQUAL(tc, "hello world", ogs_trimwhitespace(str1));
    ABTS_STR_EQUAL(tc, "no-space", ogs_trimwhitespace(str2));
    ABTS_STR_EQUAL(tc, "", ogs_trimwhitespace(str3));
    ABTS_STR_EQUAL(tc, "", ogs_trimwhitespace(str4));
    ABTS_TRUE(tc, ogs_trimwhitespace(NULL) == NULL);

    ABTS_STR_EQUAL(tc, "usr/bin", ogs_trimcharacter(str5, '/'));
    ABTS_STR_EQUAL(tc, "", ogs_trimcharacter(str6, 'x'));
    ABTS_TRUE(tc, ogs_trimcharacter(NULL, '/') == NULL);
}

static void test_left_right_trim(abts_case *tc, void *data)
{
    char str1[] = "..left";
    char str2[] = "right..";
    char str3[] = "";

    ABTS_STR_EQUAL(tc, "left", ogs_left_trimcharacter(str1, '.'));
    ABTS_STR_EQUAL(tc, "right", ogs_right_trimcharacter(str2, '.'));
    ABTS_STR_EQUAL(tc, "", ogs_left_trimcharacter(str3, '.'));
    ABTS_STR_EQUAL(tc, "", ogs_right_trimcharacter(str3, '.'));
    ABTS_TRUE(tc, ogs_left_trimcharacter(NULL, '.') == NULL);
    ABTS_TRUE(tc, ogs_right_trimcharacter(NULL, '.') == NULL);
}

static void test_strrstr(abts_case *tc, void *data)
{
    const char *haystack = "mnc001.mcc001.3gppnetwork.org";

    ABTS_STR_EQUAL(tc, "001.3gppnetwork.org",
            ogs_strrstr(haystack, "001"));
    ABTS_STR_EQUAL(tc, haystack, ogs_strrstr(haystack, ""));
    ABTS_TRUE(tc, ogs_strrstr(haystack, "no-match") == NULL);
    ABTS_TRUE(tc, ogs_strrstr(NULL, "001") == NULL);
    ABTS_TRUE(tc, ogs_strrstr(haystack, NULL) == NULL);
}

static void test_cpystrn(abts_case *tc, void *data)
{
    char dst[8];
    char *end;

    end = ogs_cpystrn(dst, "1234", sizeof(dst));
    ABTS_STR_EQUAL(tc, "1234", dst);
    ABTS_PTR_EQUAL(tc, dst + 4, end);

    /* truncated to dst_size - 1 characters */
    end = ogs_cpystrn(dst, "1234567890", sizeof(dst));
    ABTS_STR_EQUAL(tc, "1234567", dst);
    ABTS_PTR_EQUAL(tc, dst + 7, end);
}

static void test_msprintf(abts_case *tc, void *data)
{
    char *str = NULL;

    str = ogs_msprintf("%s-%d", "imsi", 310014);
    ABTS_STR_EQUAL(tc, "imsi-310014", str);

    str = ogs_mstrcatf(str, "/%s", "suffix");
    ABTS_STR_EQUAL(tc, "imsi-310014/suffix", str);

    ogs_free(str);
}

static void test_getopt(abts_case *tc, void *data)
{
    char *argv[] = {
        (char *)"amfd",
        (char *)"-c",
        (char *)"amf.yaml",
        (char *)"-D",
        (char *)"-e",
        (char *)"info",
        (char *)"extra",
        NULL
    };
    ogs_getopt_t options;
    int opt;
    char *config = NULL, *level = NULL;
    bool daemon = false;

    ogs_getopt_init(&options, argv);

    while ((opt = ogs_getopt(&options, "c:e:D")) != -1) {
        switch (opt) {
        case 'c':
            config = options.optarg;
            break;
        case 'e':
            level = options.optarg;
            break;
        case 'D':
            daemon = true;
            break;
        default:
            ABTS_FAIL(tc, "unexpected option");
            break;
        }
    }

    ABTS_STR_EQUAL(tc, "amf.yaml", config);
    ABTS_STR_EQUAL(tc, "info", level);
    ABTS_TRUE(tc, daemon == true);
    ABTS_STR_EQUAL(tc, "extra", ogs_getopt_arg(&options));
    ABTS_TRUE(tc, ogs_getopt_arg(&options) == NULL);
}

static void test_getopt_error(abts_case *tc, void *data)
{
    char *argv1[] = { (char *)"amfd", (char *)"-x", NULL };
    char *argv2[] = { (char *)"amfd", (char *)"-c", NULL };
    ogs_getopt_t options;

    /* unknown option */
    ogs_getopt_init(&options, argv1);
    ABTS_INT_EQUAL(tc, '?', ogs_getopt(&options, "c:e:D"));
    ABTS_INT_EQUAL(tc, 'x', options.optopt);
    ABTS_TRUE(tc, strlen(options.errmsg) > 0);

    /* missing argument */
    ogs_getopt_init(&options, argv2);
    ABTS_INT_EQUAL(tc, '?', ogs_getopt(&options, "c:e:D"));
    ABTS_INT_EQUAL(tc, 'c', options.optopt);
    ABTS_TRUE(tc, strlen(options.errmsg) > 0);
}

static void test_getopt_long(abts_case *tc, void *data)
{
    char *argv[] = {
        (char *)"amfd",
        (char *)"--config=amf.yaml",
        (char *)"--daemon",
        (char *)"--level",
        (char *)"debug",
        NULL
    };
    const ogs_getopt_long_t longopts[] = {
        { "config", 'c', OGS_GETOPT_REQUIRED },
        { "level", 'e', OGS_GETOPT_REQUIRED },
        { "daemon", 'D', OGS_GETOPT_NONE },
        { 0 }
    };
    ogs_getopt_t options;
    int opt, longindex = -1;
    char *config = NULL, *level = NULL;
    bool daemon = false;

    ogs_getopt_init(&options, argv);

    while ((opt = ogs_getopt_long(&options, longopts, &longindex)) != -1) {
        switch (opt) {
        case 'c':
            config = options.optarg;
            break;
        case 'e':
            level = options.optarg;
            break;
        case 'D':
            daemon = true;
            break;
        default:
            ABTS_FAIL(tc, "unexpected option");
            break;
        }
    }

    ABTS_STR_EQUAL(tc, "amf.yaml", config);
    ABTS_STR_EQUAL(tc, "debug", level);
    ABTS_TRUE(tc, daemon == true);
    ABTS_TRUE(tc, ogs_getopt_arg(&options) == NULL);
}

abts_suite *test_misc(abts_suite *suite)
{
    suite = ADD_SUITE(suite)

    abts_run_test(suite, test_path, NULL);
    abts_run_test(suite, test_trim, NULL);
    abts_run_test(suite, test_left_right_trim, NULL);
    abts_run_test(suite, test_strrstr, NULL);
    abts_run_test(suite, test_cpystrn, NULL);
    abts_run_test(suite, test_msprintf, NULL);
    abts_run_test(suite, test_getopt, NULL);
    abts_run_test(suite, test_getopt_error, NULL);
    abts_run_test(suite, test_getopt_long, NULL);

    return suite;
}
