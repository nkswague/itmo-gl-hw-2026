#include "io/glb.h"
#include "ui/window.h"

#include <QApplication>
#include <QSurfaceFormat>

#include <cstdlib>
#include <utility>

int main(int argc, char *argv[])
{
    QApplication::setAttribute(Qt::AA_UseDesktopOpenGL);
    QApplication app(argc, argv);

    auto stone = loadGlb(QStringLiteral(":/models/stone.glb"));
    auto giant = loadGlb(QStringLiteral(":/models/giant.glb"));

    if (!stone || !giant) {
        return EXIT_FAILURE;
    }

    QSurfaceFormat format;
    format.setSamples(16);
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    QSurfaceFormat::setDefaultFormat(format);

    Window window(Morph{
        std::move(*stone),
        std::move(*giant)
    });

    window.resize(640, 480);
    window.show();

    return app.exec();
}
