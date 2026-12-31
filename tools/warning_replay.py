"""An offline exercise using synthetic warning flags, one tick per 200 ms."""

SECTORS = frozenset({"front", "left", "right", "rear"})


class WarningReplay:
    """Missing ticks, missing badge or invalid sectors invalidate the baseline."""

    def __init__(self):
        self.last = None
        self.reset()

    def reset(self):
        self.previous = frozenset()
        self.quiet = 0
        self.required = 5
        self.armed = False

    def observe(self, tick, sectors):
        """Return confirmed sectors once per incident. None means unavailable."""
        if type(tick) is not int or tick < 0:
            self.reset()
            self.last = None
            raise ValueError("use nonnegative integer ticks")
        if self.last is not None and tick != self.last + 1:
            self.reset()
        self.last = tick
        if sectors is None:
            self.reset()
            return frozenset()
        if not isinstance(sectors, (set, frozenset)) or not sectors <= SECTORS:
            self.reset()
            raise ValueError("expected a set of known sectors or None")
        if not sectors:
            self.previous = frozenset()
            self.quiet += 1
            if self.quiet >= self.required:
                self.armed = True
            return frozenset()
        self.quiet = 0
        if not self.armed:
            return frozenset()
        confirmed = self.previous.intersection(sectors)
        self.previous = frozenset(sectors)
        if confirmed:
            self.previous = frozenset()
            self.armed = False
            self.required = 15
        return confirmed


if __name__ == "__main__":
    replay = WarningReplay()
    observations = [set()] * 5 + [{"left"}, {"left", "front"}, {"front"}]
    for tick, sectors in enumerate(observations):
        confirmed = replay.observe(tick, sectors)
        if confirmed:
            print("Synthetic alert at tick", tick, sorted(confirmed))
