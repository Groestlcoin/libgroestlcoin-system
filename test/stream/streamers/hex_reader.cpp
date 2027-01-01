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
#include "../../test.hpp"
#include <sstream>

BC_AUTO_TEST_SUITE(hex_reader_tests)

constexpr auto header_size = chain::header::serialized_size();

static const auto& genesis() NOEXCEPT
{
    static auto block = settings(chain::selection::mainnet).genesis_block;
    return block;
}

static std::string expected_base16() NOEXCEPT
{
    const auto expected = []() NOEXCEPT
    {
        data_chunk data(header_size);
        stream::out::fast ostream{ data };
        write::bytes::fast writer{ ostream };
        genesis().header().to_data(writer);
        return encode_base16(data);
    };

    static auto hex = expected();
    return hex;
}

BC_AUTO_TEST_CASE(hex_reader__stream__genesis_header__expected)
{
    std::istringstream hex{ expected_base16() };
    read::base16::istream hexer{ hex };
    chain::header header{ hexer };
    BC_REQUIRE(hexer);
    BC_REQUIRE(header == genesis().header());
}

BC_AUTO_TEST_CASE(hex_reader__fast__genesis_header_expected)
{
    const auto hex = to_chunk(expected_base16());
    stream::in::fast stream{ hex };
    read::base16::fast hexer{ stream };
    chain::header header{ hexer };
    BC_REQUIRE(hexer);
    BC_REQUIRE(header == genesis().header());
}

BC_AUTO_TEST_CASE(hex_reader__copy__genesis_header__expected)
{
    const auto hex = to_chunk(expected_base16());
    read::base16::copy hexer{ hex };
    chain::header header{ hexer };
    BC_REQUIRE(hexer);
    BC_REQUIRE(header == genesis().header());
}

// verify seek using full tx parse (scripts use position/skip/rewind/peek).

static const data_slice hex
{
    "7000000000000000000000000000000000000000000000000000000000000000"
    "00000000bb2866aaca46c4428ad08b57bc9d1493abaf64724b6c3052a7c8f958"
    "df68e93ced3d2b53ffff0f1e835b030001010000000100000000000000000000"
    "00000000000000000000000000000000000000000000ffffffff3a04ffff001d"
    "0104325072657373757265206d75737420626520707574206f6e20566c616469"
    "6d697220507574696e206f766572204372696d6561ffffffff01000000000000"
    "0000434104678afdb0fe5548271967f1a67130b7105cd6a828e03909a67962e0"
    "ea1f61deb649f6bc3f4cef38c4f35504e51ec112de5c384df7ba0b8d578a4c70"
    "2b6bf11d5fac00000000"
};

BC_AUTO_TEST_CASE(hex_reader__fast_stream__genesis_block__expected)
{
    stream::in::fast source{ hex };
    read::base16::fast hexer{ source };
    const chain::block block{ hexer, true };
    BC_REQUIRE(block == genesis());
}

BC_AUTO_TEST_CASE(hex_reader__copy_stream__genesis_block__expected)
{
    read::base16::copy hexer{ hex };
    const chain::block block{ hexer, true };
    BC_REQUIRE(block == genesis());
}

BC_AUTO_TEST_CASE(hex_reader__istream_stream__genesis_block__expected)
{
    std::istringstream stream{ hex.to_string() };
    read::base16::istream hexer{ stream };
    const chain::block block{ hexer, true };
    BC_REQUIRE(block == genesis());
}

// guards and accessors

BC_AUTO_TEST_CASE(hex_reader__read_bytes__non_base16__invalid)
{
    std::istringstream hex{ "zz" };
    read::base16::istream hexer{ hex };
    data_chunk out(one, 0x00);
    hexer.read_bytes(out.data(), one);
    BC_REQUIRE(!hexer);
}

BC_AUTO_TEST_CASE(hex_reader__read_bytes__overflow__invalid)
{
    std::istringstream hex{ "42" };
    read::base16::istream hexer{ hex };
    data_chunk out(one, 0x00);
    hexer.read_bytes(out.data(), max_size_t);
    BC_REQUIRE(!hexer);
}

BC_AUTO_TEST_CASE(hex_reader__peek_byte__valid__expected)
{
    std::istringstream hex{ "4243" };
    read::base16::istream hexer{ hex };
    BC_REQUIRE_EQUAL(hexer.peek_byte(), 0x42_u8);
    BC_REQUIRE_EQUAL(hexer.read_byte(), 0x42_u8);
    BC_REQUIRE_EQUAL(hexer.read_byte(), 0x43_u8);
    BC_REQUIRE(hexer);
}

BC_AUTO_TEST_CASE(hex_reader__skip_bytes__valid__advances)
{
    std::istringstream hex{ "4243" };
    read::base16::istream hexer{ hex };
    hexer.skip_bytes(one);
    BC_REQUIRE_EQUAL(hexer.read_byte(), 0x43_u8);
    BC_REQUIRE(hexer);
}

BC_AUTO_TEST_CASE(hex_reader__skip_bytes__overflow__invalid)
{
    std::istringstream hex{ "4243" };
    read::base16::istream hexer{ hex };
    hexer.skip_bytes(max_size_t);
    BC_REQUIRE(!hexer);
}

BC_AUTO_TEST_CASE(hex_reader__rewind_bytes__valid__rereads)
{
    std::istringstream hex{ "4243" };
    read::base16::istream hexer{ hex };
    BC_REQUIRE_EQUAL(hexer.read_byte(), 0x42_u8);
    hexer.rewind_bytes(one);
    BC_REQUIRE_EQUAL(hexer.read_byte(), 0x42_u8);
    BC_REQUIRE(hexer);
}

BC_AUTO_TEST_CASE(hex_reader__rewind_bytes__overflow__invalid)
{
    std::istringstream hex{ "4243" };
    read::base16::istream hexer{ hex };
    hexer.rewind_bytes(max_size_t);
    BC_REQUIRE(!hexer);
}

BC_AUTO_TEST_SUITE_END()
