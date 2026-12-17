from pathlib import Path

from cuts import lift_lip
from fissure import cut_ring
from glb import write_glb
from utils import CELLS_PER_UNIT, PART_BOUNDS, build_geometry, fill_profile, make_ring


STONE_PROFILE = {
    -16: (-0.44, 0.45, -0.40, 0.43),
    -14: (-0.52, 0.51, -0.47, 0.51),
    -7: (-0.56, 0.55, -0.50, 0.54),
    -6: (-0.52, 0.48, -0.44, 0.47),
    -5: (-0.50, 0.49, -0.46, 0.48),
    -3: (-0.55, 0.54, -0.49, 0.53),
    3: (-0.55, 0.55, -0.50, 0.54),
    4: (-0.51, 0.49, -0.44, 0.48),
    5: (-0.50, 0.49, -0.45, 0.49),
    7: (-0.54, 0.53, -0.49, 0.52),
    10: (-0.52, 0.50, -0.49, 0.51),
    16: (-0.42, 0.25, -0.37, 0.30),
}

HEIGHT_PROFILE = {
    -16: (0.0, 0.0),
    -12: (0.1, 0.0),
    -8: (0.2, 0.0),
    -6: (0.2, 0.3),
    -3: (0.2, 0.0),
    0: (0.2, 0.0),
    4: (0.2, -0.3),
    8: (0.2, 0.0),
    16: (0.1, 0.0),
}

LIPS = {
    -6: (1.7, 0.1),
    -5: (1.0, 0.0),
    4: (0.1, 1.3),
    5: (0.0, 0.8),
}


def slope_ring(ring, slope, chip):
    ridge_width = 6 / CELLS_PER_UNIT
    vertices = []
    for x, y, z in ring:
        ridge = max(0.0, 1.0 - abs(x - ridge_width) / ridge_width)
        front = max(0.0, z * 2.0)
        vertices.append((x, y + slope * (x + 0.3 * z) + chip * ridge * front / CELLS_PER_UNIT, z))
    return vertices


def sections():
    profile = fill_profile(STONE_PROFILE)
    heights = fill_profile(HEIGHT_PROFILE)
    half_size = CELLS_PER_UNIT // 2
    parts = {}
    for name, ((x_min, y_min, _), (x_max, y_max, _)) in PART_BOUNDS.items():
        exterior_left = x_min == -half_size
        exterior_right = x_max == half_size
        left_cuts = (0.7, 0.7) if exterior_left else (0.0, 0.0)
        right_cuts = (1.0, 0.8) if exterior_right else (0.0, 0.0)
        rings = []

        for y in range(y_min, y_max + 1):
            left, right, back, front = profile[y]
            ring = make_ring(
                left if exterior_left else x_min / CELLS_PER_UNIT,
                right if exterior_right else x_max / CELLS_PER_UNIT,
                back,
                front,
                0.9 * y / CELLS_PER_UNIT,
                0.075,
                0.1,
                cuts=left_cuts + right_cuts
            )
            ring = cut_ring(ring, name, y)
            if y in LIPS:
                lip_offsets = tuple(value / CELLS_PER_UNIT for value in LIPS[y])
                ring = lift_lip(ring, left, right, back, front, lip_offsets)
            rings.append(slope_ring(ring, *heights[y]))

        parts[name] = rings

    return parts


if __name__ == "__main__":
    positions, normals, indices = build_geometry(sections())
    write_glb(
        Path(__file__).with_name("stone.glb"),
        "Stone",
        positions,
        normals,
        indices
    )
