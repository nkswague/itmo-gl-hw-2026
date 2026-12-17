import json
import struct


def chunk(tag, data, pad_byte):
    data += pad_byte * (-len(data) % 4)
    return struct.pack("<I4s", len(data), tag) + data


def write_glb(path, mesh_name, positions, normals, indices):
    position_bytes = b"".join(struct.pack("<3f", *position) for position in positions)
    normal_bytes = b"".join(struct.pack("<3f", *normal) for normal in normals)
    index_bytes = struct.pack(f"<{len(indices)}H", *indices)

    binary = position_bytes + normal_bytes + index_bytes

    model = {
        "asset": {"version": "2.0"},
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": [{"mesh": 0}],
        "meshes": [
            {
                "name": mesh_name,
                "primitives": [
                    {
                        "attributes": {
                            "POSITION": 0,
                            "NORMAL": 1
                        },
                        "indices": 2,
                        "mode": 4
                    },
                ]
            }
        ],
        "buffers": [{"byteLength": len(binary)}],
        "bufferViews": [
            {
                "buffer": 0,
                "byteOffset": 0,
                "byteLength": len(position_bytes),
                "target": 34962
            },
            {
                "buffer": 0,
                "byteOffset": len(position_bytes),
                "byteLength": len(normal_bytes),
                "target": 34962
            },
            {
                "buffer": 0,
                "byteOffset": len(position_bytes) + len(normal_bytes),
                "byteLength": len(index_bytes),
                "target": 34963
            },
        ],
        "accessors": [
            {
                "bufferView": 0,
                "componentType": 5126,
                "count": len(positions),
                "type": "VEC3",
                "min": [min(axis) for axis in zip(*positions)],
                "max": [max(axis) for axis in zip(*positions)]
            },
            {
                "bufferView": 1,
                "componentType": 5126,
                "count": len(normals),
                "type": "VEC3"
            },
            {
                "bufferView": 2,
                "componentType": 5123,
                "count": len(indices),
                "type": "SCALAR",
                "min": [min(indices)],
                "max": [max(indices)]
            },
        ],
    }

    description = json.dumps(model, separators=(",", ":")).encode("utf-8")
    chunks = chunk(b"JSON", description, b" ") + chunk(b"BIN\x00", binary, b"\x00")
    header = struct.pack("<4sII", b"glTF", 2, 12 + len(chunks))
    path.write_bytes(header + chunks)
