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
#include "../../mocks/blocks.hpp"

using namespace bc::system::chain;

BC_AUTO_TEST_SUITE(block_json_tests)

BC_AUTO_TEST_CASE(block__json__native__expected)
{
    const std::string_view text
    {
        "{"
            R"("header":)"
            "{"
                R"("hash":"e1c85cd6dbafb96f1db28912c6e9749cc27f77733782d466840af75ba8613283",)"
                R"("version":42,)"
                R"("previous":"0000000000000000000000000000000000000000000000000000000000000000",)"
                R"("merkle_root":"0000000000000000000000000000000000000000000000000000000000000001",)"
                R"("timestamp":43,)"
                R"("bits":44,)"
                R"("nonce":45)"
            "},"
            R"("transactions":)"
            "["
                "{"
                    R"("hash":"ccbccbc38e94d2e052264198d8107f38f28ab3eead62b274ed8c1816a8b16230",)"
                    R"("version":42,)"
                    R"("inputs":)"
                    "["
                        "{"
                            R"("point":)"
                            "{"
                                R"("hash":"0000000000000000000000000000000000000000000000000000000000000000",)"
                                R"("index":24)"
                            "},"
                            R"("script":"return pick",)"
                            R"("witness":"[242424]",)"
                            R"("sequence":42)"
                        "},"
                        "{"
                            R"("point":)"
                            "{"
                                R"("hash":"0000000000000000000000000000000000000000000000000000000000000001",)"
                                R"("index":42)"
                            "},"
                            R"("script":"return roll",)"
                            R"("witness":"[424242]",)"
                            R"("sequence":24)"
                        "}"
                    "],"
                    R"("outputs":)"
                    "["
                        "{"
                            R"("value":24,)"
                            R"("script":"pick")"
                        "},"
                        "{"
                            R"("value":42,)"
                            R"("script":"roll")"
                        "}"
                    "],"
                    R"("locktime":24)"
                "}"
            "]"
        "}"
    };

    const auto& instance = test::mock_block_json;
    const auto value = json::value_from(instance);

    BC_REQUIRE_EQUAL(json::serialize(value), text);
    BC_REQUIRE(json::parse(text) == value);

    BC_REQUIRE(json::value_from(instance) == value);
    BC_REQUIRE(json::value_to<block>(value) == instance);
}

BC_AUTO_TEST_CASE(block__json__bitcoind__expected)
{
    const std::string_view text
    {
        "{"
            R"("hash":"e1c85cd6dbafb96f1db28912c6e9749cc27f77733782d466840af75ba8613283",)"
            R"("version":42,)"
            R"("versionHex":"0000002a",)"
            R"("merkleroot":"0000000000000000000000000000000000000000000000000000000000000001",)"
            R"("time":43,)"
            R"("nonce":45,)"
            R"("bits":"0000002c",)"
            R"("target":"0000000000000000000000000000000000000000000000000000000000000000",)"
            R"("difficulty":10279680609929991287291862081690162603039811275322398436355508145427054592.0,)"
            R"("nTx":1,)"
            R"("strippedsize":197,)"
            R"("size":209,)"
            R"("weight":800)"
        "}"
    };

    const auto& instance = test::mock_block_json;
    const auto value = json::value_from(bitcoind(instance));
    BC_REQUIRE_EQUAL(json::serialize(value), text);
}

BC_AUTO_TEST_CASE(block__json__bitcoind_hashed__expected)
{
    const std::string_view text
    {
        "{"
            R"("hash":"e1c85cd6dbafb96f1db28912c6e9749cc27f77733782d466840af75ba8613283",)"
            R"("version":42,)"
            R"("versionHex":"0000002a",)"
            R"("merkleroot":"0000000000000000000000000000000000000000000000000000000000000001",)"
            R"("time":43,)"
            R"("nonce":45,)"
            R"("bits":"0000002c",)"
            R"("target":"0000000000000000000000000000000000000000000000000000000000000000",)"
            R"("difficulty":10279680609929991287291862081690162603039811275322398436355508145427054592.0,)"
            R"("nTx":1,)"
            R"("strippedsize":197,)"
            R"("size":209,)"
            R"("weight":800,)"
            R"("tx":["ccbccbc38e94d2e052264198d8107f38f28ab3eead62b274ed8c1816a8b16230"])"
        "}"
    };

    const auto& instance = test::mock_block_json;
    const auto value = json::value_from(bitcoind_hashed(instance));
    BC_REQUIRE_EQUAL(json::serialize(value), text);
}

