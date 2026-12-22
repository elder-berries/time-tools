#pragma once


#include <utility>
#include "timetools/typeutils.hpp"


namespace timetools {
    inline constexpr u32 MILLIS_PER_SECOND {1'000};
    inline constexpr u32 MICROS_PER_MILLISECOND {1'000};
    inline constexpr u32 NANOS_PER_MICROSECOND {1'000};

    inline constexpr u32 MICROS_PER_SECOND {
        MILLIS_PER_SECOND * MICROS_PER_MILLISECOND
    };

    inline constexpr u32 NANOS_PER_MILLISECOND {
        MICROS_PER_MILLISECOND * NANOS_PER_MICROSECOND
    };

    inline constexpr u32 NANOS_PER_SECOND {
        MICROS_PER_SECOND * NANOS_PER_MICROSECOND
    };   

    template <typename _>
    using Pair = std::pair<_, _>;

    template <typename _>
    constexpr auto divmod = [](_ a, _ b) noexcept
        -> Pair<_>
    {
        return Pair<_> {
            a / b,
            a % b
        };
    };

    class Duration final {
        // Amount of seconds held.
        u64 seconds;
        // Amount of nanoseconds held.
        u32 nanoseconds;

    public:
        explicit constexpr Duration(u64 totalsecs, u32 totalnanos) noexcept {
            const auto [moresecs, rem] = divmod(totalnanos, NANOS_PER_SECOND);
            const auto nanos = static_cast<u32>(rem); 

            return Duration {
                totalsecs + moresecs,
                nanos
            };
        }

        constexpr Duration() noexcept = default;

        [[nodiscard]]
        static constexpr Duration ZERO() noexcept {
            return Duration {};
        }

        [[nodiscard]]
        static constexpr Duration MIN() noexcept {
            return ZERO();
        }

        [[nodiscard]]
        static constexpr Duration MAX() noexcept {
            return Duration {
                ~decltype(seconds){0},
                ~decltype(nanoseconds){0}
            };
        }

        [[nodiscard]]
        static constexpr auto from_seconds(u64 totalsecs) noexcept
                                                 -> Duration
        {
            return Duration {
                totalsecs,
                0
            };
        }

        [[nodiscard]]
        static constexpr auto from_milliseconds(u64 totalmillis) noexcept
                                                            -> Duration
        {
            const auto [secs, rem] = divmod(totalmillis, MILLIS_PER_SECOND);
            const auto nanos = static_cast<u32>(rem) * NANOS_PER_MILLISECOND;

            return Duration {
                secs,
                nanos
            };
        }       

        [[nodiscard]]
        static constexpr auto from_microseconds(u64 totalmicros) noexcept
                                                        -> Duration
        {
            const auto [secs, rem] = divmod(totalmicros, MICROS_PER_SECOND);
            const auto nanos = static_cast<u32>(rem) * NANOS_PER_MICROSECOND;

            return Duration {
                secs,
                nanos
            };
        }

        [[nodiscard]]
        static constexpr auto from_nanoseconds(u64 totalnanos) noexcept
                                                     -> Duration
        {
            const auto [secs, rem] = divmod(totalnanos, NANOS_PER_SECOND);
            const auto nanos = static_cast<u32>(rem);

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
