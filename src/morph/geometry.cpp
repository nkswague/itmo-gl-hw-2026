#include "geometry.h"

#include <vector>

namespace {

void uploadAttribute(
    QOpenGLShaderProgram& program,
    QOpenGLBuffer& buffer,
    const std::vector<Mesh::Vec3>& data,
    int attr
) {
    constexpr auto stride = sizeof(Mesh::Vec3);
    buffer.create();
    buffer.bind();
    buffer.setUsagePattern(QOpenGLBuffer::StaticDraw);
    buffer.allocate(data.data(), static_cast<int>(data.size() * stride));
    program.enableAttributeArray(attr);
    program.setAttributeBuffer(attr, GL_FLOAT, 0, 3, static_cast<int>(stride));
    buffer.release();
}

}

void Geometry::init(const Morph& mesh, QOpenGLShaderProgram& program)
{
    initializeOpenGLFunctions();

    indexCount_ = static_cast<GLsizei>(mesh.base.indices.size());

    vao_.create();
    QOpenGLVertexArrayObject::Binder bindVao(&vao_);

    uploadAttribute(program, points_, mesh.base.points, 0);
    uploadAttribute(program, targetPoints_, mesh.target.points, 1);
    uploadAttribute(program, normals_, mesh.base.normals, 2);
    uploadAttribute(program, targetNormals_, mesh.target.normals, 3);

    ibo_.create();
    ibo_.bind();
    ibo_.setUsagePattern(QOpenGLBuffer::StaticDraw);
    ibo_.allocate(
        mesh.base.indices.data(),
        static_cast<int>(mesh.base.indices.size() * sizeof(Mesh::Index))
    );
}

void Geometry::draw()
{
    QOpenGLVertexArrayObject::Binder bindVao(&vao_);
    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_SHORT, nullptr);
}

void Geometry::destroy()
{
    vao_.destroy();
    ibo_.destroy();
    targetNormals_.destroy();
    normals_.destroy();
    targetPoints_.destroy();
    points_.destroy();
}
