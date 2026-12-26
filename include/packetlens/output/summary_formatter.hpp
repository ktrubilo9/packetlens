#ifndef SUMMARY_FORMATTER_HPP
#define SUMMARY_FORMATTER_HPP

#include <packetlens/flow_table.hpp>
#include <packetlens/statistics.hpp>

#include <cstdint>
#include <optional>
#include <string>

namespace packetlens {
    /// Returns the text report printed by --summary. Protocols and results without packets are left out.
    /// dropped_packets is shown also when it is 0, and left out when it is not known.
    std::string format_summary(const Statistics& statistics, const FlowTable& flows,
                               std::optional<std::uint64_t> dropped_packets = std::nullopt);
}

#endif
