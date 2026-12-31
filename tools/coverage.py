"""Report top-layer coverage from qemu-img map JSON, without opening any disk."""

import json
import sys


def coverage(extents, size):
    """Count logical bytes by layer in one complete, ordered image map."""
    if type(size) is not int or size <= 0 or not isinstance(extents, list):
        raise ValueError("expected a positive image size and an array")
    cursor = top = backing = holes = 0
    for extent in extents:
        if not isinstance(extent, dict):
            raise ValueError("each extent must be an object")
        start, length, depth, present = (
            extent.get(k) for k in ("start", "length", "depth", "present")
        )
        if any(type(n) is not int for n in (start, length, depth)):
            raise ValueError("expected integer start, length and depth")
        if start != cursor or length <= 0 or depth < 0:
            raise ValueError("expected contiguous positive ranges in logical order")
        if type(present) is not bool:
            raise ValueError("missing or invalid present flag")
        if not present:
            holes += length
        elif depth == 0:
            top += length
        else:
            backing += length
        cursor += length
    if cursor != size:
        raise ValueError("map length does not match the expected size")
    return dict(top_layer=top, backing=backing, unallocated=holes, total=cursor)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit("usage: python3 tools/coverage.py EXPECTED_BYTES < map.json")
    try:
        print(json.dumps(coverage(json.load(sys.stdin), int(sys.argv[1]))))
    except ValueError as exc:
        sys.exit(str(exc))
