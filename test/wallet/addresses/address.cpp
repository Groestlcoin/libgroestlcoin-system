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

BC_AUTO_TEST_SUITE(address_tests)

using namespace bc::system::wallet;

#define P2KH "FeBhpvNkdtxC7K3LEVT8uqskzwC4mFYrhR"
#define P2SH "3J98t1WpEZ73CNmQviecrnyiWrnqSwU8e6"
#define TESTNET_P2KH "mipcBbFg9gMiCh81Kj8tqqdgoZuazWXbgG"

// bip173
#define P2WSH "grs1qrp33g0q5c5txsp9arysrx4k6zdkfs4nce4xj0gdcccefvpysxf3qhrkhr4"
#define TESTNET_P2WSH "tgrs1qrp33g0q5c5txsp9arysrx4k6zdkfs4nce4xj0gdcccefvpysxf3quvjfuq"

// bip352
#define SILENT "grssp1qqgste7k9hx0qftg6qmwlkqtwuy6cycyavzmzj85c6qdfhjdpdjtdgqjuexzk6murw56suy3e0rd2cgqvycxttddwsvgxe2usfpxumr70xcyzlle9"
#define TESTNET_SILENT "tgrssp1qqgste7k9hx0qftg6qmwlkqtwuy6cycyavzmzj85c6qdfhjdpdjtdgqjuexzk6murw56suy3e0rd2cgqvycxttddwsvgxe2usfpxumr70xc76nh05"
#define SCAN_KEY "0220bcfac5b99e04ad1a06ddfb016ee13582609d60b6291e98d01a9bc9a16c96d4"
#define SPEND_KEY "025cc9856d6f8375350e123978daac200c260cb5b5ae83106cab90484dcd8fcf36"

BC_AUTO_TEST_CASE(address__construct__default__invalid)
{
    BC_REQUIRE(!address{});
}

BC_AUTO_TEST_CASE(address__construct__invalid__invalid)
{
    BC_REQUIRE(!address{ "bogus" });
    BC_REQUIRE(!address{ "" });
    BC_REQUIRE(!address{ "grsspscan1qpa55up5q9zn30790dw2pr7dpx0wn2ef9su2vcgn9jje5mwgvrukqyhxfs4kklqm4x58pywtcm2kzqrpxpj6mtt5rzpk2hyzgfhxclnek7jvcaq" });
}

BC_AUTO_TEST_CASE(address__construct__p2kh__valid_round_trip)
{
    const address instance{ P2KH };
    BC_REQUIRE(instance);
    BC_REQUIRE(!instance.is_silent());
    BC_REQUIRE_EQUAL(instance.encoded(), P2KH);
}

BC_AUTO_TEST_CASE(address__construct__p2wsh__valid_round_trip)
{
    const address instance{ P2WSH };
    BC_REQUIRE(instance);
    BC_REQUIRE(!instance.is_silent());
    BC_REQUIRE_EQUAL(instance.encoded(), P2WSH);
}

BC_AUTO_TEST_CASE(address__construct__silent__valid_round_trip)
{
    const address instance{ SILENT };
    BC_REQUIRE(instance);
    BC_REQUIRE(instance.is_silent());
    BC_REQUIRE_EQUAL(instance.encoded(), SILENT);
}

BC_AUTO_TEST_CASE(address__matches__mainnet__mainnet_only)
{
    BC_REQUIRE(address{ P2KH }.matches(ctx::grs::main));
    BC_REQUIRE(address{ P2SH }.matches(ctx::grs::main));
    BC_REQUIRE(address{ P2WSH }.matches(ctx::grs::main));
    BC_REQUIRE(address{ SILENT }.matches(ctx::grs::main));
    BC_REQUIRE(!address{ TESTNET_P2KH }.matches(ctx::grs::main));
    BC_REQUIRE(!address{ TESTNET_P2WSH }.matches(ctx::grs::main));
    BC_REQUIRE(!address{ TESTNET_SILENT }.matches(ctx::grs::main));
}

BC_AUTO_TEST_CASE(address__matches__testnet__testnet_only)
{
    BC_REQUIRE(address{ TESTNET_P2KH }.matches(ctx::grs::test));
    BC_REQUIRE(address{ TESTNET_P2WSH }.matches(ctx::grs::test));
    BC_REQUIRE(address{ TESTNET_SILENT }.matches(ctx::grs::test));
    BC_REQUIRE(!address{ P2KH }.matches(ctx::grs::test));
    BC_REQUIRE(!address{ P2WSH }.matches(ctx::grs::test));
    BC_REQUIRE(!address{ SILENT }.matches(ctx::grs::test));
}

BC_AUTO_TEST_CASE(address__output_script__matched__expected)
{
    BC_REQUIRE(address{ P2KH }.output_script(ctx::grs::main) == payment_address{ P2KH }.output_script());
    BC_REQUIRE(address{ P2SH }.output_script(ctx::grs::main) == payment_address{ P2SH }.output_script());
    BC_REQUIRE(address{ P2WSH }.output_script(ctx::grs::main) == witness_address{ P2WSH }.script());
}

BC_AUTO_TEST_CASE(address__output_script__unmatched_or_silent__empty)
{
    BC_REQUIRE(address{ P2KH }.output_script(ctx::grs::test).ops().empty());
    BC_REQUIRE(address{ P2WSH }.output_script(ctx::grs::test).ops().empty());
    BC_REQUIRE(address{ SILENT }.output_script(ctx::grs::main).ops().empty());
}

BC_AUTO_TEST_CASE(address__silent__silent__expected)
{
    const auto silent = address{ SILENT }.silent();
    BC_REQUIRE(silent);
    BC_REQUIRE_EQUAL(silent.prefix(), "grssp");
    BC_REQUIRE_EQUAL(encode_base16(silent.scan_key()), SCAN_KEY);
    BC_REQUIRE_EQUAL(encode_base16(silent.spend_key()), SPEND_KEY);
}

BC_AUTO_TEST_CASE(address__silent__not_silent__invalid)
{
    BC_REQUIRE(!address{ P2KH }.silent());
}

BC_AUTO_TEST_CASE(address__stream__round_trip__expected)
{
    address instance{};
    std::stringstream in{ SILENT };
    in >> instance;
    std::stringstream out{};
    out << instance;
    BC_REQUIRE_EQUAL(out.str(), SILENT);
}

BC_AUTO_TEST_CASE(address__stream__invalid__throws)
{
    address instance{};
    std::stringstream in{ "bogus" };
    BC_REQUIRE_THROW(in >> instance, istream_exception);
}

BC_AUTO_TEST_SUITE_END()
