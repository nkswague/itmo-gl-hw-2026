from pathlib import Path

from cuts import chip_corner, lift_lip
from fissure import cut_ring
from glb import write_glb
from utils import CELLS_PER_UNIT, PART_BOUNDS, build_geometry, make_ring


PARTS = {
    "head": ((-6, 13, -5), (6, 22, 9)),
    "left_arm": ((-25, -2, -3), (-14, 11, 10), (0, -3)),
    "left_forearm": ((-25, -16, -6), (-14, -2, 7), (3, 9)),
    "chest": ((-14, 1, -3), (14, 13, 9), (0, -3)),
    "waist": ((-10, -6, -5), (10, 1, 5)),
    "right_arm": ((14, -2, -3), (25, 11, 10), (0, -3)),
    "right_forearm": ((14, -16, -6), (25, -2, 7), (-3, 9)),
    "left_thigh": ((-10, -14, -4), (-1, -6, 4), (0, 4)),
    "left_shin": ((-10, -22, 0), (-1, -14, 8), (0, -3)),
    "right_thigh": ((1, -14, -4), (10, -6, 4), (0, 4)),
    "right_shin": ((1, -22, 0), (10, -14, 8), (0, -3)),
}


JOINT = (0.0, 0.0, 0.0, 1.0)
PROFILES = {
    "head": (
        (-0.2, 0.2, -0.1, 0.8),
        (-0.4, 0.4, -0.2, 0.8),
        (-0.4, 0.4, -0.2, 0.8),
        (-0.4, 0.4, -0.2, 0.8),
        (-0.4, 0.4, -0.2, 0.8),
        (0.7, -0.7, 1.3, 0.9),
        (0.9, -0.9, 1.6, 1.2),
        (0.9, -0.8, 1.5, 1.3),
        (0.4, -0.4, 0.7, 1.2)
    ),
    "left_arm": (
        JOINT,
        (0.35, 0.25, 0.05, 1.1),
        (1.60, -0.50, 0.90, 1.3),
        (2.20, -0.70, 1.30, 1.3),
        (2.40, -0.75, 1.35, 1.3),
        (2.35, -0.75, 1.35, 1.3),
        (2.15, -0.60, 1.20, 1.3),
        (1.85, -0.40, 0.95, 1.3),
        (0.90, 0.05, 0.35, 1.2)
    ),
    "right_arm": (
        JOINT,
        (0.15, 0.25, -0.15, 1.1),
        (0.85, -0.45, 0.85, 1.3),
        (1.05, -0.55, 1.00, 1.3),
        (0.95, -0.65, 1.05, 1.3),
        (0.85, -0.60, 1.00, 1.3),
        (0.65, -0.45, 0.85, 1.3),
        (0.35, -0.15, 0.55, 1.3),
        (-0.20, 0.15, -0.05, 1.1)
    ),
    "forearm": (
        (-0.4, 0.6, -0.4, 1.1),
        (0.1, 0.0, 0.2, 1.1),
        (0.1, 0.0, 0.2, 1.1),
        (0.1, 0.0, 0.2, 1.1),
        (0.1, 0.0, 0.2, 1.1),
        (-0.2, 0.2, -0.4, 1.0),
        (0.3, -0.2, 0.7, 1.2),
        (0.3, -0.2, 0.7, 1.2),
        (0.3, -0.2, 0.7, 1.2),
        (0.3, -0.2, 0.7, 1.2),
        (-0.2, 0.2, -0.4, 1.0),
        (0.0, 0.0, 0.1, 1.0),
        (0.0, 0.0, 0.1, 1.0),
        (0.0, 0.0, 0.1, 1.0),
        (0.0, 0.0, 0.1, 1.0),
        (0.0, 0.0, 0.1, 1.0),
        JOINT
    ),
    "chest": (
        (-0.8, 0.0, 0.1, 1.0),
        (-0.8, -0.1, 0.7, 1.1),
        (-0.7, 0.1, 0.1, 1.0),
        (-0.5, -0.2, 1.1, 1.2),
        (-0.3, -0.3, 1.2, 1.2),
        (0.0, 0.1, 0.2, 1.0),
        (0.0, -0.3, 1.7, 1.3),
        (0.1, -0.3, 1.9, 1.3),
        (0.0, 0.0, 1.0, 1.3)
    ),
    "waist": ((0.0, 0.0, 0.0, 0.8),) * 9,
    "thigh": (
        JOINT,
        (0.6, 0.0, 1.7, 1.2),
        (0.3, 0.1, 1.0, 1.1),
        (0.0, 0.1, 0.3, 1.0),
        (0.0, 0.0, 0.0, 0.9)
    ),
    "shin": (
        (0.0, 0.0, 0.0, 1.1),
        (0.2, 0.2, 0.1, 1.1),
        (0.3, 0.1, 0.7, 1.2),
        (0.6, 0.0, 1.6, 1.2),
        JOINT
    )
}


