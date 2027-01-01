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
#include "test.hpp"

BC_AUTO_TEST_SUITE(settings_tests)

const chain::checkpoint::list mainnet_checkpoints
{
    { "00000ac5927c594d49cc0bdb81759d0da8297eb614683d3acb62f0703b639023", 0 },
    { "0000000007f3f37410d5f7e71a07bf09bb802d5af6726fc891f0248ad857708c", 800000 }
};

// constructors
// ----------------------------------------------------------------------------

BC_AUTO_TEST_CASE(settings__construct__default_context__expected)
{
    settings configuration;
    BC_REQUIRE(configuration.network == chain::selection::none);
    BC_REQUIRE_EQUAL(configuration.block_spacing_seconds, 60u);
    BC_REQUIRE_EQUAL(configuration.timestamp_limit_seconds, 7200u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval_seconds, 1209600u);
    BC_REQUIRE_EQUAL(configuration.minimum_timespan(), 302400u);
    BC_REQUIRE_EQUAL(configuration.maximum_timespan(), 4838400u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval(), 20160u);
    BC_REQUIRE_EQUAL(configuration.first_version, 1u);
    BC_REQUIRE_EQUAL(configuration.bip34_version, 2u);
    BC_REQUIRE_EQUAL(configuration.bip66_version, 3u);
    BC_REQUIRE_EQUAL(configuration.bip65_version, 4u);
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit0, bit_right<uint32_t>(0));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit1, bit_right<uint32_t>(1));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit2, bit_right<uint32_t>(2));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit3, bit_right<uint32_t>(3));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit4, bit_right<uint32_t>(4));
    BC_REQUIRE_EQUAL(configuration.bip9_version_base, 0x20000000u);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy(), 51'200'000'000_u64);
    BC_REQUIRE_EQUAL(configuration.bitcoin_to_satoshi(1), 100000000u);
}

BC_AUTO_TEST_CASE(settings__construct__mainnet_context__expected)
{
    settings configuration(chain::selection::mainnet);
    BC_REQUIRE(configuration.network == chain::selection::mainnet);
    BC_REQUIRE_EQUAL(configuration.block_spacing_seconds, 60u);
    BC_REQUIRE_EQUAL(configuration.timestamp_limit_seconds, 7200u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval_seconds, 1209600u);
    BC_REQUIRE_EQUAL(configuration.proof_of_work_limit, 504365055u);
    BC_REQUIRE_EQUAL(configuration.minimum_timespan(), 302400u);
    BC_REQUIRE_EQUAL(configuration.maximum_timespan(), 4838400u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval(), 20160u);
    const chain::block genesis_block = configuration.genesis_block;
    BC_REQUIRE_EQUAL(encode_base16(genesis_block.to_data(false)), "700000000000000000000000000000000000000000000000000000000000000000000000bb2866aaca46c4428ad08b57bc9d1493abaf64724b6c3052a7c8f958df68e93ced3d2b53ffff0f1e835b03000101000000010000000000000000000000000000000000000000000000000000000000000000ffffffff3a04ffff001d0104325072657373757265206d75737420626520707574206f6e20566c6164696d697220507574696e206f766572204372696d6561ffffffff010000000000000000434104678afdb0fe5548271967f1a67130b7105cd6a828e03909a67962e0ea1f61deb649f6bc3f4cef38c4f35504e51ec112de5c384df7ba0b8d578a4c702b6bf11d5fac00000000");
    BC_REQUIRE_EQUAL(configuration.first_version, 1u);
    BC_REQUIRE_EQUAL(configuration.bip34_version, 2u);
    BC_REQUIRE_EQUAL(configuration.bip66_version, 3u);
    BC_REQUIRE_EQUAL(configuration.bip65_version, 4u);
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit0, bit_right<uint32_t>(0));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit1, bit_right<uint32_t>(1));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit2, bit_right<uint32_t>(2));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit3, bit_right<uint32_t>(3));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit4, bit_right<uint32_t>(4));
    BC_REQUIRE_EQUAL(configuration.bip9_version_base, 0x20000000u);
    BC_REQUIRE_EQUAL(configuration.bip16_activation_time, 1333238400u);
    BC_REQUIRE_EQUAL(configuration.bip34_activation_threshold, 750u);
    BC_REQUIRE_EQUAL(configuration.bip34_enforcement_threshold, 950u);
    BC_REQUIRE_EQUAL(configuration.bip34_activation_sample, 1000u);
    BC_REQUIRE(!configuration.forks.bip90);
    BC_REQUIRE_EQUAL(configuration.bip90_bip34_height, 800000u);
    BC_REQUIRE(configuration.forks.bip54_timewarp);
    BC_REQUIRE(configuration.forks.bip54_timespan);
    BC_REQUIRE(configuration.forks.bip54_sigops);
    BC_REQUIRE(configuration.forks.bip54_txsize);
    BC_REQUIRE(configuration.forks.bip54_coinbase);
    BC_REQUIRE(!configuration.forks.bip360);
    BC_REQUIRE(!configuration.forks.bip_csmux);
    BC_REQUIRE(!configuration.forks.bip_panic);
    BC_REQUIRE(!configuration.forks.bip_p521);
    BC_REQUIRE_EQUAL(configuration.bip9_bit3_deployment.threshold, 0u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit4_deployment.start, 1814400000u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit4_deployment.timeout, 1822348800u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit4_deployment.threshold, 1815u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit4_deployment.activation_height, 1032192u);
    BC_REQUIRE(configuration.bip9_bit4_deployment.speedy);
    BC_REQUIRE_EQUAL(configuration.bip90_bip65_height, 2464000u);
    BC_REQUIRE_EQUAL(configuration.bip90_bip66_height, 800000u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit0_deployment.threshold, 1916u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit1_deployment.threshold, 1916u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit2_deployment.threshold, 1815u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit2_deployment.activation_height, 709632u);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy_bitcoin, 512u);
    BC_REQUIRE_EQUAL(configuration.subsidy_interval_blocks, 10080u);
    BC_REQUIRE_EQUAL(configuration.bitcoin_to_satoshi(1), 100000000u);
    BC_REQUIRE_EQUAL(configuration.max_money(), 1032191999879040u);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy(), 51'200'000'000_u64);
    BC_REQUIRE_EQUAL(configuration.checkpoints, mainnet_checkpoints);
    BC_REQUIRE_EQUAL(configuration.minimum_work, to_uintx(base16_hash("0000000000000000000000000000000000000000000001ff47c481bcd3a5ab4f")));
    const chain::checkpoint milestone("00000ac5927c594d49cc0bdb81759d0da8297eb614683d3acb62f0703b639023", 0u);
    BC_REQUIRE_EQUAL(configuration.milestone, milestone);
}

