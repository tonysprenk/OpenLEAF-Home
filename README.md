# OpenLEAF Home

An independent, offline dashboard and test kit for people studying the 2018 European Nissan LEAF head unit (Clarion QY8602NC, G218ENNI.120). Reproduce the Home and Energy views, test a touch across an app restart, and check how much of a virtual disk came from its backing image.

![Home with a simulated 168 km range, 72 percent charge and zero motor power](docs/home.svg)

## Run it locally

Use Linux or macOS with Make, a C++17 compiler and Python 3.9 or later. No downloads, vehicle connection or firmware files are needed to run the tests.

```sh
git clone https://github.com/tonysprenk/OpenLEAF-Home.git
cd OpenLEAF-Home
make test
```

Open `build/home.svg`, `build/energy.svg` and `build/missing.svg` in a browser. These are static snapshots. The [C++ demo](home/README.md) drives the interaction. The process test checks that a touch held across a restart cannot activate a button in the replacement process, and that the first new tap still works.

## What has been demonstrated

| Environment | Result | Remaining question |
| --- | --- | --- |
| Parked vehicle | An earlier SD preview showed Home, History and Trip check in update mode. The owner confirmed normal Nissan operation after exit. | Can the stock menu open Home during normal operation? |
| Factory interface in emulation | A 13-step charging station route matched on two emulator builds. | Camera takeover and return need separate verification. |
| Standalone Windows CE guest | A lab launcher opened and closed Home twice in one session. | The Nissan menu has yet to launch Home. |
| Linux guest | After a simulated touch was held across process loss, the replacement received the release, stayed on Home and accepted the next tap. | Does a different touchscreen driver deliver the same events? |

The public code is a portable demonstration with synthetic readings. It contains no installable head-unit image, vehicle controls, maps, camera recordings or Nissan software.

## Experiments and contributions

* [Manual launch and Linux input](docs/integration.md) covers the evidence for registration and the handover tests that still matter.
* [Factory navigation and input](docs/emulator.md) describes the route replay and selective input response in simulated Reverse.
* [Recovery coverage](docs/coverage.md) explains how a complete 64 MiB image match can coexist with 768 KiB inherited from the backing image.
* [Warning replay](docs/warnings.md) exercises the timing of a moving-object indicator on synthetic flags. It cannot provide surveillance.
* [Charge display comparison](https://github.com/fkorhone/simppeliTCU/issues/7#issuecomment-8246801952) explains why one reported percentage can correspond to several display readings.

## Contributing

Include the model, software revision, test environment, expected result and observed result. Use synthetic fixtures or a small table of non-identifying observations. Keep firmware, map data, serial numbers, vehicle identifiers, coordinates and private logs out of issues and pull requests.

[MIT licence](LICENSE) for the original code, documentation and artwork here. Independent of Nissan and Clarion.
