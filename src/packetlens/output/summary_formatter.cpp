#include <packetlens/output/summary_formatter.hpp>

#include <fmt/format.h>
#include <fmt/ranges.h>

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <optional>
#include <string_view>
#include <utility>

namespace packetlens {
    namespace {
        constexpr std::size_t kTopFlows = 10;

        constexpr std::array kProtocolNames{
            std::pair{ProtocolGroup::Tcp, "TCP"},
            std::pair{ProtocolGroup::Udp, "UDP"},
            std::pair{ProtocolGroup::Icmp, "ICMP"},
            std::pair{ProtocolGroup::OtherIpv4, "Other IPv4"},
            std::pair{ProtocolGroup::Arp, "ARP"},
            std::pair{ProtocolGroup::Ipv6, "IPv6"},
            std::pair{ProtocolGroup::Other, "Other"},
        };

        constexpr std::array kStatusNames{
            std::pair{DecodeStatus::Complete, "Complete"},
            std::pair{DecodeStatus::Truncated, "Truncated"},
            std::pair{DecodeStatus::Malformed, "Malformed"},
            std::pair{DecodeStatus::Unsupported, "Unsupported"},
            std::pair{DecodeStatus::LaterFragment, "Later fragment"},
        };

        void append_counter(std::string& text, std::string_view name, std::uint64_t value) {
            fmt::format_to(std::back_inserter(text), "{:<16}{:>16}\n", name, value);
        }

        void append_text(std::string& text, std::string_view name, std::string_view value) {
            fmt::format_to(std::back_inserter(text), "{:<16}{:>16}\n", name, value);
        }

        void append_duration_and_rates(std::string& text, const Statistics& statistics) {
            const auto duration = statistics.duration();
            if (!duration) {
                return;
            }
            const double seconds = std::chrono::duration<double>(*duration).count();
            append_text(text, "Duration", fmt::format("{:.6f} s", seconds));
            if (seconds > 0.0) {
                const double packets_per_sec = static_cast<double>(statistics.packets()) / seconds;
                const double bits_per_sec =
                    static_cast<double>(statistics.original_bytes()) * 8.0 / seconds;
                append_text(text, "Packet rate", fmt::format("{:.1f} pkt/s", packets_per_sec));
                append_text(text, "Bit rate", fmt::format("{:.1f} bit/s", bits_per_sec));
            } else {
                append_text(text, "Packet rate", "n/a");
                append_text(text, "Bit rate", "n/a");
            }
        }

        // Works for protocols and decode results: Statistics::count accepts both.
        template <typename Names>
        void append_section(std::string& text, std::string_view title, const Names& names,
                            const Statistics& statistics) {
            fmt::format_to(std::back_inserter(text), "\n{}\n", title);
            for (const auto& [value, name] : names) {
                if (const auto count = statistics.count(value); count != 0) {
                    append_counter(text, fmt::format("  {}", name), count);
                }
            }
        }

        std::string format_flow(const FlowKey& key) {
            return fmt::format("{} {}.{} > {}.{}",
                key.protocol == TransportProtocol::TCP ? "TCP" : "UDP",
                fmt::join(key.source, "."), key.source_port,
                fmt::join(key.destination, "."), key.destination_port);
        }
    }

    std::string format_summary(const Statistics& statistics, const FlowTable& flows,
                               std::optional<std::uint64_t> dropped_packets) {
        std::string text;
        append_counter(text, "Packets", statistics.packets());
        append_counter(text, "Original bytes", statistics.original_bytes());
        append_counter(text, "Captured bytes", statistics.captured_bytes());
        if (dropped_packets) {
            append_counter(text, "Dropped packets", *dropped_packets);
        }

        if (statistics.packets() == 0) {
            return text;
        }

        append_duration_and_rates(text, statistics);

        append_section(text, "Protocols", kProtocolNames, statistics);
        append_section(text, "Decode results", kStatusNames, statistics);

        const auto top = flows.top(kTopFlows);
        if (top.empty()) {
            return text;
        }

        auto out = std::back_inserter(text);
        fmt::format_to(out, "\nTop flows by original bytes ({} of {})\n", top.size(), flows.size());
        fmt::format_to(out, "{:>16}{:>16}  {}\n", "Bytes", "Packets", "Flow");
        for (const auto& flow : top) {
            fmt::format_to(out, "{:>16}{:>16}  {}\n", flow.bytes, flow.packets, format_flow(flow.key));
        }
        return text;
    }
}