BC_AUTO_TEST_CASE(settings__construct__testnet3_context__expected)
{
    const chain::checkpoint::list checkpoints
    {
        { "000000ffbb50fc9898cdd36ec163e6ba23230164c0052a28876255b7dcf2cd36", 0 }
    };

    settings configuration(chain::selection::testnet3);
    BC_REQUIRE(configuration.network == chain::selection::testnet3);
    BC_REQUIRE(!configuration.forks.time_warp_patch);
    BC_REQUIRE(!configuration.forks.block_storm_patch);
    BC_REQUIRE_EQUAL(configuration.block_spacing_seconds, 60u);
    BC_REQUIRE_EQUAL(configuration.timestamp_limit_seconds, 7200u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval_seconds, 1209600u);
    BC_REQUIRE_EQUAL(configuration.proof_of_work_limit, 503382015u);
    BC_REQUIRE_EQUAL(configuration.minimum_timespan(), 302400u);
    BC_REQUIRE_EQUAL(configuration.maximum_timespan(), 4838400u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval(), 20160u);
    const chain::block genesis_block = configuration.genesis_block;
    BC_REQUIRE_EQUAL(encode_base16(genesis_block.to_data(false)), "030000000000000000000000000000000000000000000000000000000000000000000000bb2866aaca46c4428ad08b57bc9d1493abaf64724b6c3052a7c8f958df68e93c02a8d455ffff001e950a64000101000000010000000000000000000000000000000000000000000000000000000000000000ffffffff3a04ffff001d0104325072657373757265206d75737420626520707574206f6e20566c6164696d697220507574696e206f766572204372696d6561ffffffff010000000000000000434104678afdb0fe5548271967f1a67130b7105cd6a828e03909a67962e0ea1f61deb649f6bc3f4cef38c4f35504e51ec112de5c384df7ba0b8d578a4c702b6bf11d5fac00000000");
    BC_REQUIRE_EQUAL(configuration.first_version, 1u);
    BC_REQUIRE_EQUAL(configuration.bip34_version, 2u);
    BC_REQUIRE_EQUAL(configuration.bip66_version, 3u);
    BC_REQUIRE_EQUAL(configuration.bip65_version, 4u);
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit0, bit_right<uint32_t>(0));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit1, bit_right<uint32_t>(1));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit2, bit_right<uint32_t>(2));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit3, bit_right<uint32_t>(3));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit4, bit_right<uint32_t>(4));
    BC_REQUIRE_EQUAL(configuration.bip9_version_base, 0x20000000u);
    BC_REQUIRE_EQUAL(configuration.bip16_activation_time, 1329264000u);
    BC_REQUIRE_EQUAL(configuration.bip34_activation_threshold, 51u);
    BC_REQUIRE_EQUAL(configuration.bip34_enforcement_threshold, 75u);
    BC_REQUIRE_EQUAL(configuration.bip34_activation_sample, 100u);
    BC_REQUIRE(!configuration.forks.bip90);
    BC_REQUIRE_EQUAL(configuration.bip90_bip34_height, 286u);
    BC_REQUIRE_EQUAL(configuration.bip90_bip65_height, 982000u);
    BC_REQUIRE_EQUAL(configuration.bip90_bip66_height, 286u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit0_deployment.threshold, 1512u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit1_deployment.threshold, 1512u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit2_deployment.threshold, 1512u);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy_bitcoin, 512u);
    BC_REQUIRE_EQUAL(configuration.subsidy_interval_blocks, 10080u);
    BC_REQUIRE_EQUAL(configuration.bitcoin_to_satoshi(1), 100000000u);
    BC_REQUIRE_EQUAL(configuration.max_money(), 1032191999879040u);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy(), 51'200'000'000_u64);
    BC_REQUIRE_EQUAL(configuration.checkpoints, checkpoints);
    BC_REQUIRE_EQUAL(configuration.minimum_work, to_uintx(base16_hash("000000000000000000000000000000000000000000000000000062b98f25addd")));
    const chain::checkpoint milestone("000000ffbb50fc9898cdd36ec163e6ba23230164c0052a28876255b7dcf2cd36", 0u);
    BC_REQUIRE_EQUAL(configuration.milestone, milestone);
}

