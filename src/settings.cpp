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
#include <bitcoin/system/settings.hpp>

#include <bitcoin/system/chain/chain.hpp>
#include <bitcoin/system/data/data.hpp>
#include <bitcoin/system/define.hpp>
#include <bitcoin/system/math/math.hpp>

namespace libbitcoin {
namespace system {

settings::settings() NOEXCEPT
  : initial_subsidy_bitcoin(512),
    subsidy_interval_blocks(10080),
    timestamp_limit_seconds(2 * 60 * 60),

    retargeting_factor(4),
    retargeting_interval_seconds(2 * 7 * 24 * 60 * 60),
    block_spacing_seconds(60),
    proof_of_work_limit(0x1e0fffff),

    first_version(1),
    bip34_version(2),
    bip66_version(3),
    bip65_version(4),
    bip9_version_bit0(1 << 0),
    bip9_version_bit1(1 << 1),
    bip9_version_bit2(1 << 2),
    bip9_version_bit3(1 << 3),
    bip9_version_bit4(1 << 4),
    bip9_version_base(0x20000000)
{
    bip9_bit0_deployment.flags =
        chain::flags::bip68_rule |
        chain::flags::bip112_rule |
        chain::flags::bip113_rule;
    bip9_bit1_deployment.flags =
        chain::flags::bip141_rule |
        chain::flags::bip143_rule |
        chain::flags::bip147_rule;
    bip9_bit2_deployment.flags =
        chain::flags::bip341_rule |
        chain::flags::bip342_rule;
    bip9_bit3_deployment.flags =
        chain::flags::bip54_timewarp_rule |
        chain::flags::bip54_timespan_rule |
        chain::flags::bip54_sigops_rule |
        chain::flags::bip54_txsize_rule |
        chain::flags::bip54_coinbase_rule;
    bip9_bit3_deployment.speedy = true;
    bip9_bit4_deployment.flags =
        chain::flags::bip360_rule |
        chain::flags::bip_csmux_rule |
        chain::flags::bip_panic_rule |
        chain::flags::bip_p521_rule;
    bip9_bit4_deployment.speedy = true;

    forks.bip16 = true;
    forks.bip30 = true;
    forks.bip34 = true;
    forks.bip42 = true;
    forks.bip65 = true;
    forks.bip66 = true;
    forks.bip68 = true;
    forks.bip90 = false;
    forks.bip112 = true;
    forks.bip113 = true;
    forks.bip141 = true;
    forks.bip143 = true;
    forks.bip147 = true;
    forks.bip341 = true;
    forks.bip342 = true;
    forks.bip54_timewarp = true;
    forks.bip54_timespan = true;
    forks.bip54_sigops = true;
    forks.bip54_txsize = true;
    forks.bip54_coinbase = true;
    forks.bip360 = false;
    forks.bip_csmux = false;
    forks.bip_panic = false;
    forks.bip_p521 = false;
    forks.retarget = true;                     // !regtest
    forks.difficult = true;                    // !testnet
    forks.time_warp_patch = false;             // testnet4
    forks.block_storm_patch = false;           // testnet4
    forks.signet = false;                      // signet
    forks.ltc_time_warp_patch = false;         // litecoin
    forks.ltc_retarget_overflow_patch = false; // litecoin
    forks.ltc_scrypt_proof_of_work = false;    // litecoin
}

settings::settings(chain::selection context) NOEXCEPT
  : settings()
{
    network = context;

    switch (context)
    {
        case chain::selection::mainnet:
        {
            prefix = wallet::ctx::grs::main;
            proof_of_work_limit = 0x1e0fffff;
            block_spacing_seconds = 60;
            genesis_block = chain::block
            {
                data_chunk
                {
                    0x70, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0xbb, 0x28, 0x66, 0xaa, 0xca, 0x46, 0xc4, 0x42, 0x8a, 0xd0, 0x8b, 0x57,
                    0xbc, 0x9d, 0x14, 0x93, 0xab, 0xaf, 0x64, 0x72, 0x4b, 0x6c, 0x30, 0x52, 0xa7, 0xc8, 0xf9, 0x58,
                    0xdf, 0x68, 0xe9, 0x3c, 0xed, 0x3d, 0x2b, 0x53, 0xff, 0xff, 0x0f, 0x1e, 0x83, 0x5b, 0x03, 0x00,
                    0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x3a, 0x04, 0xff, 0xff, 0x00, 0x1d,
                    0x01, 0x04, 0x32, 0x50, 0x72, 0x65, 0x73, 0x73, 0x75, 0x72, 0x65, 0x20, 0x6d, 0x75, 0x73, 0x74,
                    0x20, 0x62, 0x65, 0x20, 0x70, 0x75, 0x74, 0x20, 0x6f, 0x6e, 0x20, 0x56, 0x6c, 0x61, 0x64, 0x69,
                    0x6d, 0x69, 0x72, 0x20, 0x50, 0x75, 0x74, 0x69, 0x6e, 0x20, 0x6f, 0x76, 0x65, 0x72, 0x20, 0x43,
                    0x72, 0x69, 0x6d, 0x65, 0x61, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x43, 0x41, 0x04, 0x67, 0x8a, 0xfd, 0xb0, 0xfe, 0x55, 0x48, 0x27, 0x19, 0x67, 0xf1,
                    0xa6, 0x71, 0x30, 0xb7, 0x10, 0x5c, 0xd6, 0xa8, 0x28, 0xe0, 0x39, 0x09, 0xa6, 0x79, 0x62, 0xe0,
                    0xea, 0x1f, 0x61, 0xde, 0xb6, 0x49, 0xf6, 0xbc, 0x3f, 0x4c, 0xef, 0x38, 0xc4, 0xf3, 0x55, 0x04,
                    0xe5, 0x1e, 0xc1, 0x12, 0xde, 0x5c, 0x38, 0x4d, 0xf7, 0xba, 0x0b, 0x8d, 0x57, 0x8a, 0x4c, 0x70,
                    0x2b, 0x6b, 0xf1, 0x1d, 0x5f, 0xac, 0x00, 0x00, 0x00, 0x00
                }, false
            };

            forks.bip16 = true;
            forks.bip30 = true;
            forks.bip34 = true;
            forks.bip42 = true;
            forks.bip65 = true;
            forks.bip66 = true;
            forks.bip68 = true;
            forks.bip90 = false;
            forks.bip112 = true;
            forks.bip113 = true;
            forks.bip141 = true;
            forks.bip143 = true;
            forks.bip147 = true;
            forks.bip341 = true;
            forks.bip342 = true;
            forks.bip54_timewarp = true;
            forks.bip54_timespan = true;
            forks.bip54_sigops = true;
            forks.bip54_txsize = true;
            forks.bip54_coinbase = true;
            forks.bip360 = false;
            forks.bip_csmux = false;
            forks.bip_panic = false;
            forks.bip_p521 = false;
            forks.retarget = true;                     // !regtest
            forks.difficult = true;                    // !testnet
            forks.time_warp_patch = false;             // testnet4
            forks.block_storm_patch = false;           // testnet4
            forks.signet = false;                      // signet
            forks.ltc_time_warp_patch = false;         // litecoin
            forks.ltc_retarget_overflow_patch = false; // litecoin
            forks.ltc_scrypt_proof_of_work = false;    // litecoin

            bip16_activation_time = 1333238400;
            bip34_activation_threshold = 750;
            bip34_enforcement_threshold = 950;
            bip34_activation_sample = 1000;
            bip90_bip34_height = 800000;
            bip90_bip65_height = 2464000;
            bip90_bip66_height = 800000;
            bip9_activation_period = 2016;
            bip9_bit0_deployment.start = 1462060800;
            bip9_bit0_deployment.timeout = 1493596800;
            bip9_bit0_deployment.threshold = 1916;
            bip9_bit1_deployment.start = 1479168000;
            bip9_bit1_deployment.timeout = 1510704000;
            bip9_bit1_deployment.threshold = 1916;
            bip9_bit2_deployment.start = 1619222400;
            bip9_bit2_deployment.timeout = 1628640000;
            bip9_bit2_deployment.threshold = 1815;
            bip9_bit2_deployment.activation_height = 709632;
            bip9_bit2_deployment.speedy = true;
            bip9_bit4_deployment.start = 1814400000;
            bip9_bit4_deployment.timeout = 1822348800;
            bip9_bit4_deployment.threshold = 1815;
            bip9_bit4_deployment.activation_height = 1032192;
            checkpoints =
            {
                { "00000ac5927c594d49cc0bdb81759d0da8297eb614683d3acb62f0703b639023", 0 },
                { "0000000007f3f37410d5f7e71a07bf09bb802d5af6726fc891f0248ad857708c", 800000 }
            };
            milestone = { "00000ac5927c594d49cc0bdb81759d0da8297eb614683d3acb62f0703b639023", 0 };
            minimum_work = base16_hash("0000000000000000000000000000000000000000000001ff47c481bcd3a5ab4f");
            break;
        }

        case chain::selection::testnet3:
        {
            prefix = wallet::ctx::grs::test;
            proof_of_work_limit = 0x1e00ffff;
            block_spacing_seconds = 60;
            genesis_block = chain::block
            {
                data_chunk
                {
                    0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0xbb, 0x28, 0x66, 0xaa, 0xca, 0x46, 0xc4, 0x42, 0x8a, 0xd0, 0x8b, 0x57,
                    0xbc, 0x9d, 0x14, 0x93, 0xab, 0xaf, 0x64, 0x72, 0x4b, 0x6c, 0x30, 0x52, 0xa7, 0xc8, 0xf9, 0x58,
                    0xdf, 0x68, 0xe9, 0x3c, 0x02, 0xa8, 0xd4, 0x55, 0xff, 0xff, 0x00, 0x1e, 0x95, 0x0a, 0x64, 0x00,
                    0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x3a, 0x04, 0xff, 0xff, 0x00, 0x1d,
                    0x01, 0x04, 0x32, 0x50, 0x72, 0x65, 0x73, 0x73, 0x75, 0x72, 0x65, 0x20, 0x6d, 0x75, 0x73, 0x74,
                    0x20, 0x62, 0x65, 0x20, 0x70, 0x75, 0x74, 0x20, 0x6f, 0x6e, 0x20, 0x56, 0x6c, 0x61, 0x64, 0x69,
                    0x6d, 0x69, 0x72, 0x20, 0x50, 0x75, 0x74, 0x69, 0x6e, 0x20, 0x6f, 0x76, 0x65, 0x72, 0x20, 0x43,
                    0x72, 0x69, 0x6d, 0x65, 0x61, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x43, 0x41, 0x04, 0x67, 0x8a, 0xfd, 0xb0, 0xfe, 0x55, 0x48, 0x27, 0x19, 0x67, 0xf1,
                    0xa6, 0x71, 0x30, 0xb7, 0x10, 0x5c, 0xd6, 0xa8, 0x28, 0xe0, 0x39, 0x09, 0xa6, 0x79, 0x62, 0xe0,
                    0xea, 0x1f, 0x61, 0xde, 0xb6, 0x49, 0xf6, 0xbc, 0x3f, 0x4c, 0xef, 0x38, 0xc4, 0xf3, 0x55, 0x04,
                    0xe5, 0x1e, 0xc1, 0x12, 0xde, 0x5c, 0x38, 0x4d, 0xf7, 0xba, 0x0b, 0x8d, 0x57, 0x8a, 0x4c, 0x70,
                    0x2b, 0x6b, 0xf1, 0x1d, 0x5f, 0xac, 0x00, 0x00, 0x00, 0x00
                }, false
            };

            forks.bip16 = true;
            forks.bip30 = true;
            forks.bip34 = true;
            forks.bip42 = true;
            forks.bip65 = true;
            forks.bip66 = true;
            forks.bip68 = true;
            forks.bip90 = false;
            forks.bip112 = true;
            forks.bip113 = true;
            forks.bip141 = true;
            forks.bip143 = true;
            forks.bip147 = true;
            forks.bip341 = true;
            forks.bip342 = true;
            forks.bip54_timewarp = true;
            forks.bip54_timespan = true;
            forks.bip54_sigops = true;
            forks.bip54_txsize = true;
            forks.bip54_coinbase = true;
            forks.bip360 = false;
            forks.bip_csmux = false;
            forks.bip_panic = false;
            forks.bip_p521 = false;
            forks.retarget = true;                     // !regtest
            forks.difficult = false;                   // !testnet
            forks.time_warp_patch = false;             // testnet4
            forks.block_storm_patch = false;           // testnet4
            forks.signet = false;                      // signet
            forks.ltc_time_warp_patch = false;         // litecoin
            forks.ltc_retarget_overflow_patch = false; // litecoin
            forks.ltc_scrypt_proof_of_work = false;    // litecoin

            bip16_activation_time = 1329264000;
            bip34_activation_threshold = 51;
            bip34_enforcement_threshold = 75;
            bip34_activation_sample = 100;
            bip90_bip34_height = 286;
            bip90_bip65_height = 982000;
            bip90_bip66_height = 286;
            bip9_activation_period = 2016;
            bip9_bit0_deployment.start = 1456790400;
            bip9_bit0_deployment.timeout = 1493596800;
            bip9_bit0_deployment.threshold = 1512;
            bip9_bit1_deployment.start = 1462060800;
            bip9_bit1_deployment.timeout = 1493596800;
            bip9_bit1_deployment.threshold = 1512;
            bip9_bit2_deployment.start = 1619222400;
            bip9_bit2_deployment.timeout = 1628640000;
            bip9_bit2_deployment.threshold = 1512;
            bip9_bit2_deployment.speedy = true;
            checkpoints =
            {
                { "000000ffbb50fc9898cdd36ec163e6ba23230164c0052a28876255b7dcf2cd36", 0 }
            };
            milestone = { "000000ffbb50fc9898cdd36ec163e6ba23230164c0052a28876255b7dcf2cd36", 0 };
            minimum_work = base16_hash("000000000000000000000000000000000000000000000000000062b98f25addd");
            break;
        }

        case chain::selection::testnet4:
        {
            prefix = wallet::ctx::grs::test;
            proof_of_work_limit = 0x1e00ffff;
            block_spacing_seconds = 60;
            genesis_block = chain::block
            {
                data_chunk
                {
                    0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0xbb, 0x28, 0x66, 0xaa, 0xca, 0x46, 0xc4, 0x42, 0x8a, 0xd0, 0x8b, 0x57,
                    0xbc, 0x9d, 0x14, 0x93, 0xab, 0xaf, 0x64, 0x72, 0x4b, 0x6c, 0x30, 0x52, 0xa7, 0xc8, 0xf9, 0x58,
                    0xdf, 0x68, 0xe9, 0x3c, 0x5c, 0x6d, 0xd9, 0x66, 0xff, 0xff, 0x00, 0x1e, 0x75, 0xf6, 0x62, 0x00,
                    0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x3a, 0x04, 0xff, 0xff, 0x00, 0x1d,
                    0x01, 0x04, 0x32, 0x50, 0x72, 0x65, 0x73, 0x73, 0x75, 0x72, 0x65, 0x20, 0x6d, 0x75, 0x73, 0x74,
                    0x20, 0x62, 0x65, 0x20, 0x70, 0x75, 0x74, 0x20, 0x6f, 0x6e, 0x20, 0x56, 0x6c, 0x61, 0x64, 0x69,
                    0x6d, 0x69, 0x72, 0x20, 0x50, 0x75, 0x74, 0x69, 0x6e, 0x20, 0x6f, 0x76, 0x65, 0x72, 0x20, 0x43,
                    0x72, 0x69, 0x6d, 0x65, 0x61, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x43, 0x41, 0x04, 0x67, 0x8a, 0xfd, 0xb0, 0xfe, 0x55, 0x48, 0x27, 0x19, 0x67, 0xf1,
                    0xa6, 0x71, 0x30, 0xb7, 0x10, 0x5c, 0xd6, 0xa8, 0x28, 0xe0, 0x39, 0x09, 0xa6, 0x79, 0x62, 0xe0,
                    0xea, 0x1f, 0x61, 0xde, 0xb6, 0x49, 0xf6, 0xbc, 0x3f, 0x4c, 0xef, 0x38, 0xc4, 0xf3, 0x55, 0x04,
                    0xe5, 0x1e, 0xc1, 0x12, 0xde, 0x5c, 0x38, 0x4d, 0xf7, 0xba, 0x0b, 0x8d, 0x57, 0x8a, 0x4c, 0x70,
                    0x2b, 0x6b, 0xf1, 0x1d, 0x5f, 0xac, 0x00, 0x00, 0x00, 0x00
                }, false
            };

            forks.bip16 = true;
            forks.bip30 = true;
            forks.bip34 = true;
            forks.bip42 = true;
            forks.bip65 = true;
            forks.bip66 = true;
            forks.bip68 = true;
            forks.bip90 = false;
            forks.bip112 = true;
            forks.bip113 = true;
            forks.bip141 = true;
            forks.bip143 = true;
            forks.bip147 = true;
            forks.bip341 = true;
            forks.bip342 = true;
            forks.bip54_timewarp = true;
            forks.bip54_timespan = true;
            forks.bip54_sigops = true;
            forks.bip54_txsize = true;
            forks.bip54_coinbase = true;
            forks.bip360 = false;
            forks.bip_csmux = false;
            forks.bip_panic = false;
            forks.bip_p521 = false;
            forks.retarget = true;                     // !regtest
            forks.difficult = false;                   // !testnet
            forks.time_warp_patch = true;              // testnet4
            forks.block_storm_patch = true;            // testnet4
            forks.signet = false;                      // signet
            forks.ltc_time_warp_patch = false;         // litecoin
            forks.ltc_retarget_overflow_patch = false; // litecoin
            forks.ltc_scrypt_proof_of_work = false;    // litecoin

            bip16_activation_time = 1329264000;
            bip34_activation_threshold = 0;
            bip34_enforcement_threshold = 0;
            bip34_activation_sample = 0;
            bip90_bip34_height = 1;
            bip90_bip65_height = 1;
            bip90_bip66_height = 1;
            bip9_bit0_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit1_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit2_deployment.start = chain::chain_state::deployment::always_active;
            checkpoints =
            {
                { "000000519399f41322d7a8c24bfdc409aa13a80160b43a57668c2ad62802fa5c", 0 }
            };
            milestone = { "000000519399f41322d7a8c24bfdc409aa13a80160b43a57668c2ad62802fa5c", 0 };
            minimum_work = base16_hash("0000000000000000000000000000000000000000000000000000000000000000");
            break;
        }

        case chain::selection::regtest:
        {
            prefix = wallet::ctx::grs::regtest;
            proof_of_work_limit = 0x2000ffff;
            block_spacing_seconds = 1;
            subsidy_interval_blocks = 150;
            retargeting_interval_seconds = 2 * 7 * 24 * 60 * 60;
            genesis_block = chain::block
            {
                data_chunk
                {
                    0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0xbb, 0x28, 0x66, 0xaa, 0xca, 0x46, 0xc4, 0x42, 0x8a, 0xd0, 0x8b, 0x57,
                    0xbc, 0x9d, 0x14, 0x93, 0xab, 0xaf, 0x64, 0x72, 0x4b, 0x6c, 0x30, 0x52, 0xa7, 0xc8, 0xf9, 0x58,
                    0xdf, 0x68, 0xe9, 0x3c, 0x02, 0xa8, 0xd4, 0x55, 0xff, 0xff, 0x00, 0x1e, 0x95, 0x0a, 0x64, 0x00,
                    0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x3a, 0x04, 0xff, 0xff, 0x00, 0x1d,
                    0x01, 0x04, 0x32, 0x50, 0x72, 0x65, 0x73, 0x73, 0x75, 0x72, 0x65, 0x20, 0x6d, 0x75, 0x73, 0x74,
                    0x20, 0x62, 0x65, 0x20, 0x70, 0x75, 0x74, 0x20, 0x6f, 0x6e, 0x20, 0x56, 0x6c, 0x61, 0x64, 0x69,
                    0x6d, 0x69, 0x72, 0x20, 0x50, 0x75, 0x74, 0x69, 0x6e, 0x20, 0x6f, 0x76, 0x65, 0x72, 0x20, 0x43,
                    0x72, 0x69, 0x6d, 0x65, 0x61, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x43, 0x41, 0x04, 0x67, 0x8a, 0xfd, 0xb0, 0xfe, 0x55, 0x48, 0x27, 0x19, 0x67, 0xf1,
                    0xa6, 0x71, 0x30, 0xb7, 0x10, 0x5c, 0xd6, 0xa8, 0x28, 0xe0, 0x39, 0x09, 0xa6, 0x79, 0x62, 0xe0,
                    0xea, 0x1f, 0x61, 0xde, 0xb6, 0x49, 0xf6, 0xbc, 0x3f, 0x4c, 0xef, 0x38, 0xc4, 0xf3, 0x55, 0x04,
                    0xe5, 0x1e, 0xc1, 0x12, 0xde, 0x5c, 0x38, 0x4d, 0xf7, 0xba, 0x0b, 0x8d, 0x57, 0x8a, 0x4c, 0x70,
                    0x2b, 0x6b, 0xf1, 0x1d, 0x5f, 0xac, 0x00, 0x00, 0x00, 0x00
                }, false
            };

            forks.bip16 = true;
            forks.bip30 = true;
            forks.bip34 = true;
            forks.bip42 = true;
            forks.bip65 = true;
            forks.bip66 = true;
            forks.bip68 = true;
            forks.bip90 = false;
            forks.bip112 = true;
            forks.bip113 = true;
            forks.bip141 = true;
            forks.bip143 = true;
            forks.bip147 = true;
            forks.bip341 = true;
            forks.bip342 = true;
            forks.bip54_timewarp = true;
            forks.bip54_timespan = true;
            forks.bip54_sigops = true;
            forks.bip54_txsize = true;
            forks.bip54_coinbase = true;
            forks.bip360 = false;
            forks.bip_csmux = false;
            forks.bip_panic = false;
            forks.bip_p521 = false;
            forks.retarget = false;                    // !regtest
            forks.difficult = true;                    // !testnet
            forks.time_warp_patch = false;             // testnet4
            forks.block_storm_patch = false;           // testnet4
            forks.signet = false;                      // signet
            forks.ltc_time_warp_patch = false;         // litecoin
            forks.ltc_retarget_overflow_patch = false; // litecoin
            forks.ltc_scrypt_proof_of_work = false;    // litecoin

            bip16_activation_time = 1329264000;
            bip34_activation_threshold = 0;
            bip34_enforcement_threshold = 0;
            bip34_activation_sample = 0;
            bip90_bip34_height = 1;
            bip90_bip65_height = 1;
            bip90_bip66_height = 1;
            bip9_bit0_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit1_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit2_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit3_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit4_deployment.start = chain::chain_state::deployment::always_active;
            checkpoints = {};
            milestone = { "000000ffbb50fc9898cdd36ec163e6ba23230164c0052a28876255b7dcf2cd36", 0 };
            minimum_work = base16_hash("0000000000000000000000000000000000000000000000000000000000000000");
            break;
        }

        case chain::selection::signet:
        {
            prefix = wallet::ctx::grs::test;
            proof_of_work_limit = 0x1e0377ae;
            genesis_block = chain::block
            {
                data_chunk
                {
                    0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0xbb, 0x28, 0x66, 0xaa, 0xca, 0x46, 0xc4, 0x42, 0x8a, 0xd0, 0x8b, 0x57,
                    0xbc, 0x9d, 0x14, 0x93, 0xab, 0xaf, 0x64, 0x72, 0x4b, 0x6c, 0x30, 0x52, 0xa7, 0xc8, 0xf9, 0x58,
                    0xdf, 0x68, 0xe9, 0x3c, 0x60, 0xdf, 0xba, 0x5f, 0xff, 0xff, 0x00, 0x1e, 0x02, 0xf0, 0xdf, 0x00,
                    0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x3a, 0x04, 0xff, 0xff, 0x00, 0x1d,
                    0x01, 0x04, 0x32, 0x50, 0x72, 0x65, 0x73, 0x73, 0x75, 0x72, 0x65, 0x20, 0x6d, 0x75, 0x73, 0x74,
                    0x20, 0x62, 0x65, 0x20, 0x70, 0x75, 0x74, 0x20, 0x6f, 0x6e, 0x20, 0x56, 0x6c, 0x61, 0x64, 0x69,
                    0x6d, 0x69, 0x72, 0x20, 0x50, 0x75, 0x74, 0x69, 0x6e, 0x20, 0x6f, 0x76, 0x65, 0x72, 0x20, 0x43,
                    0x72, 0x69, 0x6d, 0x65, 0x61, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x43, 0x41, 0x04, 0x67, 0x8a, 0xfd, 0xb0, 0xfe, 0x55, 0x48, 0x27, 0x19, 0x67, 0xf1,
                    0xa6, 0x71, 0x30, 0xb7, 0x10, 0x5c, 0xd6, 0xa8, 0x28, 0xe0, 0x39, 0x09, 0xa6, 0x79, 0x62, 0xe0,
                    0xea, 0x1f, 0x61, 0xde, 0xb6, 0x49, 0xf6, 0xbc, 0x3f, 0x4c, 0xef, 0x38, 0xc4, 0xf3, 0x55, 0x04,
                    0xe5, 0x1e, 0xc1, 0x12, 0xde, 0x5c, 0x38, 0x4d, 0xf7, 0xba, 0x0b, 0x8d, 0x57, 0x8a, 0x4c, 0x70,
                    0x2b, 0x6b, 0xf1, 0x1d, 0x5f, 0xac, 0x00, 0x00, 0x00, 0x00
                }, false
            };

            forks.bip16 = true;
            forks.bip30 = true;
            forks.bip34 = true;
            forks.bip42 = true;
            forks.bip65 = true;
            forks.bip66 = true;
            forks.bip68 = true;
            forks.bip90 = false;
            forks.bip112 = true;
            forks.bip113 = true;
            forks.bip141 = true;
            forks.bip143 = true;
            forks.bip147 = true;
            forks.bip341 = true;
            forks.bip342 = true;
            forks.bip54_timewarp = true;
            forks.bip54_timespan = true;
            forks.bip54_sigops = true;
            forks.bip54_txsize = true;
            forks.bip54_coinbase = true;
            forks.bip360 = false;
            forks.bip_csmux = false;
            forks.bip_panic = false;
            forks.bip_p521 = false;
            forks.retarget = true;                     // !regtest
            forks.difficult = true;                    // !testnet
            forks.time_warp_patch = false;             // testnet4
            forks.block_storm_patch = false;           // testnet4
            forks.signet = true;                       // signet
            forks.ltc_time_warp_patch = false;         // litecoin
            forks.ltc_retarget_overflow_patch = false; // litecoin
            forks.ltc_scrypt_proof_of_work = false;    // litecoin

            bip16_activation_time = 1329264000;
            bip34_activation_threshold = 0;
            bip34_enforcement_threshold = 0;
            bip34_activation_sample = 0;
            bip90_bip34_height = 1;
            bip90_bip65_height = 1;
            bip90_bip66_height = 1;
            bip9_bit0_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit1_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit2_deployment.start = chain::chain_state::deployment::always_active;
            checkpoints =
            {
                { "0000007fcaa2a27993c6cde9e7818c254357af517b876ceba2f23592bb14ab31", 0 }
            };
            milestone = { "0000007fcaa2a27993c6cde9e7818c254357af517b876ceba2f23592bb14ab31", 0 };
            minimum_work = base16_hash("00000000000000000000000000000000000000000000000000000b0290e01b1d");
            signet_challenge = base16_chunk("51210379156a07950b904a74e0d276e6d96bb61c4e0f89c9f69d3a5f75f161c9f8684051ae");
            break;
        }

        case chain::selection::testnet5:
        {
            prefix = wallet::ctx::grs::test;
            proof_of_work_limit = 0x1a0fffff;

            genesis_block = chain::block
            {
                data_chunk
                {
                    0x00, 0xc0, 0x30, 0x22, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x8d, 0xe2, 0xa6, 0xb5,
                    0x56, 0xec, 0xb5, 0x67, 0x79, 0xc3, 0x44, 0x81,
                    0xed, 0xe7, 0x67, 0xf0, 0x9b, 0x2a, 0xe2, 0x14,
                    0xf3, 0x7a, 0xb1, 0xad, 0x34, 0x08, 0x5b, 0x5c,
                    0xb6, 0x99, 0x58, 0x8c, 0x91, 0xeb, 0xf7, 0x6a,
                    0xff, 0xff, 0x0f, 0x1a, 0x31, 0x91, 0x3d, 0x65,
                    0x01, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff,
                    0xff, 0xff, 0x5b, 0x04, 0xff, 0xff, 0x00, 0x1d,
                    0x01, 0x04, 0x4c, 0x52, 0x32, 0x30, 0x32, 0x36,
                    0x2d, 0x31, 0x31, 0x2d, 0x31, 0x34, 0x20, 0x39,
                    0x37, 0x35, 0x37, 0x34, 0x34, 0x20, 0x30, 0x30,
                    0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                    0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30, 0x30,
                    0x30, 0x31, 0x32, 0x33, 0x65, 0x32, 0x36, 0x38,
                    0x31, 0x65, 0x32, 0x66, 0x38, 0x32, 0x61, 0x63,
                    0x64, 0x63, 0x62, 0x39, 0x34, 0x33, 0x30, 0x61,
                    0x31, 0x35, 0x65, 0x65, 0x63, 0x32, 0x34, 0x63,
                    0x63, 0x38, 0x35, 0x62, 0x34, 0x30, 0x30, 0x36,
                    0x39, 0x31, 0x64, 0x34, 0x37, 0x39, 0xff, 0xff,
                    0xff, 0xff, 0x01, 0x00, 0xf2, 0x05, 0x2a, 0x01,
                    0x00, 0x00, 0x00, 0x0a, 0x6a, 0x08, 0x95, 0xeb,
                    0xf7, 0x6a, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00,
                    0x00, 0x00
                }, false
            };

            forks.bip16 = true;
            forks.bip30 = true;
            forks.bip34 = true;
            forks.bip42 = true;
            forks.bip65 = true;
            forks.bip66 = true;
            forks.bip68 = true;
            forks.bip90 = false;
            forks.bip112 = true;
            forks.bip113 = true;
            forks.bip141 = true;
            forks.bip143 = true;
            forks.bip147 = true;
            forks.bip341 = true;
            forks.bip342 = true;
            forks.bip54_timewarp = true;
            forks.bip54_timespan = true;
            forks.bip54_sigops = true;
            forks.bip54_txsize = true;
            forks.bip54_coinbase = true;
            forks.bip360 = false;
            forks.bip_csmux = false;
            forks.bip_panic = false;
            forks.bip_p521 = false;
            forks.retarget = true;                     // !regtest
            forks.difficult = true;                    // !testnet
            forks.time_warp_patch = false;             // testnet4
            forks.block_storm_patch = false;           // testnet4
            forks.signet = false;                      // signet
            forks.ltc_time_warp_patch = false;         // litecoin
            forks.ltc_retarget_overflow_patch = false; // litecoin
            forks.ltc_scrypt_proof_of_work = false;    // litecoin

            bip16_activation_time = 1329264000;
            bip34_activation_threshold = 0;
            bip34_enforcement_threshold = 0;
            bip34_activation_sample = 0;
            bip90_bip34_height = 0;
            bip90_bip65_height = 0;
            bip90_bip66_height = 0;
            bip9_bit0_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit1_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit2_deployment.start = chain::chain_state::deployment::always_active;
            bip9_bit3_deployment.start = chain::chain_state::deployment::always_active;
            bip9_activation_period = 2016;
            bip9_bit4_deployment.start = 1803859200;
            bip9_bit4_deployment.timeout = 1811808000;
            bip9_bit4_deployment.threshold = 1512;

            checkpoints =
            {
                { "c7209b7185672df8e2a6701f3d13e07cada646577a681c53bd5345b565f5d408", 0 }
            };
            milestone = { "c7209b7185672df8e2a6701f3d13e07cada646577a681c53bd5345b565f5d408", 0 };
            minimum_work = base16_hash("0000000000000000000000000000000000000000000000000000000000000000");
            break;
        }

        default:
        case chain::selection::none:
        {
        }
    }
}

void settings::initialize() NOEXCEPT
{
    genesis_network = chain::selection::none;
    if (!genesis_block.is_valid())
        return;

    const auto genesis = genesis_block.hash();
    const settings current{ network };
    if (current.genesis_block.is_valid() &&
        current.genesis_block.hash() == genesis)
    {
        genesis_network = network;
        return;
    }

    for (const auto word: config::selection::words)
    {
        chain::selection context{};
        if (config::selection::from_word(context, word) &&
            settings{ context }.genesis_block.hash() == genesis)
        {
            genesis_network = context;
            return;
        }
    }
}

// Computed properties.
// ----------------------------------------------------------------------------
// Not used internal to system.

// The exact maximum amount of money (as of bip42).
//*****************************************************************************
// CONSENSUS: This assumes bip42 as otherwise money supply is unbounded.
//*****************************************************************************
//*****************************************************************************
// CONSENSUS: Satoshi client uses "sanity check" value effectively based on
// round but incorrect value of recursive_money, which is higher than this true
// value. Despite comments to the contrary in satoshi code, value could not be
// consensus critical unless it was *less* than true value. This is not a
// consensus-critical method, as consensus limit on money is strictly a function
// of subsidy recursion and overspend constraints.
//*****************************************************************************
uint64_t settings::max_money() const NOEXCEPT
{
    std::function<uint64_t(uint64_t)> total = [&](uint64_t subsidy) NOEXCEPT
    {
        // Guarded by parameterization (config).
        BC_PUSH_WARNING(NO_THROW_IN_NOEXCEPT)
        return is_zero(subsidy) ? 0 : safe_add(subsidy, total(subsidy >> 1));
        BC_POP_WARNING()
    };

    // Guarded by parameterization (config).
    BC_PUSH_WARNING(NO_THROW_IN_NOEXCEPT)
    return safe_multiply<uint64_t>(total(initial_subsidy()),
        subsidy_interval_blocks);
    BC_POP_WARNING()
}

// The initial block subsidy in satoshis.
uint64_t settings::initial_subsidy() const NOEXCEPT
{
    return bitcoin_to_satoshi(initial_subsidy_bitcoin);
}

// Used to initialize initial subsidy setting.
uint64_t settings::bitcoin_to_satoshi(uint64_t value) const NOEXCEPT
{
    // Guarded by parameterization (config).
    BC_PUSH_WARNING(NO_THROW_IN_NOEXCEPT)
    return safe_multiply(value, chain::satoshi_per_bitcoin);
    BC_POP_WARNING()
}

uint32_t settings::flags() const NOEXCEPT
{
    return chain::chain_state::configured_flags(forks);
}

// Computed properties.
// ----------------------------------------------------------------------------
// Used by node.

chain::checkpoints settings::sorted_checkpoints() const NOEXCEPT
{
    return sort_copy(checkpoints);
}

chain::checkpoint settings::top_checkpoint() const NOEXCEPT
{
    if (checkpoints.empty())
        return { genesis_block.hash(), zero };

    return sorted_checkpoints().back();
}

// Computed properties.
// ----------------------------------------------------------------------------
// Used internal to system.

// The lower bound for the retargeting timespan.
uint32_t settings::minimum_timespan() const NOEXCEPT
{
    // TODO: optimize to prevent recomputation.
    return chain::chain_state::minimum_timespan(retargeting_interval_seconds,
        retargeting_factor);
}

// The upper bound for the retargeting timespan.
uint32_t settings::maximum_timespan() const NOEXCEPT
{
    // TODO: optimize to prevent recomputation.
    return chain::chain_state::maximum_timespan(retargeting_interval_seconds,
        retargeting_factor);
}

// The target number of blocks for 2 weeks of work (2016 blocks).
uint32_t settings::retargeting_interval() const NOEXCEPT
{
    // TODO: optimize to prevent recomputation.
    return chain::chain_state::retargeting_interval(
        retargeting_interval_seconds, block_spacing_seconds);
}

} // namespace system
} // namespace libbitcoin
