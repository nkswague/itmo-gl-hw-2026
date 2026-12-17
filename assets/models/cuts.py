import math

from utils import CELLS_PER_UNIT, lerp


CRACKS = {
    "chest": (
        (0.72, 0.050, 0.00),
        (0.67, 0.060, 0.70),
        (0.58, 0.073, 1.65),
        (0.60, 0.072, 2.25),
        (0.49, 0.077, 2.35),
        (0.48, 0.073, 1.95),
        (0.37, 0.065, 2.00),
        (0.35, 0.061, 1.15),
        (0.29, 0.052, 0.00)
    ),
    "left_forearm": (
        (0.50, 0.070, 0.00),
        (0.44, 0.085, 0.00),
        (0.43, 0.096, 0.45),
        (0.48, 0.104, 0.85),
        (0.58, 0.112, 1.30),
        (0.57, 0.111, 1.75),
        (0.65, 0.114, 1.60),
        (0.72, 0.108, 1.25),
        (0.70, 0.100, 0.70),
        (0.75, 0.087, 0.25),
        (0.73, 0.079, 0.00),
        (0.69, 0.068, 0.00),
        (0.62, 0.065, 0.00),
        (0.56, 0.065, 0.00),
        (0.52, 0.068, 0.00),
        (0.50, 0.070, 0.00),
        (0.50, 0.070, 0.00)
    )
}


def chip_corner(ring, corner, before_width, after_width):
    first = corner * 3
    before, _, after = ring[first:first + 3]
    previous_edge = ring[(first - 1) % len(ring)]
    next_edge = ring[(first + 3) % len(ring)]
    before = lerp(before, previous_edge, before_width / math.dist(before, previous_edge))
    after = lerp(after, next_edge, after_width / math.dist(after, next_edge))
    ring[first:first + 3] = (before, lerp(before, after, 0.5), after)


def front_crack(ring, name, row, scale=1.0):
    profile = CRACKS.get(name)
    center, half_width, depth = profile[row] if profile else (0.5, 0.07, 0.0)
    depth = depth / CELLS_PER_UNIT * scale
    edge_start = ring[5]
    edge_end = ring[6]
    groove = []

    for offset, recession in ((-1.0, 0.0), (-0.5, 0.3), (0.0, 1.0), (0.4, 0.4), (1.0, 0.0)):
        x, y, z = lerp(edge_start, edge_end, center + offset * half_width)
        groove.append((x, y, z - depth * recession))

    return ring[:6] + groove + ring[6:]


def lift_lip(ring, left, right, back, front, offsets):
    left_offset, right_offset = offsets
    result = []
    for x, y, z in ring:
        across = (x - left) / (right - left)
        toward_front = max(0.0, (2.0 * z - back - front) / (front - back))
        lift = left_offset * (1.0 - across) ** 2 + right_offset * across ** 2
        result.append((x, y, z + lift * toward_front))

    return result