BC_AUTO_TEST_CASE(settings__construct__testnet4_context__expected)
{
    const chain::checkpoint::list checkpoints
    {
        { "000000519399f41322d7a8c24bfdc409aa13a80160b43a57668c2ad62802fa5c", 0 }
    };

    settings configuration(chain::selection::testnet4);
    BC_REQUIRE(configuration.network == chain::selection::testnet4);
    BC_REQUIRE(configuration.forks.time_warp_patch);
    BC_REQUIRE(configuration.forks.block_storm_patch);
    BC_REQUIRE_EQUAL(configuration.block_spacing_seconds, 60u);
    BC_REQUIRE_EQUAL(configuration.timestamp_limit_seconds, 7200u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval_seconds, 1209600u);
    BC_REQUIRE_EQUAL(configuration.proof_of_work_limit, 503382015u);
    BC_REQUIRE_EQUAL(configuration.minimum_timespan(), 302400u);
    BC_REQUIRE_EQUAL(configuration.maximum_timespan(), 4838400u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval(), 20160u);
    const chain::block genesis_block = configuration.genesis_block;
    BC_REQUIRE_EQUAL(encode_base16(genesis_block.to_data(false)), "030000000000000000000000000000000000000000000000000000000000000000000000bb2866aaca46c4428ad08b57bc9d1493abaf64724b6c3052a7c8f958df68e93c5c6dd966ffff001e75f662000101000000010000000000000000000000000000000000000000000000000000000000000000ffffffff3a04ffff001d0104325072657373757265206d75737420626520707574206f6e20566c6164696d697220507574696e206f766572204372696d6561ffffffff010000000000000000434104678afdb0fe5548271967f1a67130b7105cd6a828e03909a67962e0ea1f61deb649f6bc3f4cef38c4f35504e51ec112de5c384df7ba0b8d578a4c702b6bf11d5fac00000000");
    BC_REQUIRE_EQUAL(configuration.first_version, 1u);
    BC_REQUIRE_EQUAL(configuration.bip34_version, 2u);
    BC_REQUIRE_EQUAL(configuration.bip66_version, 3u);
    BC_REQUIRE_EQUAL(configuration.bip65_version, 4u);
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit0, bit_right<uint32_t>(0));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit1, bit_right<uint32_t>(1));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit2, bit_right<uint32_t>(2));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit3, bit_right<uint32_t>(3));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit4, bit_right<uint32_t>(4));
    BC_REQUIRE_EQUAL(configuration.bip9_version_base, 0x20000000u);
    BC_REQUIRE_EQUAL(configuration.bip16_activation_time, 1329264000u);
    BC_REQUIRE_EQUAL(configuration.bip34_activation_threshold, 0u);
    BC_REQUIRE_EQUAL(configuration.bip34_enforcement_threshold, 0u);
    BC_REQUIRE_EQUAL(configuration.bip34_activation_sample, 0u);
    BC_REQUIRE(!configuration.forks.bip90);
    BC_REQUIRE_EQUAL(configuration.bip90_bip34_height, 1u);
    BC_REQUIRE_EQUAL(configuration.bip90_bip65_height, 1u);
    BC_REQUIRE_EQUAL(configuration.bip90_bip66_height, 1u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit0_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip9_bit1_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip9_bit2_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy_bitcoin, 512u);
    BC_REQUIRE_EQUAL(configuration.subsidy_interval_blocks, 10080u);
    BC_REQUIRE_EQUAL(configuration.bitcoin_to_satoshi(1), 100000000u);
    BC_REQUIRE_EQUAL(configuration.max_money(), 1032191999879040u);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy(), 51'200'000'000_u64);
    BC_REQUIRE_EQUAL(configuration.checkpoints, checkpoints);
    BC_REQUIRE_EQUAL(configuration.minimum_work, to_uintx(base16_hash("0000000000000000000000000000000000000000000000000000000000000000")));
    const chain::checkpoint milestone("000000519399f41322d7a8c24bfdc409aa13a80160b43a57668c2ad62802fa5c", 0u);
    BC_REQUIRE_EQUAL(configuration.milestone, milestone);
}

