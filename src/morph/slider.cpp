#include "slider.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QObject>
#include <QSlider>

QSlider* addMorphSlider(QHBoxLayout& layout, QWidget* parent)
{
    auto* label = new QLabel(QStringLiteral("Морфинг: 0 %"), parent);
    label->setStyleSheet("QLabel { color: white; }");

    auto* slider = new QSlider(Qt::Horizontal, parent);
    slider->setRange(0, 100);
    slider->setAccessibleName(QStringLiteral("Вес морфинга"));
    QObject::connect(slider, &QSlider::valueChanged, label, [label](int percent) {
        label->setText(QStringLiteral("Морфинг: %1 %").arg(percent));
    });

    layout.addWidget(label);
    layout.addWidget(slider, 1);
    return slider;
}
