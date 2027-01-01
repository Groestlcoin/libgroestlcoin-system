/**
 * Copyright (c) 2011-2027 libbitcoin developers
 *
 * This file is part of libbitcoin.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include "../test.hpp"

BC_AUTO_TEST_SUITE(messages_tests)

using namespace bc::system::wallet;

// $ gx base16-encode "Satoshi" | gx sha256
#define SECRET "002688cc350a5333a87fa622eacec626c3d1c0ebf9f3793de3885fa254d7e393"
#define SIGNATURE_COMPRESSED "1ff1e5f8fd9c0ac0c774210be8d15d8ac472a524b8b0b554e9389900ddf05310df400a224f860e8baa604b1566a7d2239849804a21e161a2e40573e56533393990"
#define SIGNATURE_UNCOMPRESSED "1ba81ed21cd474c0023909e66edb3da6efeb617475e7ca963e42014c57e45a4c1a148397a261530bb569b82725478f68a1c77a2f21009f440fd47143e608edca1f"

// WIF keys also used in WIF test vectors.
#define WIF_COMPRESSED "L1WepftUBemj6H4XQovkiW1ARVjxMqaw4oj2kmkYqdG1xTmheB8Q"
#define WIF_UNCOMPRESSED "5JngqQmHagNTknnCshzVUysLMWAjT23FWs1TgNU5wyFH5UkCXTz"
#define SIGNATURE_WIF_COMPRESSED "1fa052c60b3064e95e222df8d1851f78f62ba62adbb5e864be50f6d8f5dae846b32ff7dd879454c993b2dae71fabce4f35e80d3a8136f970a3338c2468b5b0b2bf"
#define SIGNATURE_WIF_UNCOMPRESSED "1bd9020871205450e91caf0ce0dc081e7553fbaba3390e6f18c65f7bd65ad4732f29d08e3232788f5fce40b1a12f1e0f26f70ba7b9dd74e29772aa358de8933397"

// Generated using Electrum and above SECRET (compressed):
#define ELECTRUM_SIGNATURE "1fbc64bba959c6efd08aa708da51eb2d03e7ad28335a4843bd54b75d0c828e5f4f7b0983ccd596dc89b93405760b296678e238e70e497ada09fab189caae0b2755"

BC_AUTO_TEST_SUITE(messages__recovery_magic)

BC_AUTO_TEST_CASE(message__recovery_id_to_magic__uncompressed_valid__expected)
{
    uint8_t out_magic;
    BC_REQUIRE(recovery_id_to_magic(out_magic, 0, false));
    BC_REQUIRE_EQUAL(out_magic, 0x1b);
    BC_REQUIRE(recovery_id_to_magic(out_magic, 1, false));
    BC_REQUIRE_EQUAL(out_magic, 0x1c);
    BC_REQUIRE(recovery_id_to_magic(out_magic, 2, false));
    BC_REQUIRE_EQUAL(out_magic, 0x1d);
    BC_REQUIRE(recovery_id_to_magic(out_magic, 3, false));
    BC_REQUIRE_EQUAL(out_magic, 0x1e);
}

BC_AUTO_TEST_CASE(message__recovery_id_to_magic__compressed_valid__expected)
{
    uint8_t out_magic;
    BC_REQUIRE(recovery_id_to_magic(out_magic, 0, true));
    BC_REQUIRE_EQUAL(out_magic, 0x1f);
    BC_REQUIRE(recovery_id_to_magic(out_magic, 1, true));
    BC_REQUIRE_EQUAL(out_magic, 0x20);
    BC_REQUIRE(recovery_id_to_magic(out_magic, 2, true));
    BC_REQUIRE_EQUAL(out_magic, 0x21);
    BC_REQUIRE(recovery_id_to_magic(out_magic, 3, true));
    BC_REQUIRE_EQUAL(out_magic, 0x22);
}

BC_AUTO_TEST_CASE(message__magic_to_recovery_id__uncompressed__expected)
{
    bool out_compressed = true;
    uint8_t out_recovery_id = 0xff;
    BC_REQUIRE(magic_to_recovery_id(out_recovery_id, out_compressed, 0x1b));
    BC_REQUIRE(!out_compressed);
    BC_REQUIRE_EQUAL(out_recovery_id, 0u);
    BC_REQUIRE(magic_to_recovery_id(out_recovery_id, out_compressed, 0x1c));
    BC_REQUIRE(!out_compressed);
    BC_REQUIRE_EQUAL(out_recovery_id, 1u);
    BC_REQUIRE(magic_to_recovery_id(out_recovery_id, out_compressed, 0x1d));
    BC_REQUIRE(!out_compressed);
    BC_REQUIRE_EQUAL(out_recovery_id, 2u);
    BC_REQUIRE(magic_to_recovery_id(out_recovery_id, out_compressed, 0x1e));
    BC_REQUIRE(!out_compressed);
    BC_REQUIRE_EQUAL(out_recovery_id, 3u);
}

BC_AUTO_TEST_CASE(message__magic_to_recovery_id__compressed__expected)
{
    bool out_compressed = false;
    uint8_t out_recovery_id = 0xff;
    BC_REQUIRE(magic_to_recovery_id(out_recovery_id, out_compressed, 0x1f));
    BC_REQUIRE(out_compressed);
    BC_REQUIRE_EQUAL(out_recovery_id, 0u);
    BC_REQUIRE(magic_to_recovery_id(out_recovery_id, out_compressed, 0x20));
    BC_REQUIRE(out_compressed);
    BC_REQUIRE_EQUAL(out_recovery_id, 1u);
    BC_REQUIRE(magic_to_recovery_id(out_recovery_id, out_compressed, 0x21));
    BC_REQUIRE(out_compressed);
    BC_REQUIRE_EQUAL(out_recovery_id, 2u);
    BC_REQUIRE(magic_to_recovery_id(out_recovery_id, out_compressed, 0x22));
    BC_REQUIRE(out_compressed);
    BC_REQUIRE_EQUAL(out_recovery_id, 3u);
}

BC_AUTO_TEST_CASE(message__recovery_id_to_magic__uncompressed_invalid__false)
{
    uint8_t out_magic;
    BC_REQUIRE(!recovery_id_to_magic(out_magic, 4, false));
    BC_REQUIRE(!recovery_id_to_magic(out_magic, max_uint8, false));
}

BC_AUTO_TEST_CASE(message__recovery_id_to_magic__compressed_invalid__false)
{
    uint8_t out_magic;
    BC_REQUIRE(!recovery_id_to_magic(out_magic, 4, true));
    BC_REQUIRE(!recovery_id_to_magic(out_magic, max_uint8, true));
}

BC_AUTO_TEST_CASE(message__magic_to_recovery_id__invalid__false)
{
    bool out_compressed;
    uint8_t out_recovery_id;
    BC_REQUIRE(!magic_to_recovery_id(out_recovery_id, out_compressed, 0));
    BC_REQUIRE(!magic_to_recovery_id(out_recovery_id, out_compressed, max_uint8));
}

BC_AUTO_TEST_SUITE_END()

BC_AUTO_TEST_SUITE(messages__sign_message)

BC_AUTO_TEST_CASE(message__sign_message__compressed__expected)
{
    const auto compressed = true;
    const auto secret = base16_array(SECRET);
    const payment_address address({ secret, 0x00, compressed });
    const auto message = to_chunk(std::string("Compressed"));
    message_signature out_signature;
    BC_REQUIRE(sign_message(out_signature, message, secret, compressed));
    BC_REQUIRE_EQUAL(encode_base16(out_signature), SIGNATURE_COMPRESSED);
}

BC_AUTO_TEST_CASE(message__sign_message__uncompressed__expected)
{
    const auto compressed = false;
    const auto secret = base16_array(SECRET);
    const payment_address address({ secret, 0x00, compressed });
    const auto message = to_chunk(std::string("Uncompressed"));
    message_signature out_signature;
    BC_REQUIRE(sign_message(out_signature, message, secret, compressed));
    BC_REQUIRE_EQUAL(encode_base16(out_signature), SIGNATURE_UNCOMPRESSED);
}

BC_AUTO_TEST_CASE(message__sign_message_secret__compressed__expected)
{
    ec_private secret(WIF_COMPRESSED);
    const payment_address address(secret);
    const auto message = to_chunk(std::string("Compressed"));
    message_signature out_signature;
    BC_REQUIRE(sign_message(out_signature, message, secret));
    BC_REQUIRE_EQUAL(encode_base16(out_signature), SIGNATURE_WIF_COMPRESSED);
}

BC_AUTO_TEST_CASE(message__sign_message_wif__compressed__expected)
{
    ec_private secret(WIF_COMPRESSED);
    const payment_address address(secret);
    const auto message = to_chunk(std::string("Compressed"));
    message_signature out_signature;
    BC_REQUIRE(sign_message(out_signature, message, secret, secret.compressed()));
    BC_REQUIRE_EQUAL(encode_base16(out_signature), SIGNATURE_WIF_COMPRESSED);
}

BC_AUTO_TEST_CASE(message__sign_message_wif__uncompressed__expected)
{
    ec_private secret(WIF_UNCOMPRESSED);
    const payment_address address(secret);
    const auto message = to_chunk(std::string("Uncompressed"));
    message_signature out_signature;
    BC_REQUIRE(sign_message(out_signature, message, secret, secret.compressed()));
    BC_REQUIRE_EQUAL(encode_base16(out_signature), SIGNATURE_WIF_UNCOMPRESSED);
}


BC_AUTO_TEST_CASE(message__sign_message_wif__invalid_wif__false)
{
    message_signature out_signature;
    BC_REQUIRE(!sign_message(out_signature, to_chunk(std::string("Compressed")), std::string("bogus")));
}

BC_AUTO_TEST_CASE(message__sign_message_wif__valid_wif__expected)
{
    message_signature out_signature;
    BC_REQUIRE(sign_message(out_signature, to_chunk(std::string("Compressed")), std::string(WIF_COMPRESSED)));
    BC_REQUIRE_EQUAL(encode_base16(out_signature), SIGNATURE_WIF_COMPRESSED);
}

BC_AUTO_TEST_CASE(message__sign_message__null_secret__false)
{
    message_signature out_signature;
    BC_REQUIRE(!sign_message(out_signature, to_chunk(std::string("Compressed")), ec_secret{}, true));
}

BC_AUTO_TEST_SUITE_END()

BC_AUTO_TEST_SUITE(messages__verify_message)

BC_AUTO_TEST_CASE(message__verify_message__compressed__expected)
{
    const payment_address address(base16_array(SECRET));
    const auto message = to_chunk(std::string("Compressed"));
    const auto signature = base16_array(SIGNATURE_COMPRESSED);
    BC_REQUIRE(verify_message(message, address, signature));
}

BC_AUTO_TEST_CASE(message__verify_message__uncompressed__expected)
{
    const payment_address address({ base16_array(SECRET), 0x00, false });
    const auto message = to_chunk(std::string("Uncompressed"));
    const auto signature = base16_array(SIGNATURE_UNCOMPRESSED);
    BC_REQUIRE(verify_message(message, address, signature));
}

BC_AUTO_TEST_CASE(message__verify_message_wif__compressed__round_trip)
{
    ec_private secret(WIF_COMPRESSED);
    const payment_address address(secret);
    const auto message = to_chunk(std::string("Compressed"));
    const auto signature = base16_array(SIGNATURE_WIF_COMPRESSED);
    BC_REQUIRE(verify_message(message, address, signature));
}

BC_AUTO_TEST_CASE(message__verify_message_wif__uncompressed__round_trip)
{
    ec_private secret(WIF_UNCOMPRESSED);
    const payment_address address(secret);
    const auto message = to_chunk(std::string("Uncompressed"));
    const auto signature = base16_array(SIGNATURE_WIF_UNCOMPRESSED);
    BC_REQUIRE(verify_message(message, address, signature));
}

BC_AUTO_TEST_CASE(message__verify_message__electrum_compressed__okay)
{
    message_signature signature;
    BC_REQUIRE(decode_base16(signature, ELECTRUM_SIGNATURE));

    // Address of the compressed public key of the message signer.
    const payment_address address("Fsov9AL5Whtgowcau7D8fasu4LU28hrP9N");
    const auto message = to_chunk(std::string("Nakomoto"));
    BC_REQUIRE(verify_message(message, address, signature));
}

BC_AUTO_TEST_CASE(message__verify_message__electrum_incorrect_address__false)
{
    message_signature signature;
    BC_REQUIRE(decode_base16(signature, ELECTRUM_SIGNATURE));

    // Address of the uncompressed public key of the message signer (incorrect).
    const payment_address address("FivitRrCyKhMuND6iSR48D8LdzDz1wSdDa");
    const auto message = to_chunk(std::string("Nakomoto"));
    BC_REQUIRE(!verify_message(message, address, signature));
}


BC_AUTO_TEST_CASE(message__verify_message__invalid_magic__false)
{
    const payment_address address(base16_array(SECRET));
    const auto signature = base16_array("00" "c0ae26619db18abd1e8a84d005bafd336512eda7207cf7f4f6c36c9614ed6bcf531a954929ddc0a86578f4d28a26e19b676c890a49881d6f25e393befd6d1682");
    BC_REQUIRE(!verify_message(to_chunk(std::string("Compressed")), address, signature));
}

BC_AUTO_TEST_CASE(message__verify_message__unrecoverable_compressed__false)
{
    const payment_address address(base16_array(SECRET));
    const auto signature = base16_array("1f" "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
    BC_REQUIRE(!verify_message(to_chunk(std::string("Compressed")), address, signature));
}

BC_AUTO_TEST_CASE(message__verify_message__unrecoverable_uncompressed__false)
{
    const payment_address address({ base16_array(SECRET), 0x00, false });
    const auto signature = base16_array("1b" "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
    BC_REQUIRE(!verify_message(to_chunk(std::string("Uncompressed")), address, signature));
}

BC_AUTO_TEST_SUITE_END()

BC_AUTO_TEST_SUITE_END()
