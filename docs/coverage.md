# LeafSDTools 116-beta recovery coverage

On 21 December 2026, an offline QY8602NC emulator running G218ENNI.120 recovered one erased 128 KiB block using a matching backup. A controlled interruption halfway through the OS pass left 130,596 bytes different from the original, all in that block. The update environment remained functional. After the retry, the entire 64 MiB virtual image matched the original and the emulator subsequently returned to the normal menu.

## What the match establishes

The comparison verified the final contents of all 67,108,864 bytes. The uninterrupted run and the recovered run showed the same allocation in the virtual disk overlay.

| Source of final image data | Blocks | Bytes |
| --- | ---: | ---: |
| OS overlay | 506 | 66,322,432 |
| Intact backing image | 6 | 786,432 |

The inherited 768 KiB included one of seven identified storage regions. Its 153,100 bytes were outside the OS allocation, so recovery of that region remains untested.

The retry reused the interrupted overlay. Neither the final allocation nor the whole-image match reveals which blocks the retry rewrote. No per-pass write trace was recorded, and the temporary overlays were discarded.

The emulator shut down cleanly during the interruption. The test did not cover sudden power loss, media faults, an unavailable update environment, separate SD content, peripheral firmware or physical hardware.

## Reproduce the accounting

The [synthetic map](../tests/synthetic-map.json) encodes the three observed spans without any disk content. From the repository root, run the following command.

```sh
python3 tools/coverage.py 67108864 < tests/synthetic-map.json
```

The tool reads JSON on standard input and reports byte counts. For each range, a true `present` flag and depth zero count towards the top layer. Positive depth counts towards backing layers. An absent extent counts separately as unallocated. This includes explicit zeroes in the layer that supplies them. The tool rejects missing flags, overlaps, gaps and incorrect total length.

The map describes which layer supplies each logical range at one moment. It cannot establish the previous bytes, physical allocation size or write history. Keep real maps private as they can include local filenames.

[Upstream documentation proposal](https://github.com/developerfromjokela/leafsdtools/pull/28)
