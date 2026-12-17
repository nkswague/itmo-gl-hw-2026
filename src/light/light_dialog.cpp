#include "light_dialog.h"

#include "lights.h"

#include <QBoxLayout>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QPushButton>
#include <QTabWidget>

LightDialog::LightDialog(Lights& lights, QWidget* parent)
    : QDialog(parent, Qt::Tool)
{
    setWindowTitle(QStringLiteral("Освещение"));

    auto* tabs = new QTabWidget(this);
    auto* layout = new QVBoxLayout(this);
    layout->addWidget(tabs);

    auto* directTab = new QWidget(tabs);
    auto* spotTab = new QWidget(tabs);
    auto* directForm = new QFormLayout(directTab);
    auto* spotForm = new QFormLayout(spotTab);
    tabs->addTab(directTab, QStringLiteral("Направленный свет"));
    tabs->addTab(spotTab, QStringLiteral("Прожектор"));

    auto& direct = lights.direct;
    addField(*directForm, QStringLiteral("Яркость, %"), direct.power, 0, 200, 5, 0);
    addField(*directForm, QStringLiteral("Азимут, град."), direct.azimuth, -180, 180, 5);
    addField(*directForm, QStringLiteral("Наклон, град."), direct.pitch, -90, 90, 5);

    auto& spot = lights.spot;
    addField(*spotForm, QStringLiteral("Яркость, %"), spot.power, 0, 200, 5, 0);
    addField(*spotForm, QStringLiteral("Положение X"), spot.pos[0], -5, 5, 0.1);
    addField(*spotForm, QStringLiteral("Положение Y"), spot.pos[1], -5, 5, 0.1);
    addField(*spotForm, QStringLiteral("Положение Z"), spot.pos[2], -5, 5, 0.1);
    addField(*spotForm, QStringLiteral("Азимут, град."), spot.azimuth, -180, 180, 5);
    addField(*spotForm, QStringLiteral("Наклон, град."), spot.pitch, -90, 90, 5);
    addField(*spotForm, QStringLiteral("Внешний полуугол, град."), spot.angle, 1, 89, 1, 0);
}

QPushButton* LightDialog::button(QWidget* parent)
{
    auto* button = new QPushButton(QStringLiteral("Освещение..."), parent);
    connect(button, &QPushButton::clicked, this, [this] {
        show();
        raise();
        activateWindow();
    });
    return button;
}

void LightDialog::addField(
    QFormLayout& form,
    const QString& label,
    float& value,
    double min,
    double max,
    double step,
    int digits
) {
    auto* field = new QDoubleSpinBox(form.parentWidget());
    field->setDecimals(digits);
    field->setRange(min, max);
    field->setSingleStep(step);
    field->setValue(value);
    form.addRow(label, field);

    connect(field, &QDoubleSpinBox::valueChanged, this, [this, &value](double input) {
        value = static_cast<float>(input);
        emit changed();
    });
}