BC_AUTO_TEST_CASE(settings__construct__regtest_context__expected)
{
    settings configuration(chain::selection::regtest);
    BC_REQUIRE(configuration.network == chain::selection::regtest);
    BC_REQUIRE_EQUAL(configuration.block_spacing_seconds, 1u);
    BC_REQUIRE_EQUAL(configuration.timestamp_limit_seconds, 7200u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval_seconds, 1209600u);
    BC_REQUIRE_EQUAL(configuration.proof_of_work_limit, 536936447u);
    BC_REQUIRE_EQUAL(configuration.minimum_timespan(), 302400u);
    BC_REQUIRE_EQUAL(configuration.maximum_timespan(), 4838400u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval(), 1209600u);
    const chain::block genesis_block = configuration.genesis_block;
    BC_REQUIRE_EQUAL(encode_base16(genesis_block.to_data(false)), "030000000000000000000000000000000000000000000000000000000000000000000000bb2866aaca46c4428ad08b57bc9d1493abaf64724b6c3052a7c8f958df68e93c02a8d455ffff001e950a64000101000000010000000000000000000000000000000000000000000000000000000000000000ffffffff3a04ffff001d0104325072657373757265206d75737420626520707574206f6e20566c6164696d697220507574696e206f766572204372696d6561ffffffff010000000000000000434104678afdb0fe5548271967f1a67130b7105cd6a828e03909a67962e0ea1f61deb649f6bc3f4cef38c4f35504e51ec112de5c384df7ba0b8d578a4c702b6bf11d5fac00000000");
    BC_REQUIRE_EQUAL(configuration.first_version, 1u);
    BC_REQUIRE_EQUAL(configuration.bip34_version, 2u);
    BC_REQUIRE_EQUAL(configuration.bip66_version, 3u);
    BC_REQUIRE_EQUAL(configuration.bip65_version, 4u);
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit0, bit_right<uint32_t>(0));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit1, bit_right<uint32_t>(1));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit2, bit_right<uint32_t>(2));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit3, bit_right<uint32_t>(3));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit4, bit_right<uint32_t>(4));
    BC_REQUIRE_EQUAL(configuration.bip9_version_base, 0x20000000u);
    BC_REQUIRE_EQUAL(configuration.bip16_activation_time, 1329264000u);
    BC_REQUIRE(!configuration.forks.bip90);
    BC_REQUIRE_EQUAL(configuration.bip90_bip34_height, 1u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit3_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip9_bit4_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip90_bip65_height, 1u);
    BC_REQUIRE_EQUAL(configuration.bip90_bip66_height, 1u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit0_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip9_bit1_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip9_bit2_deployment.start, chain::chain_state::deployment::always_active);
    const chain::checkpoint genesis(genesis_block.hash(), 0u);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy_bitcoin, 512u);
    BC_REQUIRE_EQUAL(configuration.subsidy_interval_blocks, 150u);
    BC_REQUIRE_EQUAL(configuration.bitcoin_to_satoshi(1), 100000000u);
    BC_REQUIRE_EQUAL(configuration.max_money(), 15359999998200u);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy(), 51'200'000'000_u64);
    BC_REQUIRE(configuration.checkpoints.empty());
    BC_REQUIRE_EQUAL(configuration.minimum_work, to_uintx(base16_hash("0000000000000000000000000000000000000000000000000000000000000000")));
    BC_REQUIRE_EQUAL(configuration.milestone, genesis);
}

BC_AUTO_TEST_CASE(settings__construct__signet_context__expected)
{
    const chain::checkpoint::list checkpoints
    {
        { "0000007fcaa2a27993c6cde9e7818c254357af517b876ceba2f23592bb14ab31", 0 }
    };

    settings configuration(chain::selection::signet);
    BC_REQUIRE(configuration.network == chain::selection::signet);
    BC_REQUIRE(configuration.forks.signet);
    BC_REQUIRE(configuration.forks.difficult);
    BC_REQUIRE(configuration.forks.retarget);
    BC_REQUIRE(!configuration.forks.time_warp_patch);
    BC_REQUIRE(!configuration.forks.block_storm_patch);
    BC_REQUIRE_EQUAL(configuration.block_spacing_seconds, 60u);
    BC_REQUIRE_EQUAL(configuration.timestamp_limit_seconds, 7200u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval_seconds, 1209600u);
    BC_REQUIRE_EQUAL(configuration.proof_of_work_limit, 0x1e0377aeu);
    BC_REQUIRE_EQUAL(configuration.minimum_timespan(), 302400u);
    BC_REQUIRE_EQUAL(configuration.maximum_timespan(), 4838400u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval(), 20160u);
    const chain::block genesis_block = configuration.genesis_block;
    BC_REQUIRE_EQUAL(encode_base16(genesis_block.to_data(false)), "030000000000000000000000000000000000000000000000000000000000000000000000bb2866aaca46c4428ad08b57bc9d1493abaf64724b6c3052a7c8f958df68e93c60dfba5fffff001e02f0df000101000000010000000000000000000000000000000000000000000000000000000000000000ffffffff3a04ffff001d0104325072657373757265206d75737420626520707574206f6e20566c6164696d697220507574696e206f766572204372696d6561ffffffff010000000000000000434104678afdb0fe5548271967f1a67130b7105cd6a828e03909a67962e0ea1f61deb649f6bc3f4cef38c4f35504e51ec112de5c384df7ba0b8d578a4c702b6bf11d5fac00000000");
    BC_REQUIRE_EQUAL(encode_hash(genesis_block.hash()), "0000007fcaa2a27993c6cde9e7818c254357af517b876ceba2f23592bb14ab31");
    BC_REQUIRE_EQUAL(encode_base16(configuration.signet_challenge.to_data(false)), "51210379156a07950b904a74e0d276e6d96bb61c4e0f89c9f69d3a5f75f161c9f8684051ae");
    BC_REQUIRE_EQUAL(configuration.first_version, 1u);
    BC_REQUIRE_EQUAL(configuration.bip34_version, 2u);
    BC_REQUIRE_EQUAL(configuration.bip66_version, 3u);
    BC_REQUIRE_EQUAL(configuration.bip65_version, 4u);
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit0, bit_right<uint32_t>(0));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit1, bit_right<uint32_t>(1));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit2, bit_right<uint32_t>(2));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit3, bit_right<uint32_t>(3));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit4, bit_right<uint32_t>(4));
    BC_REQUIRE_EQUAL(configuration.bip9_version_base, 0x20000000u);
    BC_REQUIRE_EQUAL(configuration.bip16_activation_time, 1329264000u);
    BC_REQUIRE_EQUAL(configuration.bip34_activation_threshold, 0u);
    BC_REQUIRE_EQUAL(configuration.bip34_enforcement_threshold, 0u);
    BC_REQUIRE_EQUAL(configuration.bip34_activation_sample, 0u);
    BC_REQUIRE(!configuration.forks.bip90);
    BC_REQUIRE_EQUAL(configuration.bip90_bip34_height, 1u);
    BC_REQUIRE_EQUAL(configuration.bip90_bip65_height, 1u);
    BC_REQUIRE_EQUAL(configuration.bip90_bip66_height, 1u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit0_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip9_bit1_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip9_bit2_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy_bitcoin, 512u);
    BC_REQUIRE_EQUAL(configuration.subsidy_interval_blocks, 10080u);
    BC_REQUIRE_EQUAL(configuration.bitcoin_to_satoshi(1), 100000000u);
    BC_REQUIRE_EQUAL(configuration.max_money(), 1032191999879040u);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy(), 51'200'000'000_u64);
    BC_REQUIRE_EQUAL(configuration.checkpoints, checkpoints);
    BC_REQUIRE_EQUAL(configuration.minimum_work, to_uintx(base16_hash("00000000000000000000000000000000000000000000000000000b0290e01b1d")));
    const chain::checkpoint milestone("0000007fcaa2a27993c6cde9e7818c254357af517b876ceba2f23592bb14ab31", 0u);
    BC_REQUIRE_EQUAL(configuration.milestone, milestone);
}

