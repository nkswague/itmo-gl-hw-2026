import math


CELLS_PER_UNIT = 32

PART_BOUNDS = {
    "head": ((-16, 8, -16), (16, 16, 16)),
    "left_arm": ((-16, 0, -16), (-8, 8, 16)),
    "left_forearm": ((-16, -16, -16), (-8, 0, 16)),
    "chest": ((-8, 0, -16), (8, 8, 16)),
    "waist": ((-8, -8, -16), (8, 0, 16)),
    "right_arm": ((8, 0, -16), (16, 8, 16)),
    "right_forearm": ((8, -16, -16), (16, 0, 16)),
    "left_thigh": ((-8, -12, -16), (0, -8, 16)),
    "left_shin": ((-8, -16, -16), (0, -12, 16)),
    "right_thigh": ((0, -12, -16), (8, -8, 16)),
    "right_shin": ((0, -16, -16), (8, -12, 16)),
}


def lerp(start, end, fraction):
    return tuple(a + (b - a) * fraction for a, b in zip(start, end))


def fill_profile(keyframes):
    levels = tuple(keyframes)
    profile = keyframes.copy()
    for lower, upper in zip(levels, levels[1:]):
        for y in range(lower + 1, upper):
            fraction = (y - lower) / (upper - lower)
            profile[y] = lerp(keyframes[lower], keyframes[upper], fraction)
    return profile


def make_ring(
    x_min, x_max, z_min, z_max, y, x_margin, z_margin,
    cuts=(1.0, 1.0, 1.0, 1.0)
):
    corners = (
        ((x_min, z_min), (x_min + x_margin, z_min), (x_min, z_min + z_margin)),
        ((x_min, z_max), (x_min, z_max - z_margin), (x_min + x_margin, z_max)),
        ((x_max, z_max), (x_max - x_margin, z_max), (x_max, z_max - z_margin)),
        ((x_max, z_min), (x_max, z_min + z_margin), (x_max - x_margin, z_min)),
    )
    ring = []

    for (corner, before, after), cut in zip(corners, cuts):
        x, z = (
            coordinate + ((left + right) / 2 - coordinate) * cut
            for coordinate, left, right in zip(corner, before, after)
        )
        ring.extend(((before[0], y, before[1]), (x, y, z), (after[0], y, after[1])))

    return ring


def face_normal(a, b, c):
    ux, uy, uz = (end - start for start, end in zip(a, b))
    vx, vy, vz = (end - start for start, end in zip(a, c))
    normal = (
        uy * vz - uz * vy,
        uz * vx - ux * vz,
        ux * vy - uy * vx,
    )
    length = math.hypot(*normal)
    return tuple(value / length for value in normal)


def append_face(positions, normals, indices, vertices, triangles=((0, 1, 2),)):
    normal = face_normal(*(vertices[index] for index in triangles[0]))
    first = len(positions)
    positions.extend(vertices)
    normals.extend([normal] * len(vertices))
    indices.extend(first + index for triangle in triangles for index in triangle)


def append_cap(positions, normals, indices, ring, top):
    size = len(ring)
    center = tuple(sum(axis) / size for axis in zip(*ring))
    triangles = []
    for index in range(size):
        current = index + 1
        following = (index + 1) % size + 1
        triangles.append((0, current, following) if top else (0, following, current))

    append_face(positions, normals, indices, [center, *ring], triangles)


def build_geometry(sections):
    positions = []
    normals = []
    indices = []

    for name in PART_BOUNDS:
        rings = sections[name]
        append_cap(positions, normals, indices, rings[0], top=False)
        append_cap(positions, normals, indices, rings[-1], top=True)
        for lower, upper in zip(rings, rings[1:]):
            for index in range(len(lower)):
                following = (index + 1) % len(lower)
                for triangle in (
                    (lower[index], lower[following], upper[following]),
                    (lower[index], upper[following], upper[index]),
                ):
                    append_face(positions, normals, indices, triangle)

    return positions, normals, indices
