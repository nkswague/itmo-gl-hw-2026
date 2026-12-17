from math import hypot

from cuts import chip_corner, front_crack
from utils import CELLS_PER_UNIT, PART_BOUNDS, fill_profile, lerp


CRACK_PARTS = ("right_forearm", "right_arm")
FIRST_EDGE = 5
EDGE_STEPS = (12, 5, 5, 18)
HALF_WIDTH = 0.047
PATH = fill_profile({
    -16: (0.3, 0.0),
    -12: (0.3, 0.0),
    -9: (0.4, 1.0),
    -5: (0.6, 1.2),
    -2: (0.5, 1.1),
    1: (0.8, 1.2),
    3: (1.4, 1.4),
    5: (2.4, 1.2),
    7: (3.2, 0.8),
    8: (3.4, 0.0),
    16: (3.4, 0.0),
})


def edge_normal(start, end):
    dx = end[0] - start[0]
    dz = end[2] - start[2]
    length = hypot(dx, dz)
    return dz / length, -dx / length


def corner_normal(ring, index):
    before = edge_normal(ring[index - 1], ring[index])
    after = edge_normal(ring[index], ring[(index + 1) % len(ring)])
    x = before[0] + after[0]
    z = before[1] + after[1]
    length = hypot(x, z)
    return x / length, z / length


def cut_fissure(ring, phase, depth, half_width):
    edge_count = len(EDGE_STEPS)
    corners = ring[FIRST_EDGE:FIRST_EDGE + edge_count + 1]
    lengths = [hypot(b[0] - a[0], b[2] - a[2]) for a, b in zip(corners, corners[1:])]
    starts = [sum(lengths[:index]) for index in range(edge_count)]
    inward = [corner_normal(ring, FIRST_EDGE + index) for index in range(edge_count + 1)]

    phase = max(0.0, min(phase, edge_count))
    center_edge = min(int(phase), edge_count - 1)
    center = starts[center_edge] + (phase - center_edge) * lengths[center_edge]
    vertices = []

    for edge, subdivisions in enumerate(EDGE_STEPS):
        start, end = corners[edge:edge + 2]
        before, after = inward[edge:edge + 2]
        for sample in range(subdivisions):
            fraction = sample / subdivisions
            x, y, z = lerp(start, end, fraction)
            distance = abs(starts[edge] + fraction * lengths[edge] - center)
            amount = depth * max(0.0, 1.0 - distance / half_width)
            if edge != 0 or sample != 0:
                nx, nz = lerp(before, after, fraction)
                length = hypot(nx, nz)
                x += amount * nx / length
                z += amount * nz / length
            vertices.append((x, y, z))

    return [*ring[:FIRST_EDGE], *vertices, *ring[FIRST_EDGE + edge_count:]]


def cut_ring(ring, name, y, scale=1.0):
    if name not in CRACK_PARTS:
        row = y - PART_BOUNDS[name][0][1]
        return front_crack(ring, name, row, scale)

    if -6 < y < 8:
        width = 0.1 * (1.0 - abs(y - 1) / 7) * scale
        chip_corner(ring, 2, width, width)

    phase, depth = PATH[y]
    return cut_fissure(ring, phase, depth / CELLS_PER_UNIT * scale, HALF_WIDTH * scale)
