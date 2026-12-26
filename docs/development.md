# Tests and fuzzing

Build the program first, as described in [building.md](building.md#build).

## Tests

Tests use Catch2 and synthetic packet data. No network access or root privileges
are required to run them.

```sh
ctest --test-dir build --output-on-failure
```

Run parser or decoder tests separately:

```sh
./build/tests/packetlens_tests '[cli]'
./build/tests/packetlens_tests '[decoder]'
```

GitHub Actions builds and runs the tests on Ubuntu with AddressSanitizer and
UndefinedBehaviorSanitizer.

## Fuzzing

A fuzzer runs the decoder and the PCAP reader with millions of changed inputs and looks
for crashes, memory errors and broken rules. It needs Clang with libFuzzer.

```sh
cmake -S . -B cmake-build-fuzz -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    -DCMAKE_CXX_COMPILER=clang++ -DPACKETLENS_FUZZ=ON -DBUILD_TESTING=OFF
cmake --build cmake-build-fuzz --parallel
```

Run each target for one minute:

```sh
cd cmake-build-fuzz/fuzz
./decoder_fuzz -max_total_time=60 -timeout=10 decoder_corpus
./pcap_source_fuzz -max_total_time=60 -timeout=10 pcap_source_corpus ../../tests/fixtures
```

Without `-max_total_time` a target runs until it finds a crash or you press Ctrl+C.
The starting inputs come from `tests/fixtures`: the build writes each packet to
`decoder_corpus`. The fuzzer saves new inputs only in the first directory.

A crash stops the target and saves the input as `crash-<hash>` in the current directory.
A hang is saved as `timeout-<hash>`, and too much memory use as `oom-<hash>`.
To repeat the crash, give that file to the same target:

```sh
./decoder_fuzz -timeout=10 crash-<hash>
```

GitHub Actions also runs each target for one minute. If one fails, download the input from
the `fuzz-failures` artifact of that run. The file name starts with `decoder-` or `pcap-`, its target.
