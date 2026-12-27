# JSON summary report design

This document defines the JSON output format for `packetlens --summary --json` (see
[ROADMAP.md](../../ROADMAP.md#step-3-reports-04)).

## Goals

- Expose the same numbers as the text summary in a single, valid JSON object on `stdout`.
- Distinguish unknown values from `0` using `null`.
- Allow future additions (IPv6, GTP-U tunnels, SCTP) without breaking existing scripts.

## Fields

Every top-level field is always present unless noted as optional.

### Top-level

| Field | Type | Unit | When `null` or missing |
| --- | --- | --- | --- |
| `schema_version` | integer | — | Never `null`; always `1` for this schema |
| `totals` | object | — | Never `null` |
| `protocols` | object | packets | Never `null`; keys map protocol names to counts |
| `decode_results` | object | packets | Never `null`; keys map decode statuses to counts |
| `flows` | object | — | Never `null` |
| `error` | string \| `null` | — | `null` (or omitted) when capture finished without error; set to the error message if capture stopped early |

### `totals`

| Field | Type | Unit | When `null` |
| --- | --- | --- | --- |
| `packets` | integer | packets | Never `null` |
| `original_bytes` | integer | bytes | Never `null` |
| `captured_bytes` | integer | bytes | Never `null` |
| `dropped_packets` | integer \| `null` | packets | `null` when unknown (e.g. `--read` on a PCAP file) |
| `duration_seconds` | number \| `null` | seconds | `null` when `packets == 0` |
| `packet_rate_pps` | number \| `null` | packets/s | `null` when `packets == 0` or `duration_seconds == 0` |
| `bit_rate_bps` | number \| `null` | bits/s | `null` when `packets == 0` or `duration_seconds == 0` |

### `protocols`

Maps stable snake_case protocol group names to non-negative integer packet counts:

| Key | Type | Unit | When missing |
| --- | --- | --- | --- |
| `tcp` | integer | packets | Never missing; `0` if none |
| `udp` | integer | packets | Never missing; `0` if none |
| `icmp` | integer | packets | Never missing; `0` if none |
| `other_ipv4` | integer | packets | Never missing; `0` if none |
| `arp` | integer | packets | Never missing; `0` if none |
| `ipv6` | integer | packets | Never missing; `0` if none |
| `other` | integer | packets | Never missing; `0` if none |

### `decode_results`

Maps stable snake_case decode status names to non-negative integer packet counts:

| Key | Type | Unit | When missing |
| --- | --- | --- | --- |
| `complete` | integer | packets | Never missing; `0` if none |
| `truncated` | integer | packets | Never missing; `0` if none |
| `malformed` | integer | packets | Never missing; `0` if none |
| `unsupported` | integer | packets | Never missing; `0` if none |
| `later_fragment` | integer | packets | Never missing; `0` if none |

### `flows`

Only the top flows (at most `limit`, sorted by `original_bytes` descending, then flow key) are
listed.

| Field | Type | Unit | When `null` |
| --- | --- | --- | --- |
| `limit` | integer | flows | Never `null`; currently `10` |
| `total_tracked` | integer | flows | Never `null`; distinct flows currently in the flow table |
| `table_truncated` | boolean | — | Never `null`; `true` if the flow table hit its memory cap and omitted new flows |
| `top` | array of objects | — | Never `null`; empty array `[]` when no TCP/UDP flows were observed |

Each element of `flows.top` has:

| Field | Type | Unit | When `null` or missing |
| --- | --- | --- | --- |
| `protocol` | string | — | Never `null`; `"TCP"` or `"UDP"` |
| `source_ip` | string | — | Never `null`; IPv4 (or future IPv6) address string |
| `source_port` | integer | port | Never `null` |
| `destination_ip` | string | — | Never `null`; IPv4 (or future IPv6) address string |
| `destination_port` | integer | port | Never `null` |
| `packets` | integer | packets | Never `null` |
| `original_bytes` | integer | bytes | Never `null` |

## Example

```json
{
  "schema_version": 1,
  "totals": {
    "packets": 3,
    "original_bytes": 180,
    "captured_bytes": 180,
    "dropped_packets": null,
    "duration_seconds": 0.2,
    "packet_rate_pps": 15.0,
    "bit_rate_bps": 7200.0
  },
  "protocols": {
    "tcp": 0,
    "udp": 3,
    "icmp": 0,
    "other_ipv4": 0,
    "arp": 0,
    "ipv6": 0,
    "other": 0
  },
  "decode_results": {
    "complete": 3,
    "truncated": 0,
    "malformed": 0,
    "unsupported": 0,
    "later_fragment": 0
  },
  "flows": {
    "limit": 10,
    "total_tracked": 3,
    "table_truncated": false,
    "top": [
      {
        "protocol": "UDP",
        "source_ip": "192.0.2.1",
        "source_port": 40000,
        "destination_ip": "198.51.100.2",
        "destination_port": 9000,
        "packets": 1,
        "original_bytes": 60
      },
      {
        "protocol": "UDP",
        "source_ip": "192.0.2.1",
        "source_port": 40001,
        "destination_ip": "198.51.100.2",
        "destination_port": 9000,
        "packets": 1,
        "original_bytes": 60
      },
      {
        "protocol": "UDP",
        "source_ip": "192.0.2.1",
        "source_port": 40002,
        "destination_ip": "198.51.100.2",
        "destination_port": 9000,
        "packets": 1,
        "original_bytes": 60
      }
    ]
  },
  "error": null
}
```

## Versioning rules

Scripts must check `schema_version` and ignore unknown fields.

### Allowed without bumping `schema_version`

- Adding new optional top-level fields (for example, `tunnels` for GTP-U TEIDs).
- Adding new keys to `protocols` (for example, `sctp` or `gtpu`) or `decode_results`.
- Adding new optional fields to objects in `flows.top` (for example, `teid` or `vlan_id`).
- Storing IPv6 addresses in `source_ip` and `destination_ip`.

### Requires bumping `schema_version`

- Removing or renaming any existing field or key.
- Changing a field's JSON type or unit (for example, `original_bytes` to kilobytes).
- Changing the meaning of `null` (for example, using `0` for unknown `dropped_packets`).
- Changing the structure of `totals`, `protocols`, `decode_results`, or `flows`.
