#pragma once

#include <QDialog>

class QFormLayout;
class QPushButton;
struct Lights;

class LightDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LightDialog(Lights& lights, QWidget* parent = nullptr);
    QPushButton* button(QWidget* parent);

signals:
    void changed();

private:
    void addField(
        QFormLayout& form,
        const QString& label,
        float& value,
        double min,
        double max,
        double step,
        int digits = 1
    );
};
