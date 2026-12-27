# Using PacketLens

The examples run a program built in the repository, from its main directory. If you installed the
package, use `packetlens` instead of `./build/packetlens`.

## Live capture

Capture 10 packets from an interface:

```sh
sudo ./build/packetlens --interface eth0 --count 10
```

Replace `eth0` with your interface name. Omit `--count` to capture until interrupted
with Ctrl+C. The first Ctrl+C stops the capture cleanly, and a second one ends the program
at once.

## Reading a file

Read a capture file (no root privileges required):

```sh
./build/packetlens --read tests/fixtures/sample_udp.pcap
```

Output:

```text
22:13:20.000000 IP 192.0.2.1.40000 > 198.51.100.2.9000: UDP, length 17
22:13:20.100000 IP 192.0.2.1.40001 > 198.51.100.2.9000: UDP, length 17
22:13:20.200000 IP 192.0.2.1.40002 > 198.51.100.2.9000: UDP, length 17
```

Each line shows the UTC timestamp to microsecond precision, source and destination
IPv4 addresses and ports, protocol, and UDP payload length in bytes.

A TCP line shows the flags in square brackets: `F` FIN, `S` SYN, `R` RST, `P` PSH,
`.` ACK, and `U` URG, or `[none]`:

```text
22:13:20.000000 IP 192.0.2.1.49153 > 198.51.100.2.443: TCP, flags [S.], seq 1, ack 2
```

A packet with a VLAN tag shows its VLAN ID. With two tags, the outer one comes first:

```text
22:13:20.100000 VLAN 100 VLAN 5 IP 192.0.2.1.40001 > 198.51.100.2.9000: UDP, length 17
```

A mark at the end of a line means that the packet was not fully decoded:

| Mark | Meaning |
| --- | --- |
| `[truncated]` | The capture stored only the first part of the packet |
| `[malformed]` | The packet has an impossible header field or length |
| `[later fragment]` | An IP fragment without the TCP or UDP header |

## Summary

Show totals and the 10 largest flows instead of packets:

```sh
./build/packetlens --read tests/fixtures/sample_udp.pcap --summary
```

```text
Packets                        3
Original bytes               180
Captured bytes               180
Duration              0.200000 s
Packet rate           15.0 pkt/s
Bit rate            7200.0 bit/s

Protocols
  UDP                          3

Decode results
  Complete                     3

Top flows by original bytes (3 of 3)
           Bytes         Packets  Flow
              60               1  UDP 192.0.2.1.40000 > 198.51.100.2.9000
              60               1  UDP 192.0.2.1.40001 > 198.51.100.2.9000
              60               1  UDP 192.0.2.1.40002 > 198.51.100.2.9000
```

A flow is one direction of a TCP or UDP connection, so a connection with replies has two.
Original bytes include those that a shortened capture did not store. A live capture prints
its summary after `--count` packets or when you press Ctrl+C.

## Dropped packets

If packets arrive faster than PacketLens reads them, the kernel drops some. The summary of a live
capture shows their number as `Dropped packets`, also when it is 0. They are not part of the other
numbers. Without `--summary`, a warning is printed to standard error if packets were dropped:

```text
warning: packets dropped by the kernel: 39778
```

A capture file does not contain this number, so it is not shown with `--read`.

## Saving packets

Save the packets to a PCAP file while they are shown:

```sh
sudo ./build/packetlens --interface eth0 --write capture.pcap
```

The file contains every processed packet, even if it could not be decoded, with its exact time
and original length. `--write` works with `--summary`, `--count` and `--read` too.
An existing file is replaced, but not if it is the file given to `--read`: that is an error.

## Options

| Option | Description |
| --- | --- |
| `-i, --interface <name>` | Network interface to capture from |
| `-r, --read <file>` | Read Ethernet packets from a classic PCAP file |
| `-w, --write <file>` | Save the packets to a classic PCAP file |
| `-c, --count <number>` | Stop after N packets; 0 means unlimited |
| `-e, --ethernet` | Show source and destination MAC addresses after the timestamp |
| `-s, --summary` | Show totals and the top 10 flows instead of packets |
| `-h, --help` | Show help |
| `-V, --version` | Show version |

## Limitations

- BPF filters and JSON output are not implemented. The options `--filter` and `--json` are
  rejected with an explicit error.
- Users can redirect text output using `> file`.
- IPv6 and ARP are identified but their headers are not$ decoded.
- At most two VLAN tags are decoded. The summary does not separate flows by VLAN.
- Checksum validation and IP fragment reassembly are not supported.
- PCAPNG is not supported; captured PCAP frames are limited to 65,536 bytes.
- Only Ethernet and loopback interfaces are supported; interfaces without Ethernet headers (such as TUN devices) are rejected.
