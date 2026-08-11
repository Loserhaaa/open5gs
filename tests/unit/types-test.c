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

#include "ogs-proto.h"
#include "core/abts.h"

static void plmn_id_test(abts_case *tc, void *data)
{
    ogs_plmn_id_t plmn_id;
    char buf[OGS_PLMNIDSTRLEN];
    char *str = NULL;

    /* 3-digit MNC */
    ogs_plmn_id_build(&plmn_id, 310, 260, 3);
    ABTS_INT_EQUAL(tc, 310, ogs_plmn_id_mcc(&plmn_id));
    ABTS_INT_EQUAL(tc, 260, ogs_plmn_id_mnc(&plmn_id));
    ABTS_INT_EQUAL(tc, 3, ogs_plmn_id_mnc_len(&plmn_id));
    ABTS_INT_EQUAL(tc, 0x132006, ogs_plmn_id_hexdump(&plmn_id));
    ABTS_STR_EQUAL(tc, "310260", ogs_plmn_id_to_string(&plmn_id, buf));

    str = ogs_plmn_id_mcc_string(&plmn_id);
    ABTS_STR_EQUAL(tc, "310", str);
    ogs_free(str);
    str = ogs_plmn_id_mnc_string(&plmn_id);
    ABTS_STR_EQUAL(tc, "260", str);
    ogs_free(str);

    /* 2-digit MNC */
    ogs_plmn_id_build(&plmn_id, 1, 1, 2);
    ABTS_INT_EQUAL(tc, 1, ogs_plmn_id_mcc(&plmn_id));
    ABTS_INT_EQUAL(tc, 1, ogs_plmn_id_mnc(&plmn_id));
    ABTS_INT_EQUAL(tc, 2, ogs_plmn_id_mnc_len(&plmn_id));
    ABTS_INT_EQUAL(tc, 0x00f110, ogs_plmn_id_hexdump(&plmn_id));
    ABTS_STR_EQUAL(tc, "00101", ogs_plmn_id_to_string(&plmn_id, buf));

    str = ogs_plmn_id_mcc_string(&plmn_id);
    ABTS_STR_EQUAL(tc, "001", str);
    ogs_free(str);
    str = ogs_plmn_id_mnc_string(&plmn_id);
    ABTS_STR_EQUAL(tc, "01", str);
    ogs_free(str);
}

static void nas_plmn_id_test(abts_case *tc, void *data)
{
    ogs_plmn_id_t plmn_id, plmn_id2;
    ogs_nas_plmn_id_t nas_plmn_id;
    /* TS 24.501 : MNC digit 3 is filled in the same octet as MCC digit 3 */
    const uint8_t expected[OGS_PLMN_ID_LEN] = { 0x13, 0x00, 0x62 };

    ogs_plmn_id_build(&plmn_id, 310, 260, 3);
    ogs_nas_from_plmn_id(&nas_plmn_id, &plmn_id);
    ABTS_INT_EQUAL(tc, 0,
            memcmp(expected, &nas_plmn_id, OGS_PLMN_ID_LEN));

    ogs_nas_to_plmn_id(&plmn_id2, &nas_plmn_id);
    ABTS_INT_EQUAL(tc, 0, memcmp(&plmn_id, &plmn_id2, OGS_PLMN_ID_LEN));

    /* 2-digit MNC is not re-ordered */
    ogs_plmn_id_build(&plmn_id, 1, 1, 2);
    ogs_nas_from_plmn_id(&nas_plmn_id, &plmn_id);
    ABTS_INT_EQUAL(tc, 0, memcmp(&plmn_id, &nas_plmn_id, OGS_PLMN_ID_LEN));

    ogs_nas_to_plmn_id(&plmn_id2, &nas_plmn_id);
    ABTS_INT_EQUAL(tc, 2, ogs_plmn_id_mnc_len(&plmn_id2));
    ABTS_INT_EQUAL(tc, 1, ogs_plmn_id_mcc(&plmn_id2));
    ABTS_INT_EQUAL(tc, 1, ogs_plmn_id_mnc(&plmn_id2));
}

