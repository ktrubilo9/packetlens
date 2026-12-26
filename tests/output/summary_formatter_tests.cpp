#include <packetlens/output/summary_formatter.hpp>
#include <catch2/catch_test_macros.hpp>

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string>

using namespace packetlens;

namespace {
RawFrame frame(std::size_t captured, std::size_t original,
               std::chrono::system_clock::duration offset = {}) {
    RawFrame result;
    result.data.resize(captured);
    result.original_length = original;
    result.timestamp = std::chrono::system_clock::time_point{offset};
    return result;
}

DecodedPacket udp(std::uint16_t source_port) {
    DecodedPacket result;
    result.network_protocol = NetworkProtocol::IPv4;
    result.transport_protocol = TransportProtocol::UDP;
    result.ipv4 = IPv4Info{};
    result.ipv4->source = {192, 0, 2, 1};
    result.ipv4->destination = {198, 51, 100, 2};
    result.transport = UdpInfo{source_port, 9000, 8};
    return result;
}

class Totals {
public:
    Statistics statistics;
    FlowTable flows;

    void add(const RawFrame& raw, const DecodedPacket& packet) {
        statistics.add(raw, packet);
        flows.add(raw, packet);
    }
    std::string text() const { return format_summary(statistics, flows); }
};
}

TEST_CASE("Summary of no packets shows only the totals", "[summary]") {
    CHECK(Totals{}.text() ==
          "Packets                        0\n"
          "Original bytes                 0\n"
          "Captured bytes                 0\n");
}

TEST_CASE("Summary shows known dropped packets after the totals", "[summary][drops]") {
    const Totals totals;
    CHECK(format_summary(totals.statistics, totals.flows, 39778) ==
          "Packets                        0\n"
          "Original bytes                 0\n"
          "Captured bytes                 0\n"
          "Dropped packets            39778\n");
}

TEST_CASE("Summary shows totals, protocols, decode results and flows", "[summary]") {
    Totals totals;
    totals.add(frame(60, 60), udp(40000));
    auto truncated = udp(40001);
    truncated.status = DecodeStatus::Truncated;
    totals.add(frame(96, 1514), truncated);

    auto tcp = udp(0);
    tcp.transport_protocol = TransportProtocol::TCP;
    TcpInfo info{};
    info.source_port = 49153;
    info.destination_port = 443;
    tcp.transport = info;
    totals.add(frame(54, 54), tcp);

    DecodedPacket arp;
    arp.network_protocol = NetworkProtocol::ARP;
    arp.status = DecodeStatus::Unsupported;
    totals.add(frame(42, 42), arp);

    CHECK(totals.text() ==
          "Packets                        4\n"
          "Original bytes              1670\n"
          "Captured bytes               252\n"
          "Duration              0.000000 s\n"
          "Packet rate                  n/a\n"
          "Bit rate                     n/a\n"
          "\n"
          "Protocols\n"
          "  TCP                          1\n"
          "  UDP                          2\n"
          "  ARP                          1\n"
          "\n"
          "Decode results\n"
          "  Complete                     2\n"
          "  Truncated                    1\n"
          "  Unsupported                  1\n"
          "\n"
          "Top flows by original bytes (3 of 3)\n"
          "           Bytes         Packets  Flow\n"
          "            1514               1  UDP 192.0.2.1.40001 > 198.51.100.2.9000\n"
          "              60               1  UDP 192.0.2.1.40000 > 198.51.100.2.9000\n"
          "              54               1  TCP 192.0.2.1.49153 > 198.51.100.2.443\n");
}

TEST_CASE("Summary without flows has no flow table", "[summary]") {
    Totals totals;
    totals.add(frame(60, 60), DecodedPacket{});
    CHECK(totals.text() ==
          "Packets                        1\n"
          "Original bytes                60\n"
          "Captured bytes                60\n"
          "Duration              0.000000 s\n"
          "Packet rate                  n/a\n"
          "Bit rate                     n/a\n"
          "\n"
          "Protocols\n"
          "  Other                        1\n"
          "\n"
          "Decode results\n"
          "  Complete                     1\n");
}

TEST_CASE("Summary lists at most ten flows", "[summary]") {
    Totals totals;
    for (std::uint16_t port = 1; port <= 11; ++port) {
        totals.add(frame(60u + port, 60u + port), udp(port));
    }
    const auto text = totals.text();
    CHECK(text.find("(10 of 11)") != std::string::npos);
    CHECK(text.find("192.0.2.1.11 >") != std::string::npos);
    CHECK(text.find("192.0.2.1.2 >") != std::string::npos);
    // The smallest flow is left out.
    CHECK(text.find("192.0.2.1.1 >") == std::string::npos);
}

TEST_CASE("Summary shows duration and rates for in-order and out-of-order packets", "[summary]") {
    using namespace std::chrono_literals;
    Totals totals;
    totals.add(frame(96, 150, 2s), DecodedPacket{});
    totals.add(frame(50, 50, 0s), DecodedPacket{});

    CHECK(totals.text() ==
          "Packets                        2\n"
          "Original bytes               200\n"
          "Captured bytes               146\n"
          "Duration              2.000000 s\n"
          "Packet rate            1.0 pkt/s\n"
          "Bit rate             800.0 bit/s\n"
          "\n"
          "Protocols\n"
          "  Other                        2\n"
          "\n"
          "Decode results\n"
          "  Complete                     2\n");
}