BC_AUTO_TEST_CASE(settings__construct__testnet5_context__expected)
{
    settings configuration(chain::selection::testnet5);
    BC_REQUIRE(configuration.network == chain::selection::testnet5);
    BC_REQUIRE(configuration.forks.difficult);
    BC_REQUIRE(configuration.forks.retarget);
    BC_REQUIRE(!configuration.forks.time_warp_patch);
    BC_REQUIRE(!configuration.forks.block_storm_patch);
    BC_REQUIRE(!configuration.forks.signet);
    BC_REQUIRE(configuration.forks.bip54_timewarp);
    BC_REQUIRE(configuration.forks.bip54_timespan);
    BC_REQUIRE(configuration.forks.bip54_sigops);
    BC_REQUIRE(configuration.forks.bip54_txsize);
    BC_REQUIRE(configuration.forks.bip54_coinbase);
    BC_REQUIRE(!configuration.forks.bip360);
    BC_REQUIRE(!configuration.forks.bip_csmux);
    BC_REQUIRE(!configuration.forks.bip_panic);
    BC_REQUIRE(!configuration.forks.bip_p521);
    BC_REQUIRE_EQUAL(configuration.bip9_activation_period, 2016u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit4_deployment.start, 1803859200u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit4_deployment.timeout, 1811808000u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit4_deployment.threshold, 1512u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit4_deployment.activation_height, 0u);
    BC_REQUIRE(configuration.bip9_bit4_deployment.speedy);
    BC_REQUIRE_EQUAL(configuration.block_spacing_seconds, 60u);
    BC_REQUIRE_EQUAL(configuration.timestamp_limit_seconds, 7200u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval_seconds, 1209600u);
    BC_REQUIRE_EQUAL(configuration.proof_of_work_limit, 0x1a0fffffu);
    BC_REQUIRE_EQUAL(configuration.minimum_timespan(), 302400u);
    BC_REQUIRE_EQUAL(configuration.maximum_timespan(), 4838400u);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval(), 20160u);
    const chain::block genesis_block = configuration.genesis_block;
    BC_REQUIRE_EQUAL(encode_base16(genesis_block.to_data(false)), "00c0302200000000000000000000000000000000000000000000000000000000000000008de2a6b556ecb56779c34481ede767f09b2ae214f37ab1ad34085b5cb699588c91ebf76affff0f1a31913d650101000000010000000000000000000000000000000000000000000000000000000000000000ffffffff5b04ffff001d01044c52323032362d31312d3134203937353734342030303030303030303030303030303030303030313233653236383165326638326163646362393433306131356565633234636338356234303036393164343739ffffffff0100f2052a010000000a6a0895ebf76a0200000000000000");
    BC_REQUIRE_EQUAL(encode_hash(genesis_block.hash()), "c7209b7185672df8e2a6701f3d13e07cada646577a681c53bd5345b565f5d408");
    BC_REQUIRE_EQUAL(configuration.first_version, 1u);
    BC_REQUIRE_EQUAL(configuration.bip34_version, 2u);
    BC_REQUIRE_EQUAL(configuration.bip66_version, 3u);
    BC_REQUIRE_EQUAL(configuration.bip65_version, 4u);
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit0, bit_right<uint32_t>(0));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit1, bit_right<uint32_t>(1));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit2, bit_right<uint32_t>(2));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit3, bit_right<uint32_t>(3));
    BC_REQUIRE_EQUAL(configuration.bip9_version_bit4, bit_right<uint32_t>(4));
    BC_REQUIRE_EQUAL(configuration.bip9_version_base, 0x20000000u);
    BC_REQUIRE_EQUAL(configuration.bip16_activation_time, 1329264000u);
    BC_REQUIRE_EQUAL(configuration.bip34_activation_threshold, 0u);
    BC_REQUIRE_EQUAL(configuration.bip34_enforcement_threshold, 0u);
    BC_REQUIRE_EQUAL(configuration.bip34_activation_sample, 0u);
    BC_REQUIRE(!configuration.forks.bip90);
    BC_REQUIRE_EQUAL(configuration.bip90_bip34_height, 0u);
    BC_REQUIRE_EQUAL(configuration.bip90_bip65_height, 0u);
    BC_REQUIRE_EQUAL(configuration.bip90_bip66_height, 0u);
    BC_REQUIRE_EQUAL(configuration.bip9_bit0_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip9_bit1_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip9_bit2_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.bip9_bit3_deployment.start, chain::chain_state::deployment::always_active);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy_bitcoin, 512u);
    BC_REQUIRE_EQUAL(configuration.subsidy_interval_blocks, 10080u);
    BC_REQUIRE_EQUAL(configuration.bitcoin_to_satoshi(1), 100000000u);
    BC_REQUIRE_EQUAL(configuration.max_money(), 1032191999879040u);
    BC_REQUIRE_EQUAL(configuration.initial_subsidy(), 51'200'000'000_u64);
    const chain::checkpoint genesis(genesis_block.hash(), 0u);
    const chain::checkpoint::list checkpoints{ genesis };
    BC_REQUIRE_EQUAL(configuration.checkpoints, checkpoints);
    BC_REQUIRE_EQUAL(configuration.minimum_work, to_uintx(base16_hash("0000000000000000000000000000000000000000000000000000000000000000")));
    BC_REQUIRE_EQUAL(configuration.milestone, genesis);
}