static void amf_id_test(abts_case *tc, void *data)
{
    ogs_amf_id_t amf_id, amf_id2;
    char *str = NULL;

    ogs_amf_id_build(&amf_id, 2, 1, 0);
    ABTS_INT_EQUAL(tc, 2, ogs_amf_region_id(&amf_id));
    ABTS_INT_EQUAL(tc, 1, ogs_amf_set_id(&amf_id));
    ABTS_INT_EQUAL(tc, 0, ogs_amf_pointer(&amf_id));
    ABTS_INT_EQUAL(tc, 0x020040, ogs_amf_id_hexdump(&amf_id));

    str = ogs_amf_id_to_string(&amf_id);
    ABTS_STR_EQUAL(tc, "020040", str);

    ogs_amf_id_from_string(&amf_id2, str);
    ABTS_INT_EQUAL(tc, 0, memcmp(&amf_id, &amf_id2, sizeof(ogs_amf_id_t)));
    ogs_free(str);

    /* maximum values : region 8 bits, set 10 bits, pointer 6 bits */
    ogs_amf_id_build(&amf_id, 0xff, 0x3ff, 0x3f);
    ABTS_INT_EQUAL(tc, 0xff, ogs_amf_region_id(&amf_id));
    ABTS_INT_EQUAL(tc, 0x3ff, ogs_amf_set_id(&amf_id));
    ABTS_INT_EQUAL(tc, 0x3f, ogs_amf_pointer(&amf_id));
    ABTS_INT_EQUAL(tc, 0xffffff, ogs_amf_id_hexdump(&amf_id));

    str = ogs_amf_id_to_string(&amf_id);
    ABTS_STR_EQUAL(tc, "ffffff", str);
    ogs_free(str);
}

static void s_nssai_sd_test(abts_case *tc, void *data)
{
    ogs_uint24_t sd;
    char *str = NULL;

    sd = ogs_s_nssai_sd_from_string("000001");
    ABTS_INT_EQUAL(tc, 1, sd.v);
    str = ogs_s_nssai_sd_to_string(sd);
    ABTS_STR_EQUAL(tc, "000001", str);
    ogs_free(str);

    sd = ogs_s_nssai_sd_from_string("abcdef");
    ABTS_INT_EQUAL(tc, 0xabcdef, sd.v);
    str = ogs_s_nssai_sd_to_string(sd);
    ABTS_STR_EQUAL(tc, "abcdef", str);
    ogs_free(str);

    /* NULL means "no SD" */
    sd = ogs_s_nssai_sd_from_string(NULL);
    ABTS_INT_EQUAL(tc, OGS_S_NSSAI_NO_SD_VALUE, sd.v);
    ABTS_TRUE(tc, ogs_s_nssai_sd_to_string(sd) == NULL);
}

static void ip_string_test(abts_case *tc, void *data)
{
    uint32_t addr = 0;
    uint8_t addr6[OGS_IPV6_LEN];
    uint8_t prefixlen = 0;
    char *str = NULL;

    ABTS_INT_EQUAL(tc, OGS_OK, ogs_ipv4_from_string(&addr, "10.45.0.2"));
    str = ogs_ipv4_to_string(addr);
    ABTS_STR_EQUAL(tc, "10.45.0.2", str);
    ogs_free(str);

    ABTS_INT_EQUAL(tc, OGS_ERROR, ogs_ipv4_from_string(&addr, "10.45.0"));

    ABTS_INT_EQUAL(tc, OGS_OK,
            ogs_ipv6addr_from_string(addr6, "2001:db8:cafe::1"));
    str = ogs_ipv6addr_to_string(addr6);
    ABTS_STR_EQUAL(tc, "2001:db8:cafe::1", str);
    ogs_free(str);

    ABTS_INT_EQUAL(tc, OGS_ERROR,
            ogs_ipv6addr_from_string(addr6, "2001:db8:cafe::1::2"));

    ABTS_INT_EQUAL(tc, OGS_OK,
            ogs_ipv6prefix_from_string(addr6, &prefixlen,
                "2001:db8:cafe::/48"));
    ABTS_INT_EQUAL(tc, 48, prefixlen);
    str = ogs_ipv6prefix_to_string(addr6, prefixlen);
    ABTS_STR_EQUAL(tc, "2001:db8:cafe::/48", str);
    ogs_free(str);

    ABTS_INT_EQUAL(tc, OGS_OK,
            ogs_ipv6prefix_from_string(addr6, &prefixlen,
                "2001:db8:cafe:1234::/64"));
    ABTS_INT_EQUAL(tc, 64, prefixlen);
    str = ogs_ipv6prefix_to_string(addr6, prefixlen);
    ABTS_STR_EQUAL(tc, "2001:db8:cafe:1234::/64", str);
    ogs_free(str);
}

