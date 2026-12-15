#pragma once

#include "Engine/Core/Logger.h"

#include "Engine/Debug/Assert.h"

#include <stdint.h>

#include <filesystem>

#include <optional>

namespace Copper {

    namespace fs = std::filesystem;

    typedef  int8_t int8;
    typedef uint8_t uint8;

    typedef  int16_t int16;
    typedef uint16_t uint16;

    typedef  int32_t int32;
    typedef uint32_t uint32;

    typedef  int64_t int64;
    typedef uint64_t uint64;

}

template<> struct fmt::formatter<Copper::fs::path> : fmt::formatter<std::string> {

    auto format(const Copper::fs::path& path, format_context& ctx) const -> decltype(ctx.out()) {

        return fmt::format_to(ctx.out(), "{}", path.string());

    }

};