// methods
// ----------------------------------------------------------------------------

BC_AUTO_TEST_CASE(settings__prefix__default_context__expected)
{
    const settings instance{};
    BC_REQUIRE_EQUAL(instance.prefix.p2kh, wallet::ctx::grs::main.p2kh);
    BC_REQUIRE_EQUAL(instance.prefix.p2sh, wallet::ctx::grs::main.p2sh);
    BC_REQUIRE_EQUAL(instance.prefix.wif, wallet::ctx::grs::main.wif);
    BC_REQUIRE_EQUAL(instance.prefix.hd_prefixes(), wallet::ctx::grs::main.hd_prefixes());
    BC_REQUIRE_EQUAL(instance.prefix.p2w, "grs");
    BC_REQUIRE_EQUAL(instance.prefix.sp, "grssp");
    BC_REQUIRE_EQUAL(instance.prefix.sp_scan, "grsspscan");
    BC_REQUIRE_EQUAL(instance.prefix.sp_spend, "grsspspend");
}

BC_AUTO_TEST_CASE(settings__prefix__mainnet_context__expected)
{
    const settings instance{ chain::selection::mainnet };
    BC_REQUIRE_EQUAL(instance.prefix.p2kh, wallet::ctx::grs::main.p2kh);
    BC_REQUIRE_EQUAL(instance.prefix.p2sh, wallet::ctx::grs::main.p2sh);
    BC_REQUIRE_EQUAL(instance.prefix.wif, wallet::ctx::grs::main.wif);
    BC_REQUIRE_EQUAL(instance.prefix.hd_prefixes(), wallet::ctx::grs::main.hd_prefixes());
    BC_REQUIRE_EQUAL(instance.prefix.p2w, "grs");
    BC_REQUIRE_EQUAL(instance.prefix.sp, "grssp");
    BC_REQUIRE_EQUAL(instance.prefix.sp_scan, "grsspscan");
    BC_REQUIRE_EQUAL(instance.prefix.sp_spend, "grsspspend");
}

BC_AUTO_TEST_CASE(settings__prefix__testnet3_context__expected)
{
    const settings instance{ chain::selection::testnet3 };
    BC_REQUIRE_EQUAL(instance.prefix.p2kh, wallet::ctx::grs::test.p2kh);
    BC_REQUIRE_EQUAL(instance.prefix.p2sh, wallet::ctx::grs::test.p2sh);
    BC_REQUIRE_EQUAL(instance.prefix.wif, wallet::ctx::grs::test.wif);
    BC_REQUIRE_EQUAL(instance.prefix.hd_prefixes(), wallet::ctx::grs::test.hd_prefixes());
    BC_REQUIRE_EQUAL(instance.prefix.p2w, "tgrs");
    BC_REQUIRE_EQUAL(instance.prefix.sp, "tgrssp");
    BC_REQUIRE_EQUAL(instance.prefix.sp_scan, "tgrsspscan");
    BC_REQUIRE_EQUAL(instance.prefix.sp_spend, "tgrsspspend");
}

BC_AUTO_TEST_CASE(settings__prefix__testnet4_context__expected)
{
    const settings instance{ chain::selection::testnet4 };
    BC_REQUIRE_EQUAL(instance.prefix.p2kh, wallet::ctx::grs::test.p2kh);
    BC_REQUIRE_EQUAL(instance.prefix.p2sh, wallet::ctx::grs::test.p2sh);
    BC_REQUIRE_EQUAL(instance.prefix.wif, wallet::ctx::grs::test.wif);
    BC_REQUIRE_EQUAL(instance.prefix.hd_prefixes(), wallet::ctx::grs::test.hd_prefixes());
    BC_REQUIRE_EQUAL(instance.prefix.p2w, "tgrs");
    BC_REQUIRE_EQUAL(instance.prefix.sp, "tgrssp");
    BC_REQUIRE_EQUAL(instance.prefix.sp_scan, "tgrsspscan");
    BC_REQUIRE_EQUAL(instance.prefix.sp_spend, "tgrsspspend");
}