static void paa_test(abts_case *tc, void *data)
{
    ogs_paa_t paa;
    ogs_ip_t ip;

    memset(&ip, 0, sizeof(ip));
    ABTS_INT_EQUAL(tc, OGS_OK, ogs_ipv4_from_string(&ip.addr, "10.45.0.2"));
    ip.ipv4 = 1;
    ABTS_INT_EQUAL(tc, OGS_OK, ogs_ip_to_paa(&ip, &paa));
    ABTS_INT_EQUAL(tc, OGS_PDU_SESSION_TYPE_IPV4, paa.session_type);
    ABTS_INT_EQUAL(tc, ip.addr, paa.addr);

    memset(&ip, 0, sizeof(ip));
    ABTS_INT_EQUAL(tc, OGS_OK, ogs_paa_to_ip(&paa, &ip));
    ABTS_INT_EQUAL(tc, 1, ip.ipv4);
    ABTS_INT_EQUAL(tc, 0, ip.ipv6);

    memset(&ip, 0, sizeof(ip));
    ABTS_INT_EQUAL(tc, OGS_OK,
            ogs_ipv6addr_from_string(ip.addr6, "2001:db8:cafe::1"));
    ip.ipv6 = 1;
    ABTS_INT_EQUAL(tc, OGS_OK, ogs_ip_to_paa(&ip, &paa));
    ABTS_INT_EQUAL(tc, OGS_PDU_SESSION_TYPE_IPV6, paa.session_type);
    ABTS_INT_EQUAL(tc, 0, memcmp(ip.addr6, paa.addr6, OGS_IPV6_LEN));

    memset(&ip, 0, sizeof(ip));
    ABTS_INT_EQUAL(tc, OGS_OK, ogs_paa_to_ip(&paa, &ip));
    ABTS_INT_EQUAL(tc, 0, ip.ipv4);
    ABTS_INT_EQUAL(tc, 1, ip.ipv6);

    memset(&ip, 0, sizeof(ip));
    ip.ipv4 = 1;
    ip.ipv6 = 1;
    ABTS_INT_EQUAL(tc, OGS_OK, ogs_ipv4_from_string(&ip.addr, "10.45.0.2"));
    ABTS_INT_EQUAL(tc, OGS_OK,
            ogs_ipv6addr_from_string(ip.addr6, "2001:db8:cafe::1"));
    ABTS_INT_EQUAL(tc, OGS_OK, ogs_ip_to_paa(&ip, &paa));
    ABTS_INT_EQUAL(tc, OGS_PDU_SESSION_TYPE_IPV4V6, paa.session_type);
    ABTS_INT_EQUAL(tc, ip.addr, paa.both.addr);
    ABTS_INT_EQUAL(tc, 0, memcmp(ip.addr6, paa.both.addr6, OGS_IPV6_LEN));

    memset(&ip, 0, sizeof(ip));
    ABTS_INT_EQUAL(tc, OGS_OK, ogs_paa_to_ip(&paa, &ip));
    ABTS_INT_EQUAL(tc, 1, ip.ipv4);
    ABTS_INT_EQUAL(tc, 1, ip.ipv6);

    /* neither IPv4 nor IPv6 */
    memset(&ip, 0, sizeof(ip));
    ABTS_INT_EQUAL(tc, OGS_ERROR, ogs_ip_to_paa(&ip, &paa));

    memset(&paa, 0, sizeof(paa));
    paa.session_type = OGS_PDU_SESSION_TYPE_UNSTRUCTURED;
    ABTS_INT_EQUAL(tc, OGS_ERROR, ogs_paa_to_ip(&paa, &ip));
}