TILTS = {
    "head": (0.0, 0.0, 0.0, 0.0, 0.0, -0.30, -0.42, -0.42, -0.32),
    "left_arm": (0.0, 0.17, 0.37, 0.48, 0.55, 0.55, 0.60, 0.60, 0.50),
    "right_arm": (0.0, -0.08, -0.18, -0.28, -0.33, -0.36, -0.37, -0.40, -0.32),
    "left_forearm": (
        0.0, 0.06, 0.13, 0.20, 0.28, 0.33, 0.32, 0.24, 0.15,
        0.08, 0.0, -0.07, -0.15, -0.16, -0.12, -0.05, 0.0
    ),
    "right_forearm": (
        0.0, -0.06, -0.10, -0.14, -0.22, -0.24, -0.25, -0.24, -0.20,
        -0.17, -0.10, 0.0, 0.05, 0.08, 0.08, 0.05, 0.0
    ),
    "chest": (0.0, -0.31, -0.48, 0.12, 0.30, 0.43, -0.16, -0.29, 0.0),
    "left_thigh": (0.0, 0.27, 0.22, 0.10, 0.0),
    "right_shin": (0.0, -0.10, -0.25, -0.26, 0.0)
}

CHIPS = {
    "head": {6: (2, 0.55, 0.35), 7: (2, 1.35, 0.75), 8: (2, 1.25, 0.90)},
    "left_arm": {5: (1, 0.45, 0.60), 6: (1, 0.90, 1.50), 7: (1, 1.35, 2.05), 8: (1, 1.20, 1.90)},
    "left_forearm": {1: (1, 0.55, 0.40), 2: (1, 1.20, 0.95), 3: (1, 0.75, 0.45)},
    "right_shin": {1: (2, 0.30, 0.25), 2: (2, 0.65, 0.30), 3: (2, 1.15, 0.55)}
}

LIPS = {
    "chest": {2: (1.0, 0.0), 5: (0.0, 1.5)},
    "left_forearm": {5: (0.7, 0.0), 10: (0.0, 0.8)},
    "right_forearm": {5: (0.1, 0.7), 10: (0.7, 0.0)},
}


def sections():
    parts = {}

    for name, shape in PARTS.items():
        minimum, maximum, *offset = shape
        x_min, y_min, z_min = minimum
        x_max, y_max, z_max = maximum
        dx, dz = offset[0] if offset else (0, 0)
        source_minimum, source_maximum = PART_BOUNDS[name]
        source_y_min = source_minimum[1]
        source_y_max = source_maximum[1]
        profile = PROFILES.get(name) or PROFILES[name.rsplit("_", 1)[-1]]
        tilts = TILTS.get(name)
        chips = CHIPS.get(name, {})
        lips = LIPS.get(name, {})
        rings = []

        for row, source_y in enumerate(range(source_y_min, source_y_max + 1)):
            height_fraction = (source_y - source_y_min) / (source_y_max - source_y_min)
            y = y_min + (y_max - y_min) * height_fraction
            x_offset = dx * (1.0 - height_fraction)
            z_offset = dz * (1.0 - height_fraction)
            width, back, front, bevel = profile[row]
            left_extension = 0.0 if name == "right_arm" else width
            right_extension = 0.0 if name == "left_arm" else width
            left = x_min + x_offset - left_extension
            right = x_max + x_offset + right_extension
            rear = z_min + z_offset + back
            face = z_max + z_offset + front
            ring = make_ring(
                left,
                right,
                rear,
                face,
                y,
                bevel,
                bevel
            )
            if row in chips:
                chip_corner(ring, *chips[row])
            ring = cut_ring(ring, name, source_y, CELLS_PER_UNIT)
            if row in lips:
                ring = lift_lip(ring, left, right, rear, face, lips[row])

            tilt = tilts[row] if tilts else 0.0
            center = (left + right) / 2
            half_width = (right - left) / 2
            rings.append([
                (x / CELLS_PER_UNIT, (y + tilt * (x - center) / half_width) / CELLS_PER_UNIT, z / CELLS_PER_UNIT)
                for x, y, z in ring
            ])

        parts[name] = rings

    return parts


if __name__ == "__main__":
    positions, normals, indices = build_geometry(sections())
    write_glb(
        Path(__file__).with_name("giant.glb"),
        "Giant",
        positions,
        normals,
        indices
    )
