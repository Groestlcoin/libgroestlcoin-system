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
#include "script_assets.hpp"

BC_AUTO_TEST_SUITE(script_connect_tests)

using namespace system::chain;
using namespace system::machine;

// Ad-hoc tx.connect tests.
// ----------------------------------------------------------------------------

class transaction_accessor
  : public transaction
{
public:
    using transaction::transaction;

    code connect(const context& ctx) const NOEXCEPT
    {
        return transaction::connect(ctx);
    }

    code connect(const context& ctx, uint32_t index) const NOEXCEPT
    {
        return interpreter<contiguous_stack>::connect(ctx, *this, index);
    }

    code connect(const context& ctx, uint32_t index,
        const signatures& capture) const NOEXCEPT
    {
        const auto it = std::next(inputs_ptr()->cbegin(), index);
        return interpreter<contiguous_stack>::connect(ctx, *this, it, capture);
    }
};

BC_AUTO_TEST_CASE(script__verify__testnet_block_23428_multisig_tx__success)
{
    //// DEBUG [blockchain] Verify failed[23428] : stack false (consensus patch bug).
    //// libconsensus : false
    //// forks : 1073742031
    //// outpoint : 18327d91dcf0ded31212b0da3efd472b98766d9f21f887a65d04ddfe35a01eca : 1
    //// script : a91412fcac201d73f5b5dba0f1f22c40f02da17bb4a487
    //// value : 100000000
    //// inpoint : d5f973b43e0b7df603264a98d04ea21dfc47b07a679e539ea695bbed23304435 : 1
    //// transaction : 010000000211111111111111111111111111111111111111111111111111111111111111110000000000ffffffff222222222222222222222222222222222222222222222222222222222222222201000000db00483045022100cd6822dbed81b3174aa93651f3ab940e25b7a566c578ebdc77cbdd14a0f42d29022022ee229cf454882d141ce9ceb0f12a3e7d29737773275ac6328f532dabe1155201483045022100e665e94b7e80644d6e4bb56399960472cf9e67dcf2079dbc32441f69702cd51202202d8d023fd6b4e935440d8284863ade83d618ab38afd515651234ce9116616d68014752210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f817982102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee552aeffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac00000000

    // Isolate rules from integer values (1073742031u/1100 1110).
    // Flag bit 30 ("checkpointed" indicator) omitted.
    // Flag bit 0 reversed from easy to difficult, for mainnet consistency.
    constexpr auto forks =
        ////flags::difficult |
        flags::retarget |
        flags::bip16_rule |
        flags::bip30_rule |
        ////flags::bip34_rule |
        ////flags::bip66_rule |
        flags::bip65_rule; // bip65 should be superseded by bip90.

    constexpr auto index = 1u;
    const auto decoded_tx = base16_chunk("010000000211111111111111111111111111111111111111111111111111111111111111110000000000ffffffff222222222222222222222222222222222222222222222222222222222222222201000000db00483045022100cd6822dbed81b3174aa93651f3ab940e25b7a566c578ebdc77cbdd14a0f42d29022022ee229cf454882d141ce9ceb0f12a3e7d29737773275ac6328f532dabe1155201483045022100e665e94b7e80644d6e4bb56399960472cf9e67dcf2079dbc32441f69702cd51202202d8d023fd6b4e935440d8284863ade83d618ab38afd515651234ce9116616d68014752210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f817982102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee552aeffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac00000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_GT(tx.inputs(), index);
    BC_REQUIRE_GT(tx.inputs_ptr()->size(), index);

    constexpr auto value = 100000000u;
    (*tx.inputs_ptr())[index]->prevout = to_shared(output{ value, { base16_chunk("a91412fcac201d73f5b5dba0f1f22c40f02da17bb4a487"), false } });
    BC_REQUIRE_EQUAL(tx.connect({ forks }, index), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__block_290329_tx__success)
{
    //// DEBUG [blockchain] Verify failed [290329] : stack false (find and delete).
    //// libconsensus : false
    //// forks        : 1073742030
    //// outpoint     : ab9805c6d57d7070d9a42c5176e47bb705023e6b67249fb6760880548298e742:0
    //// script       : a91412fcac201d73f5b5dba0f1f22c40f02da17bb4a487
    //// inpoint      : 5df1375ffe61ac35ca178ebb0cab9ea26dedbd0e96005dfcee7e379fa513232f:1
    //// transaction  : 010000000211111111111111111111111111111111111111111111111111111111111111110000000000ffffffff222222222222222222222222222222222222222222222222222222222222222201000000db00483045022100cd6822dbed81b3174aa93651f3ab940e25b7a566c578ebdc77cbdd14a0f42d29022022ee229cf454882d141ce9ceb0f12a3e7d29737773275ac6328f532dabe1155201483045022100e665e94b7e80644d6e4bb56399960472cf9e67dcf2079dbc32441f69702cd51202202d8d023fd6b4e935440d8284863ade83d618ab38afd515651234ce9116616d68014752210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f817982102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee552aeffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac00000000

    // Isolate rules from integer values (1073742031u/1100 1110).
    // Flag bit 30 ("checkpointed" indicator) omitted.
    // Flag bit 0 reversed from easy to difficult, for mainnet consistency.
    constexpr auto forks =
        ////flags::difficult |
        flags::retarget |
        flags::bip16_rule |
        flags::bip30_rule |
        ////flags::bip34_rule |
        ////flags::bip66_rule |
        flags::bip65_rule; // bip65 should be superseded by bip90.

    constexpr auto index = 1u;
    const auto decoded_tx = base16_chunk("010000000211111111111111111111111111111111111111111111111111111111111111110000000000ffffffff222222222222222222222222222222222222222222222222222222222222222201000000db00483045022100cd6822dbed81b3174aa93651f3ab940e25b7a566c578ebdc77cbdd14a0f42d29022022ee229cf454882d141ce9ceb0f12a3e7d29737773275ac6328f532dabe1155201483045022100e665e94b7e80644d6e4bb56399960472cf9e67dcf2079dbc32441f69702cd51202202d8d023fd6b4e935440d8284863ade83d618ab38afd515651234ce9116616d68014752210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f817982102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee552aeffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac00000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_GT(tx.inputs_ptr()->size(), index);

    constexpr auto value = 0u;
    (*tx.inputs_ptr())[index]->prevout = to_shared(output{ value, { base16_chunk("a91412fcac201d73f5b5dba0f1f22c40f02da17bb4a487"), false } });
    BC_REQUIRE_EQUAL(tx.connect({ forks }, index), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__block_438513_tx__success)
{
    //// DEBUG [blockchain] Input validation failed (stack false).
    //// libconsensus : false
    //// forks        : 62
    //// outpoint     : 8e51d775e0896e03149d585c0655b3001da0c55068b0885139ac6ec34cf76ba0:0
    //// script       : a91412fcac201d73f5b5dba0f1f22c40f02da17bb4a487
    //// inpoint      : 6b7f50afb8448c39f4714a73d2b181d3e3233e84670bdfda8f141db668226c54:0
    //// transaction  : 0100000001111111111111111111111111111111111111111111111111111111111111111100000000db00483045022100de2700e21aa69cb86b1d5668490d8d52cf80fc8b7b764720c120feafb755666e02201eac7210b3a5534e699bff52877b8b8f81f14c0bb0a77770617ca43c7d201bfc01483045022100e41be79aac5c566a5ac508e5dadbf4b281da06becec4ddcb6fb4f0267395efe002203ea14874def48a780291c182dd764323a8ee179a5682ef8820725d482e5bbabd014752210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f817982102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee552aeffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac00000000

    // Isolate rules from integer values (62u/0011 0011).
    // Flag bit 0 reversed from easy to difficult, for mainnet consistency.
    constexpr auto forks =
        flags::difficult |
        flags::retarget |
        ////flags::bip16_rule | // This looks wrong.
        ////flags::bip30_rule | // This is moot but looks wrong.
        flags::bip34_rule |
        flags::bip66_rule;

    constexpr auto index = 0u;
    const auto decoded_tx = base16_chunk("0100000001111111111111111111111111111111111111111111111111111111111111111100000000db00483045022100de2700e21aa69cb86b1d5668490d8d52cf80fc8b7b764720c120feafb755666e02201eac7210b3a5534e699bff52877b8b8f81f14c0bb0a77770617ca43c7d201bfc01483045022100e41be79aac5c566a5ac508e5dadbf4b281da06becec4ddcb6fb4f0267395efe002203ea14874def48a780291c182dd764323a8ee179a5682ef8820725d482e5bbabd014752210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f817982102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee552aeffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac00000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_GT(tx.inputs_ptr()->size(), index);

    constexpr auto value = 0u;
    (*tx.inputs_ptr())[index]->prevout = to_shared(output{ value, { base16_chunk("a91412fcac201d73f5b5dba0f1f22c40f02da17bb4a487"), false } });
    BC_REQUIRE_EQUAL(tx.connect({ forks }, index), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__block_481824_tx__success)
{
    //// DEBUG [blockchain] Verify failed [481824] (stack false).
    //// libconsensus : false
    //// forks        : 1073758206
    //// outpoint     : 42f7d0545ef45bd3b9cfee6b170cf6314a3bd8b3f09b610eeb436d92993ad440:1
    //// script       : a914bcfeb728b584253d5f3f70bcb780e9ef218a68f487
    //// value        : 100200000
    //// inpoint      : c586389e5e4b3acb9d6c8be1c19ae8ab2795397633176f5a6442a261bbdefc3a:0
    //// transaction  : 0100000000010111111111111111111111111111111111111111111111111111111111111111110000000017160014751e76e8199196d454941c45d1b3a323f1433bd6ffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac02483045022100f403ec24efbd44f38e3d4c73375f23954ffd3cbd62c5c2c09bc638e36f1814f70220335c121da313be3dad67f7a78d097d8a6b2613309d946f0580236dfc5d16499301210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f8179800000000

    // Isolate rules from integer values (1073758206u/0011 1111 1111 1111).
    // Flag bit 30 ("checkpointed" indicator) omitted.
    // Flag bit 0 reversed from easy to difficult, for mainnet consistency.
    constexpr auto forks =
        flags::difficult |
        flags::retarget |
        flags::bip16_rule |
        flags::bip30_rule |
        flags::bip34_rule |
        flags::bip66_rule |
        flags::bip65_rule |
        flags::bip68_rule |
        flags::bip112_rule |
        flags::bip113_rule |
        flags::bip141_rule |
        flags::bip143_rule |
        flags::bip147_rule;

    constexpr auto index = 0u;
    const auto decoded_tx = base16_chunk("0100000000010111111111111111111111111111111111111111111111111111111111111111110000000017160014751e76e8199196d454941c45d1b3a323f1433bd6ffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac02483045022100f403ec24efbd44f38e3d4c73375f23954ffd3cbd62c5c2c09bc638e36f1814f70220335c121da313be3dad67f7a78d097d8a6b2613309d946f0580236dfc5d16499301210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f8179800000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_GT(tx.inputs_ptr()->size(), index);

    constexpr auto value = 100200000u;
    (*tx.inputs_ptr())[index]->prevout = to_shared(output{ value, { base16_chunk("a914bcfeb728b584253d5f3f70bcb780e9ef218a68f487"), false } });
    BC_REQUIRE_EQUAL(tx.connect({ forks }, index), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__testnet_block_892321_tx_missing_witness__invalid_witness)
{
    //// DEBUG [blockchain] Verify failed [892321] : invalid witness.
    //// libconsensus : false
    //// forks        : 1073758207
    //// outpoint     : fca5e8f5d6ce5201f45230268dfe6cbf8472932e63a001216e9002993acd08f5:0
    //// script       : 0020925fe0a6cde95bdc7a21b08925c246cae17005f8a013efffdb5e5cb7b7f8d0c2
    //// value        : 194445
    //// inpoint      : feecd68efcbbf1b81a99ca7b58410aa1477a46b0a03e4cfcea11b9dc538eb713:0
    //// transaction  : 0200000001f508cd3a9902906e2101a0632e937284bf6cfe8d263052f40152ced6f5e8a5fc0000000000ffffffff0105e4020000000000160014b6aa463696df9140b1191fa2cc1891cf9b5da6d900000000

    // Isolate rules from integer values (1073758207u/0011 1111 1111 1110).
    // Flag bit 30 ("checkpointed" indicator) omitted.
    // Flag bit 0 reversed from easy to difficult, for mainnet consistency.
    constexpr auto forks =
        ////flags::difficult |
        flags::retarget |
        flags::bip16_rule |
        flags::bip30_rule |
        flags::bip34_rule |
        flags::bip66_rule |
        flags::bip65_rule |
        flags::bip68_rule |
        flags::bip112_rule |
        flags::bip113_rule |
        flags::bip141_rule |
        flags::bip143_rule |
        flags::bip147_rule;

    constexpr auto index = 0u;
    const auto decoded_tx = base16_chunk("0200000001f508cd3a9902906e2101a0632e937284bf6cfe8d263052f40152ced6f5e8a5fc0000000000ffffffff0105e4020000000000160014b6aa463696df9140b1191fa2cc1891cf9b5da6d900000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_GT(tx.inputs_ptr()->size(), index);
    BC_REQUIRE((*tx.inputs_ptr())[index]->witness().stack().empty());

    constexpr auto value = 194445u;
    (*tx.inputs_ptr())[index]->prevout = to_shared(output{ value, { base16_chunk("0020925fe0a6cde95bdc7a21b08925c246cae17005f8a013efffdb5e5cb7b7f8d0c2"), false } });

    // This is correctly invalid.
    BC_REQUIRE_EQUAL(tx.connect({ forks }, index), error::invalid_witness);
}

// bip143 test cases.
// ----------------------------------------------------------------------------

BC_AUTO_TEST_CASE(script__verify__bip143_native_p2wpkh_tx__success)
{
    const auto decoded_tx = base16_chunk("0100000000010211111111111111111111111111111111111111111111111111111111111111110000000048473044022021b14b6450aff7659f38937181a6c1c2e5997cff6327b11c486e3565f942db4202206b4f8c51d22876a2cebef22aa1df7a45b21e971107df3d0162c0b4843091b8be01ffffffff22222222222222222222222222222222222222222222222222222222222222220100000000ffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac0002473044022060f30c46fca32d2fa454a911b6464213b00555e3a72361b699cd7b7af3d46cbf0220141cd9c8949dc027b3c970c04509dbb669134b88fab92ef1114df8095186a611012102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee500000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_EQUAL(tx.inputs(), 2u);
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 2u);
    BC_REQUIRE((*tx.inputs_ptr())[0]->witness().stack().empty());
    BC_REQUIRE(!(*tx.inputs_ptr())[1]->witness().stack().empty());

    constexpr auto value0 = 625000000u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value0, { base16_chunk("210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798ac"), false } });

    constexpr auto value1 = 600000000u;
    (*tx.inputs_ptr())[1]->prevout = to_shared(output{ value1, { base16_chunk("001406afd46bcdfd22ef94ac122aa11f241244a37ecc"), false } });

    // ordinary P2PK (no rules required).
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0), error::script_success);

    // P2WPKH witness program.
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }, 1), error::script_success);

    // Other scenarios:

    // extra rules (okay).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }, 0), error::script_success);

    // missing bip143 (invalid sighash).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule }, 1), error::stack_false);

    // missing bip141 (witness not allowed).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip143_rule }, 1), error::unexpected_witness);

    // missing bip141 (witness not allowed).
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 1), error::unexpected_witness);
}

