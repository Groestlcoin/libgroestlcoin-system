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
#include <bitcoin/system/hash/functions.hpp>

#include <array>
#include <cstring>
#include <bitcoin/system/data/data.hpp>
#include <bitcoin/system/define.hpp>

extern "C" {
#include "groestl/sph_groestl.h"
}

namespace libbitcoin {
namespace system {

static long_hash groestl512_hash_bytes(const uint8_t* data, size_t size) NOEXCEPT
{
    static constexpr uint8_t blank[]{ 0 };
    long_hash out{};
    sph_groestl512_context context{};
    sph_groestl512_init(&context);
    sph_groestl512(&context, size == zero ? blank : data, size);
    sph_groestl512_close(&context, out.data());
    return out;
}

long_hash groestl512_hash(size_t size, const uint8_t* data) NOEXCEPT
{
    return groestl512_hash_bytes(data, size);
}

hash_digest groestl_hash(size_t size, const uint8_t* data) NOEXCEPT
{
    const auto first = groestl512_hash_bytes(data, size);
    const auto second = groestl512_hash_bytes(first.data(), first.size());
    hash_digest out{};
    std::memcpy(out.data(), second.data(), out.size());
    return out;
}

hash_digest groestl_hash(const hash_digest& left,
    const hash_digest& right) NOEXCEPT
{
    std::array<uint8_t, hash_size * two> buffer{};
    std::memcpy(buffer.data(), left.data(), left.size());
    std::memcpy(buffer.data() + left.size(), right.data(), right.size());
    return groestl_hash(buffer.size(), buffer.data());
}

} // namespace system
} // namespace libbitcoin
