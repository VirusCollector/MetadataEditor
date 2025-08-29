#pragma once

#include <QWidget>
#include "ui_AboutWidget.h"

class AboutWidget : public QWidget
{
	Q_OBJECT

public:
	AboutWidget(QWidget *parent = nullptr);
	~AboutWidget();

private:
	Ui::AboutWidgetClass ui;
};