BC_AUTO_TEST_CASE(script__verify__bip143_p2sh_p2wpkh_tx__success)
{
    const auto decoded_tx = base16_chunk("010000000001011111111111111111111111111111111111111111111111111111111111111111000000001716001406afd46bcdfd22ef94ac122aa11f241244a37eccfffffffe02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac02483045022100aa5a211f93ec3005b7c3c7e4c9e43793aaf07f7462c5ac4187085cfd42d7886302200ff376ffde6c451b071146d8c5f4cf50a5e3abc4670ac77347d2b63984054e2e012102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee500000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 1u);
    BC_REQUIRE(!(*tx.inputs_ptr())[0]->witness().stack().empty());

    constexpr auto value = 1000000000u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value, { base16_chunk("a914978a0121f9a24de65a13bab0c43c3a48be074eae87"), false } });

    // P2SH-P2WPKH witness program.
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule | flags::bip143_rule }, 0), error::script_success);

    // Other scenarios:

    // missing bip16 (required for p2sh, embedded witness not consumed).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }, 0), error::unexpected_witness);

    // missing bip141 (witness not allowed).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip143_rule }, 0), error::unexpected_witness);

    // missing bip143 (invalid sighash).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule }, 0), error::stack_false);
}

BC_AUTO_TEST_CASE(script__verify__bip143_native_p2wsh_1_tx__success)
{
    const auto decoded_tx = base16_chunk("010000000001021111111111111111111111111111111111111111111111111111111111111111000000004847304402206c365dd0c56156fddddf28370a8b7fe6291c95d136a312f9bc3f6c26c330abc602203ed7f84bf25a94ad35069e9bbb53342866efc20e7d0cbd0287fb9b7d7ad6848d01ffffffff22222222222222222222222222222222222222222222222222222222222222220100000000ffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac000400483045022100a42bbd4575f471c7f488583547ad184aff5a139569e57e3a41fedca20ad2838b022005f4f2ab5936bd61f3d6d11269455802880ed1fac212381ed5a38cae31a13262014730440220719b9c9dba781d5afdbe8cba7b3a04c099a3c30970bf550b663c7928745be09a022061f83705e6f847a8c2498de7de218a43febee32d9a7d92e0de47398d9ed8dc3a014752210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f817982102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee552ae00000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 2u);
    BC_REQUIRE((*tx.inputs_ptr())[0]->witness().stack().empty());
    BC_REQUIRE(!(*tx.inputs_ptr())[1]->witness().stack().empty());

    constexpr auto value0 = 156250000u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value0, { base16_chunk("2102f9308a019258c31049344f85f89d5229b531c845836f99b08601f113bce036f9ac"), false } });

    constexpr auto value1 = 4900000000u;
    (*tx.inputs_ptr())[1]->prevout = to_shared(output{ value1, { base16_chunk("00209b984c7bae3efddc3a3f0a20ff81bfe89ed1fe07ff13e562149ee654bed845db"), false } });

    // ordinary P2PK (no rules required).
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0), error::script_success);

    // native P2WSH witness program.
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }, 1), error::script_success);

    // Other scenarios:

    // extra rules (okay).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule | flags::bip143_rule }, 0), error::script_success);

    // missing bip143 (code-separator treatment).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule }, 1), error::stack_false);

    // missing bip141 (witness not allowed).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip143_rule }, 1), error::unexpected_witness);
}

BC_AUTO_TEST_CASE(script__verify__bip143_native_p2wsh_2_tx__success)
{
    const auto decoded_tx = base16_chunk("0100000000010211111111111111111111111111111111111111111111111111111111111111110000000000ffffffff22222222222222222222222222222222222222222222222222222222222222220100000000ffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac02483045022100c19e800b944d1e9f54ecfea6b245f205dab9655b3e76d9ec6400aade1d425b630220767cab907faf74899274975b9dffff80f58b4e0e836aa876cd06e44647c894010123210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798ac02483045022100f8e5cf0d9bb43f527a8566dd3480e4989df2ae2ce1020a7e0949517188e53f93022022a27e9797a1d5d728c28978960d24d2c540d285a5cf47343a05eed58df5c38c01232102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee5ac00000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 2u);
    BC_REQUIRE(!(*tx.inputs_ptr())[0]->witness().stack().empty());
    BC_REQUIRE(!(*tx.inputs_ptr())[1]->witness().stack().empty());

    constexpr auto value0 = 16777215u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value0, { base16_chunk("00201863143c14c5166804bd19203356da136c985678cd4d27a1b8c6329604903262"), false } });

    constexpr auto value1 = 16777215u;
    (*tx.inputs_ptr())[1]->prevout = to_shared(output{ value1, { base16_chunk("0020b2bdf88daa94f78127b885d6e96e04c2a438d04e2c3d7dcb335c561caeca2467"), false } });

    // native P2WSH witness program.
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }, 0), error::script_success);

    // native P2WSH witness program.
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }, 1), error::script_success);

    // all inputs
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }), error::transaction_success);

    // Other scenarios:

    // extra rules (okay).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule | flags::bip143_rule }, 0), error::script_success);

    // extra rules (okay).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule | flags::bip143_rule }, 1), error::script_success);

    // missing bip143 (code-separator treatment).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule }, 0), error::stack_false);

    // missing bip143 (code-separator treatment).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule }, 1), error::stack_false);

    // missing bip141 (witness not allowed).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip143_rule }, 0), error::unexpected_witness);

    // missing bip141 (witness not allowed).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip143_rule }, 1), error::unexpected_witness);
}

// This example shows how SINGLE|ANYONECANPAY does not commit to the input index (swap input indexes).
BC_AUTO_TEST_CASE(script__verify__bip143_native_p2wsh_3_tx__success)
{
    const auto decoded_tx = base16_chunk("0100000000010211111111111111111111111111111111111111111111111111111111111111110000000000ffffffff22222222222222222222222222222222222222222222222222222222222222220100000000ffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac02483045022100c19e800b944d1e9f54ecfea6b245f205dab9655b3e76d9ec6400aade1d425b630220767cab907faf74899274975b9dffff80f58b4e0e836aa876cd06e44647c894010123210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798ac02483045022100f8e5cf0d9bb43f527a8566dd3480e4989df2ae2ce1020a7e0949517188e53f93022022a27e9797a1d5d728c28978960d24d2c540d285a5cf47343a05eed58df5c38c01232102c6047f9441ed7d6d3045406e95c07cd85c778e4b8cef3ca7abac09b95c709ee5ac00000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 2u);
    BC_REQUIRE(!(*tx.inputs_ptr())[0]->witness().stack().empty());
    BC_REQUIRE(!(*tx.inputs_ptr())[1]->witness().stack().empty());

    constexpr auto value0 = 16777215u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value0, { base16_chunk("00201863143c14c5166804bd19203356da136c985678cd4d27a1b8c6329604903262"), false } });

    constexpr auto value1 = 16777215u;
    (*tx.inputs_ptr())[1]->prevout = to_shared(output{ value1, { base16_chunk("0020b2bdf88daa94f78127b885d6e96e04c2a438d04e2c3d7dcb335c561caeca2467"), false } });

    // native P2WSH witness program.
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }, 0), error::script_success);

    // native P2WSH witness program.
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }, 1), error::script_success);

    // all inputs
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }), error::transaction_success);
}

BC_AUTO_TEST_CASE(script__verify__bip143_p2sh_p2wsh_tx__success)
{
    const auto decoded_tx = base16_chunk("01000000000101111111111111111111111111111111111111111111111111111111111111111100000000232200201863143c14c5166804bd19203356da136c985678cd4d27a1b8c6329604903262ffffffff02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac0247304402202ec29272fe5be7d19450443d3e230aeac956b0c6a7c34ecb0d5328ae0f20d45e02202722be968946b4a5a945e182c26adc1c72eaed5f712a631a756227ea447bf8b00123210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798ac00000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 1u);
    BC_REQUIRE(!(*tx.inputs_ptr())[0]->witness().stack().empty());

    constexpr auto value0 = 987654321u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value0, { base16_chunk("a914e4300531190587e3880d4c3004f5355d88ff928d87"), false } });

    // P2SH-P2WSH 6-of-6 multisig witness program.
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule | flags::bip143_rule }, 0), error::script_success);

    // Other scenarios:

    // missing bip16 (required for p2sh, embedded witness not consumed).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule }, 0), error::unexpected_witness);

    // missing bip141 (witness not allowed).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip143_rule }, 0), error::unexpected_witness);

    // missing bip143 (invalid sighash).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule  }, 0), error::stack_false);
}

