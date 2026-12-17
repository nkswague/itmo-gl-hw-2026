#include "fps.h"

#include "gl_widget.h"

#include <QLabel>

void addFps(GLWidget& view)
{
    auto* label = new QLabel(QStringLiteral("FPS: 0"), &view);
    label->setStyleSheet("QLabel { color: white; }");
    label->setAttribute(Qt::WA_TransparentForMouseEvents);
    label->adjustSize();
    label->move(0, 0);
    label->raise();
    QObject::connect(&view, &GLWidget::fpsChanged, label, [label](double fps) {
        label->setText(QStringLiteral("FPS: %1").arg(fps, 0, 'f', 0));
        label->adjustSize();
    });
}
