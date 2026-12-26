# PacketLens

A small packet sniffer for the Linux terminal, written in C++20. Point it at a network interface or
a PCAP file, and it shows what is inside.

```text
$ packetlens --read vlan.pcap
22:13:20.000000 VLAN 5 IP 192.0.2.1.40000 > 198.51.100.2.9000: UDP, length 17
22:13:20.100000 VLAN 100 VLAN 5 IP 192.0.2.1.40001 > 198.51.100.2.9000: UDP, length 17
22:13:20.200000 VLAN 5 IP 192.0.2.1.49153 > 198.51.100.2.443: TCP, flags [S], seq 1000, ack 0
```

It is a hobby project, now at version 0.3.0. It will not replace Wireshark, and it is not meant to.
The plan is to do a few protocols well, mostly the ones used in mobile networks.

## Try it

You need Linux, Git, CMake 3.19+ and a C++20 compiler.

```sh
git clone --recurse-submodules https://github.com/ktrubilo9/packetlens.git
cd packetlens
cmake -S . -B build
cmake --build build --parallel

# read a sample file, no root needed
./build/packetlens --read tests/fixtures/sample_udp.pcap

# or look at your own traffic (replace eth0 with your interface)
sudo ./build/packetlens --interface eth0
```

Press Ctrl+C to stop. Add `--summary` to get totals and the largest flows instead of single packets.

## What it can do

- Capture live traffic, or read and write PCAP files.
- Decode Ethernet, VLAN tags, IPv4, TCP, UDP and ICMP.
- Show the largest flows, and tell you if the kernel dropped packets.
- Say honestly when a packet is cut off or broken.

IPv6, ARP details, filters and JSON are not there yet. See the
[full list of limitations](docs/usage.md#limitations).

## Where to find things

| I want to... | Go to |
| --- | --- |
| install it as a Debian package, or build it | [docs/building.md](docs/building.md) |
| see all options and understand the output | [docs/usage.md](docs/usage.md) |
| run the tests or the fuzzer | [docs/development.md](docs/development.md) |
| know what comes next | [ROADMAP.md](ROADMAP.md) |

## Want to help?

Pick an [open issue](https://github.com/ktrubilo9/packetlens/issues) and leave a comment before you
start, so that two people do not write the same code. Questions and draft pull requests are welcome.

## License

[MIT](LICENSE)