BC_AUTO_TEST_CASE(script__verify__bip143_no_find_and_delete_tx__success)
{
    const auto decoded_tx = base16_chunk("010000000001011111111111111111111111111111111111111111111111111111111111111111000000000000001d4c02e8030000000000001976a914751e76e8199196d454941c45d1b3a323f1433bd688acd0070000000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac0247304402205ae9f275628cf8a7b240e69b3cf2a9583ff3739fa78df9f3c3d3994cfa4e71660220547fbe04f5e60f60666879797f29480b7bdba60bc512ad7d908ec61a4f73727d0124210279be667ef9dcbbac55a06295ce870b07029bfcdb2dce28d959f2815b16f81798ad5100000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 1u);
    BC_REQUIRE(!(*tx.inputs_ptr())[0]->witness().stack().empty());

    constexpr auto value0 = 200000u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value0, { base16_chunk("00209ac1c8d2df21e78e600967af8530e9652876adc0142383ca65cdbb200171e226"), false } });

    // P2WSH witness program.
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip141_rule | flags::bip143_rule | flags::bip147_rule }, 0), error::script_success);

    // Other scenarios:

    // missing bip141 (witness not allowed).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip143_rule }, 0), error::unexpected_witness);

    // missing bip143 (find-and-delete treatment).
    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule }, 0), error::op_check_sig_verify4);
}

BC_AUTO_TEST_CASE(script__verify__bip141_p2sh_p2wpkh_push_one_size_input__dirty_embed)
{
    // Input script is [push_one_size(0x4c) 0x16 0014<20 bytes>] vs. [0x16 0014<20 bytes>].
    const auto decoded_tx = base16_chunk("01000000000101db6b1b20aa0fd7b23880be2ecbd4a98130974cf4748fb66092ac4d3ceb1a547701000000184c16001479091972186c449eb1ded22b78e40d009bdf0089feffffff02b8b4eb0b000000001976a914a457b684d7f0d539a46a45bbc043f35b59d0d96388ac0008af2f000000001976a914fd270b1ee6abcaea97fea7ad0402e8bd8ad6d77c88ac02473044022047ac8e878352d3ebbde1c94ce3a10d057c24175747116f8288e5d794d12d482f0220217f36a485cae903c713331d877c1f64677e3622ad4010726870540656fe9dcb012103ad1d8e89212f0b92c74d23bb710c00662ad1470198ac48c43f7d6f93a2a2687392040000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 1u);

    const auto& ops = (*tx.inputs_ptr())[0]->script().ops();
    BC_REQUIRE_EQUAL(ops.size(), 1u);
    BC_REQUIRE(ops.front().code() == opcode::push_one_size);
    BC_REQUIRE_EQUAL(encode_base16(ops.front().data()), "001479091972186c449eb1ded22b78e40d009bdf0089");

    constexpr auto value = 1000000000u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value, { base16_chunk("a9144733f37cf4db86fbc2efed2500b4f4e49f31202387"), false } });

    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule | flags::bip143_rule }, 0), error::dirty_embed);
}

BC_AUTO_TEST_CASE(script__verify__bip141_p2sh_p2wpkh_push_two_size_input__dirty_embed)
{
    // Input script is [push_two_size(0x4d) 0x1600 0014<20 bytes>].
    const auto decoded_tx = base16_chunk("01000000000101db6b1b20aa0fd7b23880be2ecbd4a98130974cf4748fb66092ac4d3ceb1a547701000000194d1600001479091972186c449eb1ded22b78e40d009bdf0089feffffff02b8b4eb0b000000001976a914a457b684d7f0d539a46a45bbc043f35b59d0d96388ac0008af2f000000001976a914fd270b1ee6abcaea97fea7ad0402e8bd8ad6d77c88ac02473044022047ac8e878352d3ebbde1c94ce3a10d057c24175747116f8288e5d794d12d482f0220217f36a485cae903c713331d877c1f64677e3622ad4010726870540656fe9dcb012103ad1d8e89212f0b92c74d23bb710c00662ad1470198ac48c43f7d6f93a2a2687392040000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 1u);

    const auto& ops = (*tx.inputs_ptr())[0]->script().ops();
    BC_REQUIRE_EQUAL(ops.size(), 1u);
    BC_REQUIRE(ops.front().code() == opcode::push_two_size);

    constexpr auto value = 1000000000u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value, { base16_chunk("a9144733f37cf4db86fbc2efed2500b4f4e49f31202387"), false } });

    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule | flags::bip143_rule }, 0), error::dirty_embed);

    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip143_rule }, 0), error::unexpected_witness);
}

BC_AUTO_TEST_CASE(script__verify__bip141_p2sh_p2wpkh_extra_push_input__dirty_embed)
{
    // Input script is [op_0][0x16 0014<20 bytes>] vs. [0x16 0014<20 bytes>].
    const auto decoded_tx = base16_chunk("01000000000101db6b1b20aa0fd7b23880be2ecbd4a98130974cf4748fb66092ac4d3ceb1a547701000000180016001479091972186c449eb1ded22b78e40d009bdf0089feffffff02b8b4eb0b000000001976a914a457b684d7f0d539a46a45bbc043f35b59d0d96388ac0008af2f000000001976a914fd270b1ee6abcaea97fea7ad0402e8bd8ad6d77c88ac02473044022047ac8e878352d3ebbde1c94ce3a10d057c24175747116f8288e5d794d12d482f0220217f36a485cae903c713331d877c1f64677e3622ad4010726870540656fe9dcb012103ad1d8e89212f0b92c74d23bb710c00662ad1470198ac48c43f7d6f93a2a2687392040000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 1u);

    const auto& ops = (*tx.inputs_ptr())[0]->script().ops();
    BC_REQUIRE_EQUAL(ops.size(), 2u);
    BC_REQUIRE(ops.front().code() == opcode::push_size_0);
    BC_REQUIRE(ops.back().is_nominal_push());
    BC_REQUIRE_EQUAL(encode_base16(ops.back().data()), "001479091972186c449eb1ded22b78e40d009bdf0089");

    constexpr auto value = 1000000000u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value, { base16_chunk("a9144733f37cf4db86fbc2efed2500b4f4e49f31202387"), false } });

    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule | flags::bip143_rule }, 0), error::dirty_embed);
}

BC_AUTO_TEST_CASE(script__verify__bip141_p2sh_p2wsh_push_one_size_input__dirty_embed)
{
    // Input script is [push_one_size(0x4c) 0x22 0020<32 bytes>] vs. [0x22 0020<32 bytes>].
    const auto decoded_tx = base16_chunk("0100000000010136641869ca081e70f394c6948e8af409e18b619df2ed74aa106c1ca29787b96e01000000244c220020a16b5755f7f6f96dbd65f5f0d6ab9418b89af4b1f14a1bb8a09062c35f0dcb54ffffffff0200e9a435000000001976a914389ffce9cd9ae88dcc0631e88a821ffdbe9bfe2688acc0832f05000000001976a9147480a33f950689af511e6e84c138dbbd3c3ee41588ac080047304402206ac44d672dac41f9b00e28f4df20c52eeb087207e8d758d76d92c6fab3b73e2b0220367750dbbe19290069cba53d096f44530e4f98acaa594810388cf7409a1870ce01473044022068c7946a43232757cbdf9176f009a928e1cd9a1a8c212f15c1e11ac9f2925d9002205b75f937ff2f9f3c1246e547e54f62e027f64eefa2695578cc6432cdabce271502473044022059ebf56d98010a932cf8ecfec54c48e6139ed6adb0728c09cbe1e4fa0915302e022007cd986c8fa870ff5d2b3a89139c9fe7e499259875357e20fcbb15571c76795403483045022100fbefd94bd0a488d50b79102b5dad4ab6ced30c4069f1eaa69a4b5a763414067e02203156c6a5c9cf88f91265f5a942e96213afae16d83321c8b31bb342142a14d16381483045022100a5263ea0553ba89221984bd7f0b13613db16e7a70c549a86de0cc0444141a407022005c360ef0ae5a5d4f9f2f87a56c1546cc8268cab08c73501d6b3be2e1e1a8a08824730440220525406a1482936d5a21888260dc165497a90a15669636d8edca6b9fe490d309c022032af0c646a34a44d1f4576bf6a4a74b67940f8faa84c7df9abe12a01a11e2b4783cf56210307b8ae49ac90a048e9b53357a2354b3334e9c8bee813ecb98e99a7e07e8c3ba32103b28f0c28bfab54554ae8c658ac5c3e0ce6e79ad336331f78c428dd43eea8449b21034b8113d703413d57761b8b9781957b8c0ac1dfe69f492580ca4195f50376ba4a21033400f6afecb833092a9a21cfdf1ed1376e58c5d1f47de74683123987e967a8f42103a6d48b1131e94ba04d9737d61acdaa1322008af9602b3b14862c07a1789aac162102d8b661b0b3302ee2f162b09e07a55ad5dfbe673a9f01d9f0c19617681024306b56ae00000000");
    const transaction_accessor tx(decoded_tx, true);
    BC_REQUIRE(tx.is_valid());
    BC_REQUIRE_EQUAL(tx.inputs_ptr()->size(), 1u);

    const auto& ops = (*tx.inputs_ptr())[0]->script().ops();
    BC_REQUIRE_EQUAL(ops.size(), 1u);
    BC_REQUIRE(ops.front().code() == opcode::push_one_size);
    BC_REQUIRE_EQUAL(encode_base16(ops.front().data()), "0020a16b5755f7f6f96dbd65f5f0d6ab9418b89af4b1f14a1bb8a09062c35f0dcb54");

    constexpr auto value = 987654321u;
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ value, { base16_chunk("a9149993a429037b5d912407a71c252019287b8d27a587"), false } });

    BC_REQUIRE_EQUAL(tx.connect({ flags::bip16_rule | flags::bip141_rule | flags::bip143_rule }, 0), error::dirty_embed);
}

// Witness version dispatch.
// ----------------------------------------------------------------------------

constexpr auto segwit_rules = flags::bip141_rule | flags::bip143_rule;
constexpr auto taproot_rules = segwit_rules | flags::bip341_rule |
    flags::bip342_rule;

static transaction_accessor witness_tx(uint8_t version,
    const data_chunk& program, const script& input_script={}) NOEXCEPT
{
    const chunk_cptrs stack{ to_shared<data_chunk>(data_chunk{ 0x01 }) };
    const chain::witness spender{ stack };
    const inputs ins
    {
        input{ point{ one_hash, 0 }, input_script, spender, max_input_sequence }
    };
    const outputs outs{ output{ 42, script{} } };
    const transaction_accessor tx{ 1, ins, outs, 0 };
    const script prevout{ script::to_pay_witness_pattern(version, program) };
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ 42, prevout });
    return tx;
}

