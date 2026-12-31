# QY8602NC with G218ENNI.120 in Leaf HU Emulator

The factory Nissan interface reached MENU and completed an offline charging-station route on macOS with Apple silicon. All runs used a stationary virtual car with networking and telematics off. These checks cover the factory interface only.

## Charging-station route

All 13 transitions matched between development build `0ca3cc6980ed6aeb982acc0427bb289bc78b5509` and v0.3.0 (`3a647ce2d33721727c58b5ff5742001622c534eb`). The replay compared selected screen regions and, where recorded, menu actions and screen unlocks.

Start on the centre MENU page in simulated Park with no route active. Use a position with a nearby station in the offline map. Wait for each screen to settle.

1. Tap the charging-station tile. The search options appear.
2. Choose **Near Current Location**. A list of stations appears.
3. Select the first station. A destination prompt appears.
4. Choose **Yes**. The route preview appears.
5. Tap **Start**. The map opens.
6. Press **MENU**. The centre page opens.
7. Press **MAP**. The map returns.
8. Press **MENU**. The centre page returns.
9. Tap the right arrow. **Cancel Route** is available.
10. Tap **Cancel Route**. A confirmation prompt appears.
11. Choose **Yes**. The map returns.
12. Press **MENU**. The right page opens with **Cancel Route** disabled.
13. Tap the on-screen **MENU** control. The centre page returns.

The checks exclude full map rendering, route accuracy, live station availability, voice prompts and guidance in motion.

## Simulated reverse

These tests used development build `7cb3050c6f6539417cd98d5ece14748f901cadab`. Reverse was not retested on v0.3.0 in this comparison.

On each of two cold starts, repeat **Park → Reverse → Park** on both MENU and Energy Usage, holding each state for six seconds. The guest registered reverse entry and exit. The page below the header stayed visible in all 204 samples, including 68 in Reverse.

In two separate input trials, open Energy from MENU and return using panel **BACK**. Repeat with the on-screen back arrow, then press **AUDIO**. Energy and both back controls worked in both gears. The emulator recorded every AUDIO press and release. Bluetooth Audio opened in all four Park phases and in none of the three Reverse phases. This suggests selective input filtering. It says nothing about sound output.

The owner separately observed a working factory camera view on the physical unit. The emulator used a stub video decoder. Sampling could miss brief changes, header indications or a separate video layer. These tests establish neither camera takeover nor restoration of the previous screen on hardware.

The [emulator compatibility submission](https://github.com/alexpalyan/leaf-hu-emulator/pull/94) covers the model and firmware. The [OSM2Leaf submission](https://github.com/drrcastro/OSM2Leaf/pull/1) gives the route check separately from verification of generated maps.
