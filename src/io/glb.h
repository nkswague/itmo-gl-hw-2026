#pragma once

#include "mesh/mesh.h"
#include <QtCore/QString>
#include <optional>

std::optional<Mesh> loadGlb(const QString& path);