// Undefined witness versions are unencumbered [bip141].
BC_AUTO_TEST_CASE(script__verify__witness_version_two__success)
{
    const auto program = data_chunk(hash_size, 0x42);
    const auto tx = witness_tx(2, program);
    BC_REQUIRE_EQUAL(tx.connect({ segwit_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__witness_version_sixteen__success)
{
    const auto program = data_chunk(hash_size, 0x42);
    const auto tx = witness_tx(16, program);
    BC_REQUIRE_EQUAL(tx.connect({ segwit_rules }, 0), error::script_success);
}

// Version one is unencumbered until taproot activates [bip341].
BC_AUTO_TEST_CASE(script__verify__taproot_program_bip341_off__success)
{
    const auto program = data_chunk(ec_xonly_size, 0x42);
    const auto tx = witness_tx(1, program);
    BC_REQUIRE_EQUAL(tx.connect({ segwit_rules }, 0), error::script_success);
}

// An undefined sighash type is not a schnorr signature [bip341].
BC_AUTO_TEST_CASE(script__verify__taproot_key_path_invalid_signature__op_check_sig_schnorr1)
{
    const auto program = data_chunk(ec_xonly_size, 0x42);
    const auto tx = witness_tx(1, program);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::op_check_sig_schnorr1);
}

BC_AUTO_TEST_CASE(script__verify__taproot_empty_witness__invalid_witness)
{
    const auto program = data_chunk(ec_xonly_size, 0x42);
    const inputs ins{ input{ point{ one_hash, 0 }, script{}, chain::witness{}, max_input_sequence } };
    const outputs outs{ output{ 42, script{} } };
    const transaction_accessor tx{ 1, ins, outs, 0 };
    const script prevout{ script::to_pay_witness_pattern(1, program) };
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ 42, prevout });
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::invalid_witness);
}

// P2SH-wrapped version one outputs remain unencumbered [bip341].
BC_AUTO_TEST_CASE(script__verify__p2sh_wrapped_taproot__success)
{
    const auto program = data_chunk(ec_xonly_size, 0x42);
    const script redeem{ script::to_pay_witness_pattern(1, program) };
    const auto redeem_data = redeem.to_data(false);
    const script input_script{ operations{ operation{ redeem_data, false } } };
    const chain::witness spender{ chunk_cptrs{ to_shared<data_chunk>(data_chunk{ 0x01 }) } };
    const inputs ins{ input{ point{ one_hash, 0 }, input_script, spender, max_input_sequence } };
    const outputs outs{ output{ 42, script{} } };
    const transaction_accessor tx{ 1, ins, outs, 0 };
    const script prevout{ script::to_pay_script_hash_pattern(bitcoin_short_hash(redeem_data)) };
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ 42, prevout });
    const auto rules = taproot_rules | flags::bip16_rule;
    BC_REQUIRE_EQUAL(tx.connect({ rules }, 0), error::script_success);
}

constexpr auto merkle_root_rules = taproot_rules | flags::bip360_rule;

// Leaf with one sibling, as version two spend.
static transaction_accessor merkle_root_tx(const data_chunk& leaf_script,
    uint8_t leaf_version=tapscript_version, const chunk_cptrs& arguments={},
    const hash_digest& sibling={}) NOEXCEPT
{
    const hashes path{ sibling };
    const script leaf{ leaf_script, false };
    const auto leaf_hash = taproot::leaf_hash(leaf_version, leaf);
    const auto root = taproot::merkle_root(leaf_hash, path);
    const auto control = taproot::control_block(leaf_version, path);
    auto stack = arguments;
    stack.push_back(to_shared<data_chunk>(leaf_script));
    stack.push_back(to_shared<data_chunk>(control));
    const inputs ins{ input{ point{ one_hash, 0 }, script{}, chain::witness{ stack }, max_input_sequence } };
    const outputs outs{ output{ 42, script{} } };
    const transaction_accessor tx{ 1, ins, outs, 0 };
    const script prevout{ script::to_pay_witness_merkle_root_pattern(root) };
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ 42, prevout });
    return tx;
}

// Version two is unencumbered until bip360 activates.
BC_AUTO_TEST_CASE(script__verify__merkle_root_program_bip360_off__success)
{
    const auto tx = merkle_root_tx({ 0x00_u8 });
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::script_success);
}

