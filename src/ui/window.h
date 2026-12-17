#pragma once

#include "morph/morph.h"

#include <QWidget>

#include <memory>

class LightDialog;
class View;

class Window : public QWidget
{
public:
    explicit Window(Morph mesh);
    ~Window() override;

private:
    void addControls(View* view, const QMargins& margins);

    std::unique_ptr<LightDialog> lightDialog_;
};