BC_AUTO_TEST_CASE(block__json__bitcoind_embedded__expected)
{
    const std::string_view text
    {
        "{"
            R"("hash":"e1c85cd6dbafb96f1db28912c6e9749cc27f77733782d466840af75ba8613283",)"
            R"("version":42,)"
            R"("versionHex":"0000002a",)"
            R"("merkleroot":"0000000000000000000000000000000000000000000000000000000000000001",)"
            R"("time":43,)"
            R"("nonce":45,)"
            R"("bits":"0000002c",)"
            R"("target":"0000000000000000000000000000000000000000000000000000000000000000",)"
            R"("difficulty":10279680609929991287291862081690162603039811275322398436355508145427054592.0,)"
            R"("nTx":1,)"
            R"("strippedsize":197,)"
            R"("size":209,)"
            R"("weight":800,)"
            R"("tx":["2a000000000102000000000000000000000000000000000000000000000000000000000000000018000000026a792a00000001000000000000000000000000000000000000000000000000000000000000002a000000026a7a1800000002180000000000000001792a00000000000000017a0103242424010342424218000000"])"
        "}"
    };

    const auto& instance = test::mock_block_json;
    const auto value = json::value_from(bitcoind_embedded(instance));
    BC_REQUIRE_EQUAL(json::serialize(value), text);
}

BC_AUTO_TEST_CASE(block__json__bitcoind_verbose__expected)
{
    const std::string_view text
    {
        "{"
            R"("hash":"e1c85cd6dbafb96f1db28912c6e9749cc27f77733782d466840af75ba8613283",)"
            R"("version":42,)"
            R"("versionHex":"0000002a",)"
            R"("merkleroot":"0000000000000000000000000000000000000000000000000000000000000001",)"
            R"("time":43,)"
            R"("nonce":45,)"
            R"("bits":"0000002c",)"
            R"("target":"0000000000000000000000000000000000000000000000000000000000000000",)"
            R"("difficulty":10279680609929991287291862081690162603039811275322398436355508145427054592.0,)"
            R"("nTx":1,)"
            R"("strippedsize":197,)"
            R"("size":209,)"
            R"("weight":800,)"
            R"("tx":)"
            "["
                "{"
                    R"("hex":"2a000000000102000000000000000000000000000000000000000000000000000000000000000018000000026a792a00000001000000000000000000000000000000000000000000000000000000000000002a000000026a7a1800000002180000000000000001792a00000000000000017a0103242424010342424218000000",)"
                    R"("txid":"ccbccbc38e94d2e052264198d8107f38f28ab3eead62b274ed8c1816a8b16230",)"
                    R"("hash":"3f964929d91386248f78ca001a7072c7c6d365e985b5677dbaa5397f49325485",)"
                    R"("size":128,)"
                    R"("vsize":119,)"
                    R"("weight":476,)"
                    R"("version":42,)"
                    R"("locktime":24,)"
                    R"("vin":)"
                    "["
                        "{"
                            R"("txid":"0000000000000000000000000000000000000000000000000000000000000000",)"
                            R"("vout":24,)"
                            R"("scriptSig":)"
                            "{"
                                R"("asm":"OP_RETURN OP_PICK",)"
                                R"("hex":"6a79")"
                            "},"
                            R"("sequence":42,)"
                            R"("txinwitness":["242424"])"
                        "},"
                        "{"
                            R"("txid":"0000000000000000000000000000000000000000000000000000000000000001",)"
                            R"("vout":42,)"
                            R"("scriptSig":)"
                            "{"
                                R"("asm":"OP_RETURN OP_ROLL",)"
                                R"("hex":"6a7a")"
                            "},"
                            R"("sequence":24,)"
                            R"("txinwitness":["424242"])"
                        "}"
                    "],"
                    R"("vout":)"
                    "["
                        "{"
                            R"("value":0.00000024,)"
                            R"("scriptPubKey":)"
                            "{"
                                R"("asm":"OP_PICK",)"
                                R"("hex":"79",)"
                                R"("type":"nonstandard")"
                            "},"
                            R"("n":0)"
                        "},"
                        "{"
                            R"("value":0.00000042,)"
                            R"("scriptPubKey":)"
                            "{"
                                R"("asm":"OP_ROLL",)"
                                R"("hex":"7a",)"
                                R"("type":"nonstandard")"
                            "},"
                            R"("n":1)"
                        "}"
                    "]"
                "}"
            "]"
        "}"
    };

    const auto& instance = test::mock_block_json;
    const auto value = json::value_from(bitcoind_verbose(instance));
    BC_REQUIRE_EQUAL(json::serialize(value), text);
}

static transaction witnessed_transaction() NOEXCEPT
{
    const inputs ins
    {
        input
        {
            point{ one_hash, 42 },
            script{ operations{ { opcode::pick } } },
            witness{ "[424242]" },
            24
        }
    };

    const outputs outs
    {
        output{ 24, script{ operations{ { opcode::roll } } } }
    };

    return transaction{ 42, ins, outs, 24 };
}

BC_AUTO_TEST_CASE(block__json__pointer_conversions__expected)
{
    const block expected
    {
        header{ 42, null_hash, one_hash, 43, 44, 45 },
        transactions{ witnessed_transaction() }
    };

    const block::cptr instance{ to_shared(expected) };
    const auto value = json::value_from(instance);
    BC_REQUIRE(value == json::value_from(*instance));
    BC_REQUIRE(*json::value_to<block::cptr>(value) == *instance);
}

BC_AUTO_TEST_SUITE_END()
