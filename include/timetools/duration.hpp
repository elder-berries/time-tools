#pragma once


#include "timetools/typeutils.hpp"


namespace timetools {
    static constexpr u32 NANOS_PER_SECOND {1'000'000'000};
    static constexpr u32 NANOS_PER_MILLISECOND {1'000'000};
    static constexpr u32 NANOS_PER_MICROSECOND {1'000};

    class Duration final {
        // Amount of seconds held.
        u64 seconds;
        // Amount of nanoseconds held.
        u32 nanoseconds;

        explicit constexpr Duration(u64 seconds_, u32 nanoseconds_) noexcept
            : seconds(seconds_), nanoseconds(nanoseconds_) {}

    public:
        [[nodiscard]]
        constexpr Duration() noexcept = default();

        [[nodiscard]]
        static constexpr Duration ZERO() noexcept {
            return Duration {};
        }

        [[nodiscard]]
        static constexpr Duration MAX() noexcept {
            return Duration {
                ~decltype(seconds){0},
                ~decltype(nanoseconds){0}
            };
        }

        [[nodiscard]]


    };
} // namespace timetools
