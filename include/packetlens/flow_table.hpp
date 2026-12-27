#ifndef FLOW_TABLE_HPP
#define FLOW_TABLE_HPP

#include <packetlens/capture/raw_frame.hpp>
#include <packetlens/decode/decoded_packet.hpp>

#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <map>
#include <vector>

namespace packetlens {
    /// Identifies packets sent in one direction between two TCP or UDP ports.
    struct FlowKey {
        TransportProtocol protocol{TransportProtocol::None};
        std::array<std::uint8_t, 4> source{};
        std::uint16_t source_port{0};
        std::array<std::uint8_t, 4> destination{};
        std::uint16_t destination_port{0};

        auto operator<=>(const FlowKey&) const = default;
    };

    struct Flow {
        FlowKey key;
        std::uint64_t packets{0};
        /// Packet bytes on the network, including those the capture did not store.
        std::uint64_t bytes{0};
    };

    /// Counts packets and bytes of each TCP and UDP flow, up to a configured limit.
    class FlowTable {
    public:
        static constexpr std::size_t kDefaultMaxFlows = 10000;

        FlowTable() noexcept = default;
        explicit FlowTable(std::size_t max_flows) noexcept : max_flows_(max_flows) {}

        /// Ignores packets without decoded ports, for example ICMP and later fragments.
        void add(const RawFrame& frame, const DecodedPacket& packet);

        std::size_t size() const;
        std::size_t max_flows() const noexcept { return max_flows_; }
        bool truncated() const noexcept { return truncated_; }
        /// Returns up to limit flows, the one with the most bytes first.
        std::vector<Flow> top(std::size_t limit) const;

    private:
        struct Counters {
            std::uint64_t packets{0};
            std::uint64_t bytes{0};
        };

        std::size_t max_flows_{kDefaultMaxFlows};
        bool truncated_{false};
        std::map<FlowKey, Counters> flows_;
    };
}

#endif