// Version two is unencumbered without tapscript.
BC_AUTO_TEST_CASE(script__verify__merkle_root_program_bip342_off__success)
{
    const auto tx = merkle_root_tx({ 0x00_u8 });
    BC_REQUIRE_EQUAL(tx.connect({ segwit_rules | flags::bip341_rule | flags::bip360_rule }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_true_leaf__success)
{
    const auto tx = merkle_root_tx({ 0x51_u8 });
    BC_REQUIRE_EQUAL(tx.connect({ merkle_root_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_false_leaf__stack_false)
{
    const auto tx = merkle_root_tx({ 0x00_u8 });
    BC_REQUIRE_EQUAL(tx.connect({ merkle_root_rules }, 0), error::stack_false);
}

// No key path, so lone witness element is invalid [bip360].
BC_AUTO_TEST_CASE(script__verify__merkle_root_one_element__invalid_witness)
{
    const auto program = data_chunk(hash_size, 0x42);
    const auto tx = witness_tx(2, program);
    BC_REQUIRE_EQUAL(tx.connect({ merkle_root_rules }, 0), error::invalid_witness);
}

// P2SH-wrapped version two outputs remain unencumbered.
BC_AUTO_TEST_CASE(script__verify__p2sh_wrapped_merkle_root__success)
{
    const auto program = data_chunk(hash_size, 0x42);
    const script redeem{ script::to_pay_witness_pattern(2, program) };
    const auto redeem_data = redeem.to_data(false);
    const script input_script{ operations{ operation{ redeem_data, false } } };
    const chain::witness spender{ chunk_cptrs{ to_shared<data_chunk>(data_chunk{ 0x01 }) } };
    const inputs ins{ input{ point{ one_hash, 0 }, input_script, spender, max_input_sequence } };
    const outputs outs{ output{ 42, script{} } };
    const transaction_accessor tx{ 1, ins, outs, 0 };
    const script prevout{ script::to_pay_script_hash_pattern(bitcoin_short_hash(redeem_data)) };
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ 42, prevout });
    const auto rules = merkle_root_rules | flags::bip16_rule;
    BC_REQUIRE_EQUAL(tx.connect({ rules }, 0), error::script_success);
}

// The input script must be empty for a native witness program [bip141].
BC_AUTO_TEST_CASE(script__verify__witness_program_dirty_input_script__dirty_witness)
{
    const auto program = data_chunk(hash_size, 0x42);
    const script input_script{ operations{ operation{ opcode::push_positive_1 } } };
    const auto tx = witness_tx(0, program, input_script);
    BC_REQUIRE_EQUAL(tx.connect({ segwit_rules }, 0), error::dirty_witness);
}

BC_AUTO_TEST_CASE(script__verify__no_prevout__missing_previous_output)
{
    const inputs ins
    {
        input{ point{ one_hash, 0 }, script{}, max_input_sequence }
    };
    const outputs outs{ output{ 42, script{} } };
    const transaction_accessor tx{ 1, ins, outs, 0 };
    BC_REQUIRE_EQUAL(tx.connect({ segwit_rules }, 0), error::missing_previous_output);
}

BC_AUTO_TEST_CASE(script__verify__index_above_inputs__inputs_overflow)
{
    const inputs ins
    {
        input{ point{ one_hash, 0 }, script{}, max_input_sequence }
    };
    const outputs outs{ output{ 42, script{} } };
    const transaction_accessor tx{ 1, ins, outs, 0 };
    BC_REQUIRE_EQUAL(tx.connect({ segwit_rules }, 1), error::inputs_overflow);
}

// BIP341 key path spend.
// ----------------------------------------------------------------------------
// Input zero of published key path vector, signed with hash_single. Witness is
// vector's, so this pins sighash, taproot extraction and schnorr verification
// against reference rather than against signing.

static transaction bip341_unsigned_tx() NOEXCEPT
{
    return transaction{ base16_chunk("02000000097de20cbff686da83a54981d2b9bab3586f4ca7e48f57f5b55963115f3b334e9c010000000000000000d7b7cab57b1393ace2d064f4d4a2cb8af6def61273e127517d44759b6dafdd990000000000fffffffff8e1f583384333689228c5d28eac13366be082dc57441760d957275419a418420000000000fffffffff0689180aa63b30cb162a73c6d2a38b7eeda2a83ece74310fda0843ad604853b0100000000feffffffaa5202bdf6d8ccd2ee0f0202afbbb7461d9264a25e5bfd3c5a52ee1239e0ba6c0000000000feffffff956149bdc66faa968eb2be2d2faa29718acbfe3941215893a2a3446d32acd050000000000000000000e664b9773b88c09c32cb70a2a3e4da0ced63b7ba3b22f848531bbb1d5d5f4c94010000000000000000e9aa6b8e6c9de67619e6a3924ae25696bb7b694bb677a632a74ef7eadfd4eabf0000000000ffffffffa778eb6a263dc090464cd125c466b5a99667720b1c110468831d058aa1b82af10100000000ffffffff0200ca9a3b000000001976a91406afd46bcdfd22ef94ac122aa11f241244a37ecc88ac807840cb0000000020ac9a87f5594be208f8532db38cff670c450ed2fea8fcdefcc9a663f78bab962b0065cd1d"), true };
}

static transaction_accessor bip341_signed_tx(
    const data_chunk& signature) NOEXCEPT
{
    const auto unsigned_tx = bip341_unsigned_tx();
    const auto& in = *unsigned_tx.inputs_ptr();
    const auto& out = *unsigned_tx.outputs_ptr();
    const chunk_cptrs stack{ to_shared<data_chunk>(signature) };
    const chain::witness spender{ stack };
    const chain::witness none{};

    const inputs ins
    {
        input{ in[0]->point(), script{}, spender, in[0]->sequence() },
        input{ in[1]->point(), script{}, none, in[1]->sequence() },
        input{ in[2]->point(), script{}, none, in[2]->sequence() },
        input{ in[3]->point(), script{}, none, in[3]->sequence() },
        input{ in[4]->point(), script{}, none, in[4]->sequence() },
        input{ in[5]->point(), script{}, none, in[5]->sequence() },
        input{ in[6]->point(), script{}, none, in[6]->sequence() },
        input{ in[7]->point(), script{}, none, in[7]->sequence() },
        input{ in[8]->point(), script{}, none, in[8]->sequence() }
    };

    const outputs outs
    {
        output{ out[0]->value(), out[0]->script() },
        output{ out[1]->value(), out[1]->script() }
    };

    const transaction_accessor tx
    {
        unsigned_tx.version(), ins, outs, unsigned_tx.locktime()
    };
    const auto& set = *tx.inputs_ptr();
    set[0]->prevout = to_shared(output{ 420000000, { base16_chunk("512053a1f6e454df1aa2776a2814a721372d6258050de330b3c6d10ee8f4e0dda343"), false } });
    set[1]->prevout = to_shared(output{ 462000000, { base16_chunk("5120147c9c57132f6e7ecddba9800bb0c4449251c92a1e60371ee77557b6620f3ea3"), false } });
    set[2]->prevout = to_shared(output{ 294000000, { base16_chunk("76a914751e76e8199196d454941c45d1b3a323f1433bd688ac"), false } });
    set[3]->prevout = to_shared(output{ 504000000, { base16_chunk("5120e4d810fd50586274face62b8a807eb9719cef49c04177cc6b76a9a4251d5450e"), false } });
    set[4]->prevout = to_shared(output{ 630000000, { base16_chunk("512091b64d5324723a985170e4dc5a0f84c041804f2cd12660fa5dec09fc21783605"), false } });
    set[5]->prevout = to_shared(output{ 378000000, { base16_chunk("00147dd65592d0ab2fe0d0257d571abf032cd9db93dc"), false } });
    set[6]->prevout = to_shared(output{ 672000000, { base16_chunk("512075169f4001aa68f15bbed28b218df1d0a62cbbcf1188c6665110c293c907b831"), false } });
    set[7]->prevout = to_shared(output{ 546000000, { base16_chunk("5120712447206d7a5238acc7ff53fbe94a3b64539ad291c7cdbc490b7577e4b17df5"), false } });
    set[8]->prevout = to_shared(output{ 588000000, { base16_chunk("512077e30a5522dd9f894c3f8b8bd4c4b2cf82ca7da8a3ea6a239655c39c050ab220"), false } });
    return tx;
}

static data_chunk bip341_signature() NOEXCEPT
{
    return base16_chunk("ed7c1647cb97379e76892be0cacff57ec4a7102aa24296ca39af7541246d8ff14d38958d4cc1e2e478e4d4a764bbfd835b16d4e314b72937b29833060b87276c03");
}

BC_AUTO_TEST_CASE(script__verify__bip341_key_path_vector__success)
{
    const auto tx = bip341_signed_tx(bip341_signature());
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__bip341_key_path_vector_altered_signature__op_check_sig_schnorr3)
{
    auto signature = bip341_signature();
    signature.front() ^= 0x01_u8;
    const auto tx = bip341_signed_tx(signature);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::op_check_sig_schnorr3);
}

// The key path does not require tapscript [bip341].
BC_AUTO_TEST_CASE(script__verify__bip341_key_path_vector_bip342_off__success)
{
    const auto tx = bip341_signed_tx(bip341_signature());
    BC_REQUIRE_EQUAL(tx.connect({ segwit_rules | flags::bip341_rule }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__bip341_key_path_vector_altered_signature_bip342_off__op_check_sig_schnorr3)
{
    auto signature = bip341_signature();
    signature.front() ^= 0x01_u8;
    const auto tx = bip341_signed_tx(signature);
    BC_REQUIRE_EQUAL(tx.connect({ segwit_rules | flags::bip341_rule }, 0), error::op_check_sig_schnorr3);
}

// BIP341 signing round trips.
// ----------------------------------------------------------------------------
// Key path and script path spends signed by create_endorsement and verified
// by the interpreter.

constexpr auto signing_internal_secret = base16_array("0000000000000000000000000000000000000000000000000000000000000003");
constexpr auto signing_leaf_secret = base16_array("0000000000000000000000000000000000000000000000000000000000000002");
constexpr uint64_t taproot_value = 42;

static ec_xonly signing_xonly(const ec_secret& secret) NOEXCEPT
{
    ec_compressed point{};
    secret_to_public(point, secret);
    return slice<one, ec_compressed_size>(point);
}

static script taproot_leaf() NOEXCEPT
{
    return script{ operations{ operation{ to_chunk(signing_xonly(signing_leaf_secret)), false }, operation{ opcode::checksig } } };
}

static hash_digest taproot_root() NOEXCEPT
{
    return taproot::leaf_hash(tapscript_version, taproot_leaf());
}

static script taproot_prevout(bool& parity) NOEXCEPT
{
    ec_xonly key{};
    taproot::tweak_key(key, parity, signing_xonly(signing_internal_secret), taproot_root());
    return script{ operations{ operation{ opcode::push_positive_1 }, operation{ to_chunk(key), false } } };
}

static transaction_accessor taproot_tx(const chain::witness& witness) NOEXCEPT
{
    bool parity{};
    const inputs ins{ input{ point{ one_hash, 0 }, script{}, witness, max_input_sequence } };
    const outputs outs{ output{ taproot_value, script{} } };
    const transaction_accessor tx{ 2, ins, outs, 0 };
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ taproot_value, taproot_prevout(parity) });
    return tx;
}

static chain::witness key_path_witness(const ec_secret& secret) NOEXCEPT
{
    const auto unsigned_tx = taproot_tx({});
    ec_secret tweaked{};
    endorsement signature{};
    taproot::tweak_secret(tweaked, secret, taproot_root());
    unsigned_tx.create_endorsement(signature, tweaked, {}, 0, coverage::hash_default, null_hash, taproot_rules);
    return chain::witness{ chunk_cptrs{ to_shared<data_chunk>(signature) } };
}

static chain::witness script_path_witness(const ec_secret& secret) NOEXCEPT
{
    bool parity{};
    taproot_prevout(parity);
    const auto unsigned_tx = taproot_tx({});
    endorsement signature{};
    unsigned_tx.create_endorsement(signature, secret, taproot_leaf(), 0, coverage::hash_all, null_hash, taproot_rules);
    const auto control = taproot::control_block(tapscript_version, parity, signing_xonly(signing_internal_secret), {});
    return chain::witness{ chunk_cptrs{ to_shared<data_chunk>(signature), to_shared<data_chunk>(taproot_leaf().to_data(false)), to_shared<data_chunk>(control) } };
}

BC_AUTO_TEST_CASE(script__verify__taproot_key_path_signed__success)
{
    const auto tx = taproot_tx(key_path_witness(signing_internal_secret));
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__taproot_key_path_signed_other_secret__failure)
{
    const auto tx = taproot_tx(key_path_witness(signing_leaf_secret));
    BC_REQUIRE(tx.connect({ taproot_rules }, 0) != error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__taproot_script_path_signed__success)
{
    const auto tx = taproot_tx(script_path_witness(signing_leaf_secret));
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__taproot_script_path_signed_other_secret__failure)
{
    const auto tx = taproot_tx(script_path_witness(signing_internal_secret));
    BC_REQUIRE(tx.connect({ taproot_rules }, 0) != error::script_success);
}

// Leaf version 0xc2.
// ----------------------------------------------------------------------------

constexpr auto csmux_rules = merkle_root_rules | flags::bip_csmux_rule;

// Lone leaf of internal key, as version one script path spend.
static transaction_accessor taproot_leaf_tx(const data_chunk& leaf_script,
    uint8_t leaf_version, const chunk_cptrs& arguments={}) NOEXCEPT
{
    bool parity{};
    ec_xonly key{};
    const script leaf{ leaf_script, false };
    const auto internal = signing_xonly(signing_internal_secret);
    taproot::tweak_key(key, parity, internal, taproot::leaf_hash(leaf_version, leaf));
    const auto control = taproot::control_block(leaf_version, parity, internal, {});
    auto stack = arguments;
    stack.push_back(to_shared<data_chunk>(leaf_script));
    stack.push_back(to_shared<data_chunk>(control));
    const inputs ins{ input{ point{ one_hash, 0 }, script{}, chain::witness{ stack }, max_input_sequence } };
    const outputs outs{ output{ taproot_value, script{} } };
    const transaction_accessor tx{ 2, ins, outs, 0 };
    const script prevout{ script::to_pay_witness_pattern(1, to_chunk(key)) };
    (*tx.inputs_ptr())[0]->prevout = to_shared(output{ taproot_value, prevout });
    return tx;
}

static chunk_cptrs csmux_arguments(const data_chunk& argument) NOEXCEPT
{
    return { to_shared<data_chunk>(argument) };
}

// push(0x42) op_checksig
static const data_chunk csmux_check_sig{ 0x01_u8, 0x42_u8, 0xac_u8 };

// push(0x42) op_checksigverify op_1
static const data_chunk csmux_check_sig_verify{ 0x01_u8, 0x42_u8, 0xad_u8, 0x51_u8 };

// op_0 push(0x42) op_checksigadd
static const data_chunk csmux_check_sig_add{ 0x00_u8, 0x01_u8, 0x42_u8, 0xba_u8 };

// op_0 op_checksig
static const data_chunk csmux_empty_key{ 0x00_u8, 0xac_u8 };

// push(32 bytes) op_checksig
static const data_chunk csmux_xonly_key = build_chunk({ data_chunk{ 0x20_u8 }, data_chunk(ec_xonly_size, 0x42_u8), data_chunk{ 0xac_u8 } });

// op_drop op_1
static const data_chunk csmux_drop{ 0x75_u8, 0x51_u8 };

// Leaf version is unencumbered until csmux activates.
BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_csmux_off__success)
{
    const auto tx = taproot_leaf_tx({ 0x00_u8 }, csmux_leaf_version);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_false__stack_false)
{
    const auto tx = taproot_leaf_tx({ 0x00_u8 }, csmux_leaf_version);
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::stack_false);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_true__success)
{
    const auto tx = taproot_leaf_tx({ 0x51_u8 }, csmux_leaf_version);
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

// Unknown key type is satisfied by any non-empty signature.
BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_unknown_key__success)
{
    const auto tx = taproot_leaf_tx(csmux_check_sig, csmux_leaf_version, csmux_arguments({ 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_unknown_key_empty_signature__stack_false)
{
    const auto tx = taproot_leaf_tx(csmux_check_sig, csmux_leaf_version, csmux_arguments({}));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::stack_false);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_empty_key__op_check_sig_empty_key)
{
    const auto tx = taproot_leaf_tx(csmux_empty_key, csmux_leaf_version, csmux_arguments({ 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::op_check_sig_empty_key);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_verify_unknown_key__success)
{
    const auto tx = taproot_leaf_tx(csmux_check_sig_verify, csmux_leaf_version, csmux_arguments({ 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_verify_empty_signature__op_check_sig_verify1)
{
    const auto tx = taproot_leaf_tx(csmux_check_sig_verify, csmux_leaf_version, csmux_arguments({}));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::op_check_sig_verify1);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_add_unknown_key__success)
{
    const auto tx = taproot_leaf_tx(csmux_check_sig_add, csmux_leaf_version, csmux_arguments({ 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_add_empty_signature__stack_false)
{
    const auto tx = taproot_leaf_tx(csmux_check_sig_add, csmux_leaf_version, csmux_arguments({}));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::stack_false);
}

// 32 byte key is schnorr key under either leaf version.
BC_AUTO_TEST_CASE(script__verify__taproot_tapscript_leaf_xonly_key__op_check_sig_schnorr1)
{
    const auto tx = taproot_leaf_tx(csmux_xonly_key, tapscript_version, csmux_arguments({ 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::op_check_sig_schnorr1);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_xonly_key__op_check_sig_schnorr1)
{
    const auto tx = taproot_leaf_tx(csmux_xonly_key, csmux_leaf_version, csmux_arguments({ 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::op_check_sig_schnorr1);
}

// Stack element limit is 520 under tapscript and 6,000 under csmux.
BC_AUTO_TEST_CASE(script__verify__taproot_tapscript_leaf_element_above_520__invalid_witness_stack)
{
    const auto tx = taproot_leaf_tx(csmux_drop, tapscript_version, csmux_arguments(data_chunk(add1(max_push_data_size), 0x42_u8)));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::invalid_witness_stack);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_element_of_6000__success)
{
    const auto tx = taproot_leaf_tx(csmux_drop, csmux_leaf_version, csmux_arguments(data_chunk(max_csmux_push_size, 0x42_u8)));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_element_above_6000__invalid_witness_stack)
{
    const auto tx = taproot_leaf_tx(csmux_drop, csmux_leaf_version, csmux_arguments(data_chunk(add1(max_csmux_push_size), 0x42_u8)));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::invalid_witness_stack);
}

// push(521 bytes) op_drop op_1
BC_AUTO_TEST_CASE(script__verify__taproot_tapscript_leaf_push_above_520__invalid_push_data_size)
{
    const auto leaf = build_chunk({ data_chunk{ 0x4d_u8, 0x09_u8, 0x02_u8 }, data_chunk(add1(max_push_data_size), 0x42_u8), csmux_drop });
    const auto tx = taproot_leaf_tx(leaf, tapscript_version);
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::invalid_push_data_size);
}

BC_AUTO_TEST_CASE(script__verify__taproot_csmux_leaf_push_above_520__success)
{
    const auto leaf = build_chunk({ data_chunk{ 0x4d_u8, 0x09_u8, 0x02_u8 }, data_chunk(add1(max_push_data_size), 0x42_u8), csmux_drop });
    const auto tx = taproot_leaf_tx(leaf, csmux_leaf_version);
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

// Leaf version is unencumbered under version two until csmux activates.
BC_AUTO_TEST_CASE(script__verify__merkle_root_csmux_leaf_csmux_off__success)
{
    const auto tx = merkle_root_tx({ 0x00_u8 }, csmux_leaf_version);
    BC_REQUIRE_EQUAL(tx.connect({ merkle_root_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_csmux_leaf_false__stack_false)
{
    const auto tx = merkle_root_tx({ 0x00_u8 }, csmux_leaf_version);
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::stack_false);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_csmux_leaf_unknown_key__success)
{
    const auto tx = merkle_root_tx(csmux_check_sig, csmux_leaf_version, csmux_arguments({ 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_csmux_leaf_unknown_key_empty_signature__stack_false)
{
    const auto tx = merkle_root_tx(csmux_check_sig, csmux_leaf_version, csmux_arguments({}));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::stack_false);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_csmux_leaf_element_of_6000__success)
{
    const auto tx = merkle_root_tx(csmux_drop, csmux_leaf_version, csmux_arguments(data_chunk(max_csmux_push_size, 0x42_u8)));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

// Version two is unencumbered without bip360, with or without csmux.
BC_AUTO_TEST_CASE(script__verify__merkle_root_csmux_leaf_bip360_off__success)
{
    const auto tx = merkle_root_tx({ 0x00_u8 }, csmux_leaf_version);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules | flags::bip_csmux_rule }, 0), error::script_success);
}

// BIP340 keys in leaf version 0xc2.
// ----------------------------------------------------------------------------

// push(key) op_checksig
static data_chunk key_leaf(const data_chunk& key) NOEXCEPT
{
    return build_chunk({ data_chunk{ narrow_cast<uint8_t>(key.size()) }, key,
        data_chunk{ 0xac_u8 } });
}

static data_chunk xonly_signed_leaf() NOEXCEPT
{
    return key_leaf(to_chunk(signing_xonly(signing_leaf_secret)));
}

// Signature hash of version two leaf spend.
static hash_digest csmux_hash(const data_chunk& leaf_script,
    uint8_t sighash_flags, key_version version,
    uint8_t leaf_version=csmux_leaf_version) NOEXCEPT
{
    const script leaf{ leaf_script, false };
    const auto leaf_hash = taproot::leaf_hash(leaf_version, leaf);
    const auto tx = merkle_root_tx(leaf_script, csmux_leaf_version);

    hash_digest hash{};
    tx.signature_hash(hash, tx.inputs_ptr()->begin(), leaf, 42,
        to_shared<hash_digest>(leaf_hash), script_version::merkle_root,
        sighash_flags, csmux_rules, version);
    return hash;
}

// Signature with sighash byte, omitted if default.
static chunk_cptrs csmux_endorsement(const data_chunk& signature,
    uint8_t sighash_flags) NOEXCEPT
{
    if (sighash_flags == coverage::hash_default)
        return csmux_arguments(signature);

    return csmux_arguments(build_chunk({ signature,
        data_chunk{ sighash_flags } }));
}

static chunk_cptrs schnorr_endorse(const data_chunk& leaf_script,
    uint8_t sighash_flags, uint8_t leaf_version=csmux_leaf_version) NOEXCEPT
{
    ec_signature signature{};
    schnorr::sign(signature, signing_leaf_secret, csmux_hash(leaf_script,
        sighash_flags, key_version::tapscript, leaf_version), null_hash);
    return csmux_endorsement(to_chunk(signature), sighash_flags);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_xonly_key_signed__success)
{
    const auto leaf = xonly_signed_leaf();
    const auto tx = merkle_root_tx(leaf, csmux_leaf_version, schnorr_endorse(leaf, coverage::hash_all));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_xonly_key_signed_default_sighash__success)
{
    const auto leaf = xonly_signed_leaf();
    const auto tx = merkle_root_tx(leaf, csmux_leaf_version, schnorr_endorse(leaf, coverage::hash_default));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_xonly_key_signed_explicit_default_sighash__op_check_sig_schnorr1)
{
    const auto leaf = xonly_signed_leaf();
    const auto signature = schnorr_endorse(leaf, coverage::hash_default).front();
    const auto tx = merkle_root_tx(leaf, csmux_leaf_version, csmux_arguments(build_chunk({ *signature, data_chunk{ coverage::hash_default } })));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::op_check_sig_schnorr1);
}

// Signature commits to leaf version.
BC_AUTO_TEST_CASE(script__verify__merkle_root_xonly_key_signed_tapscript_leaf__op_check_sig_schnorr3)
{
    const auto leaf = xonly_signed_leaf();
    const auto tx = merkle_root_tx(leaf, csmux_leaf_version, schnorr_endorse(leaf, coverage::hash_all, tapscript_version));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::op_check_sig_schnorr3);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_xonly_key_signed_other_leaf__op_check_sig_schnorr3)
{
    const auto leaf = xonly_signed_leaf();
    const auto other = build_chunk({ leaf, data_chunk{ 0x61 } });
    const auto tx = merkle_root_tx(other, csmux_leaf_version, schnorr_endorse(leaf, coverage::hash_all));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::op_check_sig_schnorr3);
}

BC_AUTO_TEST_CASE(script__verify__taproot_xonly_key_invalid_signature__op_check_sig_schnorr3)
{
    const auto tx = taproot_leaf_tx(xonly_signed_leaf(), csmux_leaf_version, csmux_arguments(build_chunk({ data_chunk(ec_signature_size, 0x42_u8), data_chunk{ 0x01_u8 } })));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::op_check_sig_schnorr3);
}

// SHRINCS keys in leaf version 0xc2.
// ----------------------------------------------------------------------------

constexpr auto panic_rules = csmux_rules | flags::bip_panic_rule;
constexpr shrincs128::secret_t shrincs_secret{ 0x42 };
static const data_chunk shrincs_null_key(array_count<shrincs128::public_t>, 0x42_u8);
static const data_chunk shrincs_stateless(shrincs128::stateless_size, 0xff_u8);

static data_chunk shrincs_signed_leaf() NOEXCEPT
{
    return key_leaf(to_chunk(shrincs128::to_public(shrincs_secret)));
}

// Stateless signature of version two leaf spend.
static chunk_cptrs shrincs_endorse(const data_chunk& leaf_script,
    uint8_t sighash_flags, key_version version=key_version::shrincs) NOEXCEPT
{
    shrincs128::stateless_t signature{};
    shrincs128::sign(signature, shrincs_secret,
        shrincs128::to_public(shrincs_secret), csmux_hash(leaf_script,
        sighash_flags, version), shrincs_tapscript_context);
    return csmux_endorsement(to_chunk(signature), sighash_flags);
}

// Key is unknown type unless csmux and panic are active.
BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_panic_off__success)
{
    const auto tx = merkle_root_tx(key_leaf(shrincs_null_key), csmux_leaf_version, csmux_arguments({ 0x42_u8, 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ csmux_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_csmux_off__success)
{
    const auto tx = merkle_root_tx(key_leaf(shrincs_null_key), csmux_leaf_version, csmux_arguments({ 0x42_u8, 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ merkle_root_rules | flags::bip_panic_rule }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_tapscript_leaf__success)
{
    const auto tx = merkle_root_tx(key_leaf(shrincs_null_key), tapscript_version, csmux_arguments({ 0x42_u8, 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_empty_signature__stack_false)
{
    const auto tx = merkle_root_tx(key_leaf(shrincs_null_key), csmux_leaf_version, csmux_arguments({}));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::stack_false);
}

// Cost is charged before signature is parsed.
BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_over_budget__op_check_shrincs_signature1)
{
    const auto tx = merkle_root_tx(key_leaf(shrincs_null_key), csmux_leaf_version, csmux_arguments({ 0x42_u8, 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::op_check_shrincs_signature1);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_other_size__op_check_shrincs_signature2)
{
    const auto tx = merkle_root_tx(key_leaf(shrincs_null_key), csmux_leaf_version, csmux_arguments(data_chunk(1000, 0x42_u8)));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::op_check_shrincs_signature2);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_explicit_default_sighash__op_check_shrincs_signature2)
{
    const auto tx = merkle_root_tx(key_leaf(shrincs_null_key), csmux_leaf_version, csmux_arguments(build_chunk({ shrincs_stateless, data_chunk{ coverage::hash_default } })));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::op_check_shrincs_signature2);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_undefined_sighash__op_check_shrincs_signature2)
{
    const auto tx = merkle_root_tx(key_leaf(shrincs_null_key), csmux_leaf_version, csmux_arguments(build_chunk({ shrincs_stateless, data_chunk{ 0x04_u8 } })));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::op_check_shrincs_signature2);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_invalid_signature__op_check_shrincs_signature4)
{
    const auto tx = merkle_root_tx(key_leaf(shrincs_null_key), csmux_leaf_version, csmux_arguments(shrincs_stateless));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::op_check_shrincs_signature4);
}

// Valid in leaf of either output type.
BC_AUTO_TEST_CASE(script__verify__taproot_shrincs_key_bip360_off__op_check_shrincs_signature4)
{
    const auto tx = taproot_leaf_tx(key_leaf(shrincs_null_key), csmux_leaf_version, csmux_arguments(shrincs_stateless));
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules | flags::bip_csmux_rule | flags::bip_panic_rule }, 0), error::op_check_shrincs_signature4);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_signed__success)
{
    const auto leaf = shrincs_signed_leaf();
    const auto tx = merkle_root_tx(leaf, csmux_leaf_version, shrincs_endorse(leaf, coverage::hash_all));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_signed_default_sighash__success)
{
    const auto leaf = shrincs_signed_leaf();
    const auto tx = merkle_root_tx(leaf, csmux_leaf_version, shrincs_endorse(leaf, coverage::hash_default));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::script_success);
}

// Signature commits to leaf, so invalid for another.
BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_signed_other_leaf__op_check_shrincs_signature4)
{
    const auto leaf = shrincs_signed_leaf();
    const auto other = build_chunk({ leaf, data_chunk{ 0x61 } });
    const auto tx = merkle_root_tx(other, csmux_leaf_version, shrincs_endorse(leaf, coverage::hash_all));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::op_check_shrincs_signature4);
}

// Signature commits to key version.
BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_signed_tapscript_key_version__op_check_shrincs_signature4)
{
    const auto leaf = shrincs_signed_leaf();
    const auto tx = merkle_root_tx(leaf, csmux_leaf_version, shrincs_endorse(leaf, coverage::hash_all, key_version::tapscript));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::op_check_shrincs_signature4);
}

BC_AUTO_TEST_CASE(script__verify__taproot_shrincs_key_signed__success)
{
    const auto leaf_script = shrincs_signed_leaf();
    const script leaf{ leaf_script, false };
    const auto leaf_hash = taproot::leaf_hash(csmux_leaf_version, leaf);
    const auto unsigned_tx = taproot_leaf_tx(leaf_script, csmux_leaf_version);
    hash_digest hash{};
    shrincs128::stateless_t signature{};
    unsigned_tx.signature_hash(hash, unsigned_tx.inputs_ptr()->begin(), leaf, taproot_value, to_shared<hash_digest>(leaf_hash), script_version::taproot, coverage::hash_all, panic_rules, key_version::shrincs);
    shrincs128::sign(signature, shrincs_secret, shrincs128::to_public(shrincs_secret), hash, shrincs_tapscript_context);
    const auto tx = taproot_leaf_tx(leaf_script, csmux_leaf_version, csmux_arguments(build_chunk({ signature, data_chunk{ coverage::hash_all } })));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::script_success);
}

// push(key) op_checksigverify (twice) op_1
BC_AUTO_TEST_CASE(script__verify__merkle_root_shrincs_key_signed_twice__success)
{
    const auto key = build_chunk({ data_chunk{ 0x30_u8 }, shrincs128::to_public(shrincs_secret), data_chunk{ 0xad_u8 } });
    const auto leaf = build_chunk({ key, key, data_chunk{ 0x51_u8 } });
    const auto endorsement = shrincs_endorse(leaf, coverage::hash_all).front();
    const auto tx = merkle_root_tx(leaf, csmux_leaf_version, { endorsement, endorsement });
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::script_success);
}

// P-521 keys in leaf version 0xc2.
// ----------------------------------------------------------------------------

constexpr auto p521_rules = csmux_rules | flags::bip_p521_rule;
constexpr secp521r1_schnorr::secret_t p521_secret{ 0x00, 0x42 };
static const data_chunk p521_null_key(array_count<secp521r1_schnorr::key_t>, 0x42_u8);
static const data_chunk p521_null_signature(array_count<secp521r1_schnorr::signature_t>, 0x42_u8);

static data_chunk p521_signed_leaf() NOEXCEPT
{
    secp521r1_schnorr::key_t key{};
    secp521r1_schnorr::public_key(key, p521_secret);
    return key_leaf(to_chunk(key));
}

static chunk_cptrs p521_endorse(const data_chunk& leaf_script,
    uint8_t sighash_flags) NOEXCEPT
{
    secp521r1_schnorr::signature_t signature{};
    secp521r1_schnorr::sign(signature, p521_secret, csmux_hash(leaf_script,
        sighash_flags, key_version::p521), {});
    return csmux_endorsement(to_chunk(signature), sighash_flags);
}

// Key is unknown type unless csmux and p521 are active.
BC_AUTO_TEST_CASE(script__verify__merkle_root_p521_key_p521_off__success)
{
    const auto tx = merkle_root_tx(key_leaf(p521_null_key), csmux_leaf_version, csmux_arguments({ 0x42_u8, 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ panic_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_p521_key_tapscript_leaf__success)
{
    const auto tx = merkle_root_tx(key_leaf(p521_null_key), tapscript_version, csmux_arguments({ 0x42_u8, 0x01_u8 }));
    BC_REQUIRE_EQUAL(tx.connect({ p521_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_p521_key_other_size__op_check_p521_signature2)
{
    const auto tx = merkle_root_tx(key_leaf(p521_null_key), csmux_leaf_version, csmux_arguments(build_chunk({ p521_null_signature, data_chunk{ 0x01_u8, 0x01_u8 } })));
    BC_REQUIRE_EQUAL(tx.connect({ p521_rules }, 0), error::op_check_p521_signature2);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_p521_key_invalid_signature__op_check_p521_signature4)
{
    const auto tx = merkle_root_tx(key_leaf(p521_null_key), csmux_leaf_version, csmux_arguments(p521_null_signature));
    BC_REQUIRE_EQUAL(tx.connect({ p521_rules }, 0), error::op_check_p521_signature4);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_p521_key_signed__success)
{
    const auto leaf = p521_signed_leaf();
    const auto tx = merkle_root_tx(leaf, csmux_leaf_version, p521_endorse(leaf, coverage::hash_all));
    BC_REQUIRE_EQUAL(tx.connect({ p521_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_p521_key_signed_default_sighash__success)
{
    const auto leaf = p521_signed_leaf();
    const auto tx = merkle_root_tx(leaf, csmux_leaf_version, p521_endorse(leaf, coverage::hash_default));
    BC_REQUIRE_EQUAL(tx.connect({ p521_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__merkle_root_p521_key_signed_other_leaf__op_check_p521_signature4)
{
    const auto leaf = p521_signed_leaf();
    const auto other = build_chunk({ leaf, data_chunk{ 0x61 } });
    const auto tx = merkle_root_tx(other, csmux_leaf_version, p521_endorse(leaf, coverage::hash_all));
    BC_REQUIRE_EQUAL(tx.connect({ p521_rules }, 0), error::op_check_p521_signature4);
}

// Script assets.
// ----------------------------------------------------------------------------

static transaction_accessor asset_tx(const script_asset& asset) NOEXCEPT
{
    data_chunk tx{};
    decode_base16(tx, asset.transaction);
    const transaction_accessor out{ tx, true };
    if (!out.is_valid() || out.inputs_ptr()->size() != asset.prevouts.size())
        return {};

    auto input = out.inputs_ptr()->begin();
    for (const auto& prevout: asset.prevouts)
    {
        data_chunk bytes{};
        decode_base16(bytes, prevout);
        (*input++)->prevout = to_shared<output>(bytes);
    }

    return out;
}

BC_AUTO_TEST_CASE(script__connect__valid_script_assets__success)
{
    for (const auto& asset: valid_script_assets)
    {
        const auto tx = asset_tx(asset);
        BC_REQUIRE_MESSAGE(tx.is_valid(), asset.description);
        BC_CHECK_MESSAGE(tx.connect({ asset.rules }, asset.index) == error::script_success, asset.description);
    }
}

BC_AUTO_TEST_CASE(script__connect__invalid_script_assets__failure)
{
    for (const auto& asset: invalid_script_assets)
    {
        const auto tx = asset_tx(asset);
        BC_REQUIRE_MESSAGE(tx.is_valid(), asset.description);
        BC_CHECK_MESSAGE(tx.connect({ asset.rules }, asset.index) != error::script_success, asset.description);
    }
}

// Signature batching.
// ----------------------------------------------------------------------------
// Batching fabricates sigop success and defers adjudication
// to accumulator, so batched connect must never differ from
// inline connect except in when verdict is reached.

constexpr uint64_t batch_value = 42;
constexpr auto batch_secret = base16_array("0000000000000000000000000000000000000000000000000000000000000001");

static script batch_prevout_script() NOEXCEPT
{
    ec_compressed public_key{};
    secret_to_public(public_key, batch_secret);
    const operations ops
    {
        operation{ to_chunk(public_key), false },
        operation{ opcode::checksig }
    };
    return script{ ops };
}

static transaction_accessor batch_tx(bool valid) NOEXCEPT
{
    const auto prevout_script = batch_prevout_script();
    const inputs ins
    {
        input{ point{ one_hash, 0 }, script{}, max_input_sequence }
    };
    const outputs outs{ output{ batch_value, script{} } };
    const transaction_accessor unsigned_tx{ 1, ins, outs, 0 };

    hash_digest sighash{};
    const auto it = unsigned_tx.inputs_ptr()->cbegin();
    const auto version = script_version::unversioned;
    unsigned_tx.signature_hash(sighash, it, prevout_script, batch_value, {},
        version, coverage::hash_all, flags::no_rules);

    // Signing different digest yields well-formed signature that fails
    // verification, as opposed to one that fails to decode.
    auto digest = sighash;
    if (!valid)
        digest.front() ^= 0x01_u8;

    ec_signature signature{};
    ecdsa::sign(signature, batch_secret, digest);
    der_signature der{};
    ecdsa::encode_signature(der, signature);

    auto endorsement = to_chunk(der);
    endorsement.push_back(coverage::hash_all);

    const script input_script{ operations{ operation{ endorsement, false } } };
    const inputs signed_ins
    {
        input{ point{ one_hash, 0 }, input_script, max_input_sequence }
    };
    const transaction_accessor tx{ 1, signed_ins, outs, 0 };
    const output prevout{ batch_value, prevout_script };
    (*tx.inputs_ptr())[0]->prevout = to_shared(prevout);
    return tx;
}

BC_AUTO_TEST_CASE(script__verify__p2pk_valid_signature_unbatched__success)
{
    const auto tx = batch_tx(true);
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__p2pk_invalid_signature_unbatched__stack_false)
{
    const auto tx = batch_tx(false);
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0), error::stack_false);
}

BC_AUTO_TEST_CASE(script__verify__p2pk_valid_signature_batched__success_and_verifies)
{
    auto& rows = signatures::ecdsa_rows();
    rows.clear();

    const signatures capture{ true };
    const auto tx = batch_tx(true);
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0, capture), error::script_success);
    BC_REQUIRE(capture.batched.load());
    BC_REQUIRE(!capture.faulted.load());
    BC_REQUIRE_EQUAL(rows.rows(), one);
    BC_REQUIRE(rows.verify());
    rows.clear();
}

// Sigop fabricates success, so invalid signature is caught only by accumulator.
BC_AUTO_TEST_CASE(script__verify__p2pk_invalid_signature_batched__success_but_fails_verify)
{
    auto& rows = signatures::ecdsa_rows();
    rows.clear();

    const signatures capture{ true };
    const auto tx = batch_tx(false);
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0, capture), error::script_success);
    BC_REQUIRE(capture.batched.load());
    BC_REQUIRE_EQUAL(rows.rows(), one);
    BC_REQUIRE(!rows.verify());
    rows.clear();
}

static script batch_multisig_script() NOEXCEPT
{
    ec_compressed public_key{};
    secret_to_public(public_key, batch_secret);
    const auto positive1 = operation::opcode_from_positive(1_u8);
    const operations ops
    {
        operation{ positive1 },
        operation{ to_chunk(public_key), false },
        operation{ positive1 },
        operation{ opcode::checkmultisig }
    };

    return script{ ops };
}

static transaction_accessor batch_multisig_tx(bool valid) NOEXCEPT
{
    const auto prevout_script = batch_multisig_script();
    const inputs ins
    {
        input{ point{ one_hash, 0 }, script{}, max_input_sequence }
    };
    const outputs outs{ output{ batch_value, script{} } };
    const transaction_accessor unsigned_tx{ 1, ins, outs, 0 };

    hash_digest sighash{};
    const auto it = unsigned_tx.inputs_ptr()->cbegin();
    const auto version = script_version::unversioned;
    unsigned_tx.signature_hash(sighash, it, prevout_script, batch_value, {},
        version, coverage::hash_all, flags::no_rules);

    auto digest = sighash;
    if (!valid)
        digest.front() ^= 0x01_u8;

    ec_signature signature{};
    ecdsa::sign(signature, batch_secret, digest);
    der_signature der{};
    ecdsa::encode_signature(der, signature);

    auto endorsement = to_chunk(der);
    endorsement.push_back(coverage::hash_all);

    const operations in_ops
    {
        operation{ data_chunk{}, true },
        operation{ endorsement, false }
    };
    const script input_script{ in_ops };
    const inputs signed_ins
    {
        input{ point{ one_hash, 0 }, input_script, max_input_sequence }
    };
    const transaction_accessor tx{ 1, signed_ins, outs, 0 };
    const output prevout{ batch_value, prevout_script };
    (*tx.inputs_ptr())[0]->prevout = to_shared(prevout);
    return tx;
}

BC_AUTO_TEST_CASE(script__verify__multisig_valid_signature_unbatched__success)
{
    const auto tx = batch_multisig_tx(true);
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__multisig_invalid_signature_unbatched__stack_false)
{
    const auto tx = batch_multisig_tx(false);
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0), error::stack_false);
}

BC_AUTO_TEST_CASE(script__verify__multisig_valid_signature_batched__success_and_verifies)
{
    auto& rows = signatures::ecdsa_rows();
    rows.clear();

    const signatures capture{ true };
    const auto tx = batch_multisig_tx(true);
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0, capture), error::script_success);
    BC_REQUIRE(capture.batched.load());
    BC_REQUIRE(!rows.empty());
    BC_REQUIRE(rows.verify());
    rows.clear();
}

BC_AUTO_TEST_CASE(script__verify__multisig_invalid_signature_batched__success_but_fails_verify)
{
    auto& rows = signatures::ecdsa_rows();
    rows.clear();

    const signatures capture{ true };
    const auto tx = batch_multisig_tx(false);
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0, capture), error::script_success);
    BC_REQUIRE(capture.batched.load());
    BC_REQUIRE(!rows.empty());
    BC_REQUIRE(!rows.verify());
    rows.clear();
}

static data_chunk multisig_endorsement(const transaction& tx,
    const script& subscript) NOEXCEPT
{
    hash_digest sighash{};
    const auto it = tx.inputs_ptr()->cbegin();
    const auto version = script_version::unversioned;
    tx.signature_hash(sighash, it, subscript, batch_value, {}, version,
        coverage::hash_all, flags::no_rules);

    ec_signature signature{};
    ecdsa::sign(signature, batch_secret, sighash);
    der_signature der{};
    ecdsa::encode_signature(der, signature);

    auto endorsement = to_chunk(der);
    endorsement.push_back(coverage::hash_all);
    return endorsement;
}

// Each multisig op strips its own endorsements from its subscript, so with
// first endorsement embedded in script the two subscripts differ. Hash cached
// (same sighash flags) by first op must not be reused by second.
BC_AUTO_TEST_CASE(script__verify__multisig_distinct_stripped_subscripts__success)
{
    ec_compressed public_key{};
    secret_to_public(public_key, batch_secret);
    const auto key = to_chunk(public_key);
    const auto positive1 = operation::opcode_from_positive(1_u8);
    const operations tail
    {
        operation{ opcode::drop },
        operation{ positive1 },
        operation{ key, false },
        operation{ positive1 },
        operation{ opcode::checkmultisigverify },
        operation{ positive1 },
        operation{ key, false },
        operation{ positive1 },
        operation{ opcode::checkmultisig }
    };

    const inputs ins
    {
        input{ point{ one_hash, 0 }, script{}, max_input_sequence }
    };
    const outputs outs{ output{ batch_value, script{} } };
    const transaction unsigned_tx{ 1, ins, outs, 0 };

    // First endorsement commits to the script stripped of itself.
    const auto first = multisig_endorsement(unsigned_tx, script{ tail });

    // Second endorsement commits to the full script (it is not embedded).
    auto ops = tail;
    ops.insert(ops.cbegin(), operation{ first, false });
    const script prevout_script{ ops };
    const auto second = multisig_endorsement(unsigned_tx, prevout_script);

    const operations in_ops
    {
        operation{ data_chunk{}, true },
        operation{ second, false },
        operation{ data_chunk{}, true },
        operation{ first, false }
    };
    const inputs signed_ins
    {
        input{ point{ one_hash, 0 }, script{ in_ops }, max_input_sequence }
    };
    const transaction_accessor tx{ 1, signed_ins, outs, 0 };
    const output prevout{ batch_value, prevout_script };
    (*tx.inputs_ptr())[0]->prevout = to_shared(prevout);
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0), error::script_success);
}