BC_AUTO_TEST_CASE(settings__prefix__regtest_context__expected)
{
    const settings instance{ chain::selection::regtest };
    BC_REQUIRE_EQUAL(instance.prefix.p2kh, wallet::ctx::grs::regtest.p2kh);
    BC_REQUIRE_EQUAL(instance.prefix.p2sh, wallet::ctx::grs::regtest.p2sh);
    BC_REQUIRE_EQUAL(instance.prefix.wif, wallet::ctx::grs::regtest.wif);
    BC_REQUIRE_EQUAL(instance.prefix.hd_prefixes(), wallet::ctx::grs::regtest.hd_prefixes());
    BC_REQUIRE_EQUAL(instance.prefix.p2w, "grsrt");
    BC_REQUIRE_EQUAL(instance.prefix.sp, "grssprt");
    BC_REQUIRE_EQUAL(instance.prefix.sp_scan, "grsspscanrt");
    BC_REQUIRE_EQUAL(instance.prefix.sp_spend, "grsspspendrt");
}

BC_AUTO_TEST_CASE(settings__prefix__signet_context__expected)
{
    const settings instance{ chain::selection::signet };
    BC_REQUIRE_EQUAL(instance.prefix.p2kh, wallet::ctx::grs::test.p2kh);
    BC_REQUIRE_EQUAL(instance.prefix.p2sh, wallet::ctx::grs::test.p2sh);
    BC_REQUIRE_EQUAL(instance.prefix.wif, wallet::ctx::grs::test.wif);
    BC_REQUIRE_EQUAL(instance.prefix.hd_prefixes(), wallet::ctx::grs::test.hd_prefixes());
    BC_REQUIRE_EQUAL(instance.prefix.p2w, "tgrs");
    BC_REQUIRE_EQUAL(instance.prefix.sp, "tgrssp");
    BC_REQUIRE_EQUAL(instance.prefix.sp_scan, "tgrsspscan");
    BC_REQUIRE_EQUAL(instance.prefix.sp_spend, "tgrsspspend");
}

BC_AUTO_TEST_CASE(settings__prefix__testnet5_context__expected)
{
    const settings instance{ chain::selection::testnet5 };
    BC_REQUIRE_EQUAL(instance.prefix.p2kh, wallet::ctx::grs::test.p2kh);
    BC_REQUIRE_EQUAL(instance.prefix.p2sh, wallet::ctx::grs::test.p2sh);
    BC_REQUIRE_EQUAL(instance.prefix.wif, wallet::ctx::grs::test.wif);
    BC_REQUIRE_EQUAL(instance.prefix.hd_prefixes(), wallet::ctx::grs::test.hd_prefixes());
    BC_REQUIRE_EQUAL(instance.prefix.p2w, "tgrs");
    BC_REQUIRE_EQUAL(instance.prefix.sp, "tgrssp");
    BC_REQUIRE_EQUAL(instance.prefix.sp_scan, "tgrsspscan");
    BC_REQUIRE_EQUAL(instance.prefix.sp_spend, "tgrsspspend");
}

BC_AUTO_TEST_CASE(settings__initial_block_subsidy_bitcoin__set_double_value__max_money_doubled)
{
    settings configuration(chain::selection::mainnet);
    const auto double_subsidy = configuration.initial_subsidy_bitcoin * 2;
    const auto double_subsidy_satoshi = configuration.bitcoin_to_satoshi(double_subsidy);
    const auto double_max_money = configuration.max_money() + double_subsidy_satoshi * configuration.subsidy_interval_blocks;
    configuration.initial_subsidy_bitcoin = double_subsidy;
    BC_REQUIRE_EQUAL(configuration.max_money(), double_max_money);
}

BC_AUTO_TEST_CASE(settings__subsidy_interval__set_double_value__max_money_doubled)
{
    settings configuration(chain::selection::mainnet);
    const auto double_subsidy_interval = configuration.subsidy_interval_blocks * 2;
    const auto double_max_money = configuration.max_money() * 2;
    configuration.subsidy_interval_blocks = double_subsidy_interval;
    BC_REQUIRE_EQUAL(configuration.max_money(), double_max_money);
}

BC_AUTO_TEST_CASE(settings__retargeting_factor__set_double_value__timespan_limits_scaled)
{
    settings configuration(chain::selection::mainnet);
    const auto double_maximum_timespan = configuration.maximum_timespan() * 2;
    const auto half_minimum_timespan = configuration.minimum_timespan() / 2;
    configuration.retargeting_factor = 8;
    BC_REQUIRE_EQUAL(configuration.maximum_timespan(), double_maximum_timespan);
    BC_REQUIRE_EQUAL(configuration.minimum_timespan(), half_minimum_timespan);
}

BC_AUTO_TEST_CASE(settings__retargeting_interval_seconds__set_double_value__timespan_limits_scaled)
{
    settings configuration(chain::selection::mainnet);
    const auto double_interval_seconds = configuration.retargeting_interval_seconds * 2;
    const auto double_maximum_timespan = configuration.maximum_timespan() * 2;
    const auto double_minimum_timespan = configuration.minimum_timespan() * 2;
    const auto double_retargeting_interval = configuration.retargeting_interval() * 2;
    configuration.retargeting_interval_seconds = double_interval_seconds;
    BC_REQUIRE_EQUAL(configuration.maximum_timespan(), double_maximum_timespan);
    BC_REQUIRE_EQUAL(configuration.minimum_timespan(), double_minimum_timespan);
    BC_REQUIRE_EQUAL(configuration.retargeting_interval(), double_retargeting_interval);
}

