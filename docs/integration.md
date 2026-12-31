# Launch and input evidence

## Windows CE and the manual Home entry

The target is a user-selected Home entry in an ordinary Nissan session with existing services retained. A launcher needs to show Home, deliver a touch to it, return to Nissan, accept the first Nissan input and reopen Home in the same session.

Our review catalogued 65 stock shortcut actions. The observed editor changed the displayed Quick Stop target while retaining its action ID. A separate factory test looked up five known controls and none of eleven registered comparison classes absent from the active skins. That test did not add Home itself. These observations limit what registration alone can establish. They leave open other ways the factory UI might select a destination.

In a standalone Windows CE guest, two clients obtained the Home component. A separate lab launcher ran the application twice during one guest session. Each run produced 69 paints, three fresh touch releases, the expected Home → Energy → Home sequence and a zero exit status. The lab launcher initiated both runs.

The parked SD preview used a different operating mode. It showed simulated and recorded values. Neither experiment demonstrates a normal-session Nissan launch, service retention or camera priority.

## Linux restart test

One G218 Linux guest run used a simulated touch controller and a supervisor that could replace its UI child. The first child received a press on Energy. After that child was lost, its replacement received the release without a new press. Home stayed visible through the next status report. The next fresh tap opened Energy exactly once. Five captures matched at both the framebuffer and emulator display, for ten comparisons.

For a repeat on a different input stack, check all five conditions.

1. Observe the first press in the original process before its exit.
2. Record the initial contact state after the new reader opens.
3. Confirm whether the release actually arrives. A dropped release and an ignored release are different outcomes.
4. Verify that Home stays visible and the activation count remains zero.
5. Require exactly one activation from the next full tap, then check the return to Home.

The portable [process test](../home/restart.cpp) reproduces the application-level sequence with a socket and controlled exit. It leaves kernel input state and video output untested.

The [Linux board comparison](https://github.com/alexpalyan/leaf-hu-linux/pull/3#issuecomment-8246886936) covers the framebuffer layout and GPIO resource use. A [separate build question](https://github.com/Lloir/Leaf_QY8X_Linux/issues/2) tracks the distinction between the slim configuration and the touchscreen demo.