static void fqdn_test(abts_case *tc, void *data)
{
    char apn[OGS_MAX_APN_LEN+1];
    char fqdn[OGS_MAX_FQDN_LEN+1];
    int fqdn_len, apn_len;

    memset(fqdn, 0, sizeof(fqdn));
    fqdn_len = ogs_fqdn_build(fqdn, "internet", strlen("internet"));
    ABTS_INT_EQUAL(tc, 9, fqdn_len);
    ABTS_INT_EQUAL(tc, 8, fqdn[0]);
    ABTS_INT_EQUAL(tc, 0, memcmp(fqdn+1, "internet", 8));

    memset(apn, 0, sizeof(apn));
    apn_len = ogs_fqdn_parse(apn, fqdn, fqdn_len);
    ABTS_INT_EQUAL(tc, 8, apn_len);
    ABTS_STR_EQUAL(tc, "internet", apn);

    memset(fqdn, 0, sizeof(fqdn));
    fqdn_len = ogs_fqdn_build(fqdn, "ims.mnc001.mcc001.gprs",
            strlen("ims.mnc001.mcc001.gprs"));
    ABTS_INT_EQUAL(tc, 23, fqdn_len);
    ABTS_INT_EQUAL(tc, 3, fqdn[0]);
    ABTS_INT_EQUAL(tc, 6, fqdn[4]);

    memset(apn, 0, sizeof(apn));
    apn_len = ogs_fqdn_parse(apn, fqdn, fqdn_len);
    ABTS_INT_EQUAL(tc, 22, apn_len);
    ABTS_STR_EQUAL(tc, "ims.mnc001.mcc001.gprs", apn);

    /* a label length longer than the buffer is rejected */
    memset(fqdn, 0, sizeof(fqdn));
    fqdn[0] = 32;
    memcpy(fqdn+1, "internet", 8);
    ABTS_INT_EQUAL(tc, -EINVAL, ogs_fqdn_parse(apn, fqdn, 9));
}

static void extract_digit_test(abts_case *tc, void *data)
{
    char digit[OGS_MAX_IMSI_BCD_LEN+1];

    ogs_extract_digit_from_string(digit, (char *)"001010000000001");
    ABTS_STR_EQUAL(tc, "001010000000001", digit);

    /* digits stop at the first non-digit after the first digit */
    ogs_extract_digit_from_string(digit, (char *)"12345-67890");
    ABTS_STR_EQUAL(tc, "12345", digit);

    /* at most OGS_MAX_IMSI_BCD_LEN characters of the input are scanned */
    ogs_extract_digit_from_string(digit, (char *)"imsi-0010100000");
    ABTS_STR_EQUAL(tc, "0010100000", digit);

    ogs_extract_digit_from_string(digit, (char *)"no-digit-here");
    ABTS_STR_EQUAL(tc, "", digit);

    ogs_extract_digit_from_string(digit, (char *)"");
    ABTS_STR_EQUAL(tc, "", digit);
}

abts_suite *test_types(abts_suite *suite)
{
    suite = ADD_SUITE(suite)

    abts_run_test(suite, plmn_id_test, NULL);
    abts_run_test(suite, nas_plmn_id_test, NULL);
    abts_run_test(suite, amf_id_test, NULL);
    abts_run_test(suite, s_nssai_sd_test, NULL);
    abts_run_test(suite, ip_string_test, NULL);
    abts_run_test(suite, paa_test, NULL);
    abts_run_test(suite, fqdn_test, NULL);
    abts_run_test(suite, extract_digit_test, NULL);

    return suite;
}