static ec_xonly batch_xonly() NOEXCEPT
{
    ec_compressed public_key{};
    secret_to_public(public_key, batch_secret);
    const auto xonly = std::next(public_key.data());
    return unsafe_array_cast<uint8_t, ec_xonly_size>(xonly);
}

static transaction_accessor batch_taproot_tx(bool valid) NOEXCEPT
{
    const auto program = to_chunk(batch_xonly());
    const script prevout_script{ script::to_pay_witness_pattern(1, program) };
    const outputs outs{ output{ batch_value, script{} } };
    const chain::witness none{};
    const inputs ins
    {
        input{ point{ one_hash, 0 }, script{}, none, max_input_sequence }
    };
    const transaction_accessor unsigned_tx{ 1, ins, outs, 0 };
    const output prevout{ batch_value, prevout_script };
    (*unsigned_tx.inputs_ptr())[0]->prevout = to_shared(prevout);

    hash_digest sighash{};
    const auto it = unsigned_tx.inputs_ptr()->cbegin();
    const auto version = script_version::taproot;
    unsigned_tx.signature_hash(sighash, it, prevout_script, batch_value, {},
        version, coverage::hash_default, taproot_rules);

    auto digest = sighash;
    if (!valid)
        digest.front() ^= 0x01_u8;

    ec_signature signature{};
    schnorr::sign(signature, batch_secret, digest, {});

    const chunk_cptrs stack{ to_shared<data_chunk>(to_chunk(signature)) };
    const chain::witness spender{ stack };
    const inputs signed_ins
    {
        input{ point{ one_hash, 0 }, script{}, spender, max_input_sequence }
    };
    const transaction_accessor tx{ 1, signed_ins, outs, 0 };
    (*tx.inputs_ptr())[0]->prevout = to_shared(prevout);
    return tx;
}

