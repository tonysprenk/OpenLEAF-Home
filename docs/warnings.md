# Synthetic warning replay

This exercise starts with sector labels that a display observer might see. It does not read images, activate a camera, keep a vehicle awake or record anyone.

```sh
python3 tools/warning_replay.py
```

At five samples per second, the demo sees five clear observations, then a left warning followed by left and front together. Only left is present on consecutive ticks, so the first alert is at tick 6. Another incident requires 15 clear observations.

Pass a set of sector names to `WarningReplay.observe(tick, sectors)`. The valid names are `front`, `rear`, `left` and `right`. An empty set means a valid clear observation. Use `None` if the display or badge is unavailable. A missing tick or unavailable observation drops the baseline and requires five new clear observations before another warning can qualify.

A clear screen, a missing screen and a frozen screen can have very different meanings. This example relies on the caller for freshness. It cannot establish object identity, detect a frozen display or establish that a parked vehicle supplies any usable signal.
