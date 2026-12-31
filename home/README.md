# Home and Energy

This C++17 demo distils the Home navigation and drawing experiments into two 800 × 480 views. The artwork is original and the numbers are synthetic. The demo models a UI restart in memory. A separate POSIX test repeats the interaction across two child processes.

## Run on Linux or macOS

From this directory, build and run the demo and tests.

```sh
c++ -std=c++17 -Wall -Wextra -pedantic home.cpp demo.cpp -o demo
./demo
c++ -std=c++17 -Wall -Wextra -pedantic home.cpp test.cpp -o test-home
./test-home
```

The demo writes or replaces three static SVGs in the current directory. Open them in a browser to compare Home at zero motor power (`home.svg`), Energy during regeneration (`energy.svg`) and Energy without readings (`missing.svg`). The power bar spans −30 to 90 kW. The numeric label preserves values outside that scale.

## How the restart tests work

The same `Supervisor` receives ordered single-touch events before and after it replaces the view. The demo presses Energy, restarts the view and delivers the old release. Home must stay visible. The very next press and release must open Energy. Either failure exits with a nonzero status.

The [process test](restart.cpp) starts one child to acknowledge the press, waits for it to exit and starts a second child to receive the release. A local socket carries a reply for every event. The test fails if the release disappears, changes the page or leaves the next tap unusable. It checks the return to Home too. Run it from the repository root with `make test`.

The test uses a controlled exit and synthetic events. It does not open an input device, exercise kernel contact tracking or start a guest.

To supply events yourself, include `home.hpp` and link `home.cpp`. Send coordinates in display pixels from the top left to `Supervisor::input`. The function returns true when the page changes. Moving outside the button cancels the gesture. Call `svg(ui.page(), readings)` to draw the current page. Leave any missing field in `Readings` empty to display “Unavailable”.