BC_AUTO_TEST_CASE(script__verify__taproot_key_path_valid_signature__success)
{
    const auto tx = batch_taproot_tx(true);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__taproot_key_path_wrong_signature__op_check_sig_schnorr3)
{
    const auto tx = batch_taproot_tx(false);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::op_check_sig_schnorr3);
}

BC_AUTO_TEST_CASE(script__verify__taproot_valid_signature_batched__success_and_verifies)
{
    auto& rows = signatures::schnorr_rows();
    rows.clear();

    const signatures capture{ true };
    const auto tx = batch_taproot_tx(true);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0, capture), error::script_success);
    BC_REQUIRE(capture.batched.load());
    BC_REQUIRE(!rows.empty());
    BC_REQUIRE(rows.verify());
    rows.clear();
}

BC_AUTO_TEST_CASE(script__verify__taproot_invalid_signature_batched__success_but_fails_verify)
{
    auto& rows = signatures::schnorr_rows();
    rows.clear();

    const signatures capture{ true };
    const auto tx = batch_taproot_tx(false);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0, capture), error::script_success);
    BC_REQUIRE(capture.batched.load());
    BC_REQUIRE(!rows.empty());
    BC_REQUIRE(!rows.verify());
    rows.clear();
}

// Tapscript threshold batching.
// ----------------------------------------------------------------------------
// Script path spend of <key0> checksig <key1> checksigadd 2 numequal, whose
// terminal comparison is satisfied at exactly captured sigop count.

