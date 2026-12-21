#pragma once


#include "timetools/typeutils.hpp"


namespace timetools {
    static constexpr u32 MILLIS_PER_SECOND {1'000};
    static constexpr u32 NANOS_PER_SECOND {1'000'000'000};
    static constexpr u32 NANOS_PER_MILLISECOND {1'000'000};
    static constexpr u32 NANOS_PER_MICROSECOND {1'000};

    template <typename Uint>
    using PairOfUints = std::pair<Uint, Uint>;

    template <typename Uint>
    constexpr auto divmod = [](Uint a, Uint b) noexcept
        -> PairOfUints
    {
        return PairOfUints {
            a / b,
            a % b
        };
    };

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
        static constexpr auto from_seconds(u64 secs) noexcept
                                                 -> Duration
        {
            return Duration {
                secs,
                0
            };
        }

        [[nodiscard]]
        static constexpr auto from_milliseconds(u64 millis) noexcept
                                                        -> Duration
        {
            const auto [secs, millisrem] = divmod(millis, MILLIS_PER_SECOND);
            const auto nanos = static_cast<u32>(millisrem) * NANOS_PER_MILLISECOND;

            return Duration {
                secs,
                nanos
            };
        }       

        [[nodiscard]]
        constexpr bool is_zero() const noexcept {
            return seconds == 0 && nanoseconds == 0;
        }


    };
} // namespace timetools