BC_AUTO_TEST_CASE(settings__block_spacing_seconds__set_double_value__retargeting_interval_halved)
{
    settings configuration(chain::selection::mainnet);
    const auto double_block_spacing_seconds = configuration.block_spacing_seconds * 2;
    const auto half_retargeting_interval = configuration.retargeting_interval() / 2;
    configuration.block_spacing_seconds = double_block_spacing_seconds;
    BC_REQUIRE_EQUAL(configuration.retargeting_interval(), half_retargeting_interval);
}

BC_AUTO_TEST_CASE(settings__sorted_checkpoints__testnet3_empty__empty)
{
    settings configuration(chain::selection::testnet3);
    configuration.checkpoints.clear();
    BC_REQUIRE(configuration.sorted_checkpoints().empty());
}

BC_AUTO_TEST_CASE(settings__sorted_checkpoints__mainnet_default_expected)
{
    const settings configuration(chain::selection::mainnet);
    BC_REQUIRE_EQUAL(configuration.checkpoints, mainnet_checkpoints);
    BC_REQUIRE_EQUAL(configuration.sorted_checkpoints().back(), mainnet_checkpoints.back());
    BC_REQUIRE_EQUAL(configuration.sorted_checkpoints().back().height(), 800000_size);
    BC_REQUIRE_EQUAL(configuration.sorted_checkpoints().front(), mainnet_checkpoints.front());
    BC_REQUIRE_EQUAL(configuration.sorted_checkpoints().front().height(), 0_size);
}

// initialize

BC_AUTO_TEST_CASE(settings__initialize__mainnet__mainnet)
{
    settings configuration{ chain::selection::mainnet };
    configuration.initialize();
    BC_REQUIRE(configuration.genesis_network == chain::selection::mainnet);
}

BC_AUTO_TEST_CASE(settings__initialize__testnet3__testnet3)
{
    settings configuration{ chain::selection::testnet3 };
    configuration.initialize();
    BC_REQUIRE(configuration.genesis_network == chain::selection::testnet3);
}

BC_AUTO_TEST_CASE(settings__initialize__testnet4__testnet4)
{
    settings configuration{ chain::selection::testnet4 };
    configuration.initialize();
    BC_REQUIRE(configuration.genesis_network == chain::selection::testnet4);
}

BC_AUTO_TEST_CASE(settings__initialize__regtest__regtest)
{
    settings configuration{ chain::selection::regtest };
    configuration.initialize();
    BC_REQUIRE(configuration.genesis_network == chain::selection::regtest);
}

BC_AUTO_TEST_CASE(settings__initialize__signet__signet)
{
    settings configuration{ chain::selection::signet };
    configuration.initialize();
    BC_REQUIRE(configuration.genesis_network == chain::selection::signet);
}

BC_AUTO_TEST_CASE(settings__initialize__testnet5__testnet5)
{
    settings configuration{ chain::selection::testnet5 };
    configuration.initialize();
    BC_REQUIRE(configuration.genesis_network == chain::selection::testnet5);
}

BC_AUTO_TEST_CASE(settings__initialize__default__none)
{
    settings configuration{};
    configuration.initialize();
    BC_REQUIRE(configuration.genesis_network == chain::selection::none);
}

BC_AUTO_TEST_CASE(settings__initialize__mainnet_with_testnet4_genesis__testnet4)
{
    settings configuration{ chain::selection::mainnet };
    configuration.genesis_block = settings{ chain::selection::testnet4 }.genesis_block;
    configuration.initialize();
    BC_REQUIRE(configuration.genesis_network == chain::selection::testnet4);
}

BC_AUTO_TEST_CASE(settings__initialize__mainnet_with_unknown_genesis__none)
{
    settings configuration{ chain::selection::mainnet };
    configuration.genesis_block = chain::block{ chain::header{ 1, null_hash, null_hash, 0, 0, 0 }, chain::transactions{} };
    configuration.initialize();
    BC_REQUIRE(configuration.genesis_network == chain::selection::none);
}

BC_AUTO_TEST_CASE(settings__top_checkpoint__testnet3_empty__genesis)
{
    settings configuration(chain::selection::testnet3);
    configuration.checkpoints.clear();
    const chain::checkpoint genesis{ configuration.genesis_block.hash(), zero };
    BC_REQUIRE_EQUAL(configuration.top_checkpoint(), genesis);
}

BC_AUTO_TEST_CASE(settings__sorted_checkpoint__mainnet_default_expected)
{
    const settings configuration(chain::selection::mainnet);
    BC_REQUIRE_EQUAL(configuration.checkpoints, mainnet_checkpoints);
    BC_REQUIRE_EQUAL(configuration.sorted_checkpoints().back(), mainnet_checkpoints.back());
    BC_REQUIRE_EQUAL(configuration.sorted_checkpoints().back().height(), 800000_size);
    BC_REQUIRE_EQUAL(configuration.top_checkpoint(), mainnet_checkpoints.back());
}

BC_AUTO_TEST_SUITE_END()
