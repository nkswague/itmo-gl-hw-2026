#include "glb.h"

#include <QtCore/QDebug>
#include <QtCore/QFile>
#include <QtCore/QtEndian>
#include <tiny_gltf.h>

namespace {

struct AccessorData
{
    const unsigned char* bytes;
    std::size_t count;
    std::size_t stride;
};

AccessorData accessorData(const tinygltf::Model& model, int index)
{
    const auto& accessor = model.accessors[index];
    const auto& view = model.bufferViews[accessor.bufferView];
    const auto& buffer = model.buffers[view.buffer].data;

    return {
        buffer.data() + view.byteOffset + accessor.byteOffset,
        accessor.count,
        static_cast<std::size_t>(accessor.ByteStride(view))
    };
}

float readFloat(const unsigned char* bytes)
{
    const auto bits = qFromLittleEndian<quint32>(bytes);
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

std::vector<Mesh::Vec3> readVectors(const AccessorData& data)
{
    constexpr auto componentSize = sizeof(float);
    std::vector<Mesh::Vec3> vectors;
    vectors.reserve(data.count);

    for (std::size_t i = 0; i < data.count; ++i) {
        const auto* element = data.bytes + i * data.stride;
        vectors.push_back({
            readFloat(element),
            readFloat(element + componentSize),
            readFloat(element + 2 * componentSize)
        });
    }

    return vectors;
}

std::vector<Mesh::Index> readIndices(const AccessorData& data)
{
    std::vector<Mesh::Index> indices;
    indices.reserve(data.count);

    for (std::size_t i = 0; i < data.count; ++i) {
        indices.push_back(qFromLittleEndian<Mesh::Index>(data.bytes + i * data.stride));
    }

    return indices;
}

Mesh readPrimitive(const tinygltf::Model& model, const tinygltf::Primitive& primitive)
{
    const auto pointData = accessorData(model, primitive.attributes.at("POSITION"));
    const auto normalData = accessorData(model, primitive.attributes.at("NORMAL"));
    const auto indexData = accessorData(model, primitive.indices);

    return {
        readVectors(pointData),
        readVectors(normalData),
        readIndices(indexData)
    };
}

}

std::optional<Mesh> loadGlb(const QString& path)
{
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning().noquote() << QStringLiteral("Не удалось открыть GLB:")
                             << path << file.errorString();
        return std::nullopt;
    }

    const QByteArray bytes = file.readAll();

    tinygltf::TinyGLTF parser;
    tinygltf::Model model;
    std::string error;

    const bool loaded = parser.LoadBinaryFromMemory(
        &model,
        &error,
        nullptr,
        reinterpret_cast<const unsigned char*>(bytes.constData()),
        static_cast<unsigned int>(bytes.size())
    );

    if (!loaded) {
        qWarning().noquote() << QStringLiteral("Не удалось разобрать GLB:")
                             << QString::fromStdString(error);
        return std::nullopt;
    }

    auto mesh = readPrimitive(model, model.meshes.front().primitives.front());

    qInfo().noquote() << QStringLiteral("Модель загружена:") << path
                      << QStringLiteral("вершин:") << mesh.points.size()
                      << QStringLiteral("индексов:") << mesh.indices.size();

    return mesh;
}