class taproot_accessor
  : public taproot
{
public:
    using taproot::tweak_hash;
};

constexpr auto threshold_secret = base16_array("0000000000000000000000000000000000000000000000000000000000000002");
constexpr auto internal_secret = base16_array("0000000000000000000000000000000000000000000000000000000000000003");

static ec_xonly to_xonly(const ec_secret& secret) NOEXCEPT
{
    ec_compressed public_key{};
    secret_to_public(public_key, secret);
    const auto xonly = std::next(public_key.data());
    return unsafe_array_cast<uint8_t, ec_xonly_size>(xonly);
}

static script threshold_leaf() NOEXCEPT
{
    const operations ops
    {
        operation{ to_chunk(to_xonly(batch_secret)), false },
        operation{ opcode::checksig },
        operation{ to_chunk(to_xonly(threshold_secret)), false },
        operation{ opcode::checksigadd },
        operation{ opcode::push_positive_2 },
        operation{ opcode::numequal }
    };

    return script{ ops };
}

// Commits the leaf to the output key, returning the spending control block.
static data_chunk threshold_control(ec_xonly& out_key) NOEXCEPT
{
    const auto internal = to_xonly(internal_secret);
    const auto leaf = taproot::leaf_hash(tapscript_version, threshold_leaf());
    const auto tweak = taproot_accessor::tweak_hash(internal, leaf);

    // The internal key lifts to even parity [bip341].
    ec_compressed point{};
    point.front() = 0x02_u8;
    std::copy(internal.cbegin(), internal.cend(), std::next(point.begin()));
    /* bool */ ec_add(point, tweak);

    const auto tweaked = std::next(point.data());
    out_key = unsafe_array_cast<uint8_t, ec_xonly_size>(tweaked);
    const auto parity = to_int<uint8_t>(point.front() == 0x03_u8);

    data_chunk control{ bit_or<uint8_t>(tapscript_version, parity) };
    control.insert(control.cend(), internal.cbegin(), internal.cend());
    return control;
}

static transaction_accessor threshold_tx(bool valid) NOEXCEPT
{
    ec_xonly out_key{};
    const auto control = threshold_control(out_key);
    const auto leaf_script = threshold_leaf();
    const auto program = to_chunk(out_key);
    const script prevout_script{ script::to_pay_witness_pattern(1, program) };
    const outputs outs{ output{ batch_value, script{} } };
    const chain::witness none{};
    const inputs ins
    {
        input{ point{ one_hash, 0 }, script{}, none, max_input_sequence }
    };
    const transaction_accessor unsigned_tx{ 1, ins, outs, 0 };
    const output prevout{ batch_value, prevout_script };
    (*unsigned_tx.inputs_ptr())[0]->prevout = to_shared(prevout);

    hash_digest sighash{};
    const auto it = unsigned_tx.inputs_ptr()->cbegin();
    const auto leaf = to_shared(taproot::leaf_hash(tapscript_version,
        leaf_script));
    unsigned_tx.signature_hash(sighash, it, leaf_script, batch_value, leaf,
        script_version::taproot, coverage::hash_default, taproot_rules);

    auto digest = sighash;
    if (!valid)
        digest.front() ^= 0x01_u8;

    ec_signature signature0{};
    ec_signature signature1{};
    schnorr::sign(signature0, batch_secret, sighash, {});
    schnorr::sign(signature1, threshold_secret, digest, {});

    // Stack top is the checksig endorsement, the checksigadd below it.
    const chunk_cptrs stack
    {
        to_shared<data_chunk>(to_chunk(signature1)),
        to_shared<data_chunk>(to_chunk(signature0)),
        to_shared<data_chunk>(leaf_script.to_data(false)),
        to_shared<data_chunk>(control)
    };

    const chain::witness spender{ stack };
    const inputs signed_ins
    {
        input{ point{ one_hash, 0 }, script{}, spender, max_input_sequence }
    };
    const transaction_accessor tx{ 1, signed_ins, outs, 0 };
    (*tx.inputs_ptr())[0]->prevout = to_shared(prevout);
    return tx;
}

BC_AUTO_TEST_CASE(script__verify__tapscript_threshold_unbatched__success)
{
    const auto tx = threshold_tx(true);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::script_success);
}

BC_AUTO_TEST_CASE(script__verify__tapscript_threshold_wrong_signature__op_check_sig_add6)
{
    const auto tx = threshold_tx(false);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0), error::op_check_sig_add6);
}

BC_AUTO_TEST_CASE(script__verify__tapscript_threshold_batched__success_and_verifies)
{
    auto& rows = signatures::schnorr_rows();
    rows.clear();

    const signatures capture{ true };
    const auto tx = threshold_tx(true);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0, capture), error::script_success);
    BC_REQUIRE(capture.batched.load());
    BC_REQUIRE_EQUAL(rows.rows().size(), two);
    BC_REQUIRE_EQUAL(rows.thresholds(), two);
    BC_REQUIRE(rows.verify());
    rows.clear();
}

BC_AUTO_TEST_CASE(script__verify__tapscript_threshold_batched_wrong_signature__success_but_fails_verify)
{
    auto& rows = signatures::schnorr_rows();
    rows.clear();

    const signatures capture{ true };
    const auto tx = threshold_tx(false);
    BC_REQUIRE_EQUAL(tx.connect({ taproot_rules }, 0, capture), error::script_success);
    BC_REQUIRE(capture.batched.load());
    BC_REQUIRE_EQUAL(rows.rows().size(), two);
    BC_REQUIRE(!rows.verify());
    rows.clear();
}

// An input script is never batchable, so a disabled capture changes nothing.
BC_AUTO_TEST_CASE(script__verify__p2pk_capture_disabled__no_rows)
{
    auto& rows = signatures::ecdsa_rows();
    rows.clear();

    const signatures capture{};
    const auto tx = batch_tx(true);
    BC_REQUIRE_EQUAL(tx.connect({ flags::no_rules }, 0, capture), error::script_success);
    BC_REQUIRE(!capture.batched.load());
    BC_REQUIRE(rows.empty());
}

BC_AUTO_TEST_SUITE_END()
