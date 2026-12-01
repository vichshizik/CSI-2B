#ifndef DIALOG_SETTINGS_H
#define DIALOG_SETTINGS_H

#include "qlineedit.h"
#include <QDialog>
#include <QtWidgets/qspinbox.h>

namespace Ui {
class Dialog_settings;
}

class Dialog_settings : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_settings(QWidget *parent = nullptr);
    ~Dialog_settings();

private slots:
    void Visual_Settings_textEdited();

private:
    Ui::Dialog_settings *ui;

    QList<QLineEdit*> LineEditVisualSettings;

public:
    QList<QLineEdit*> get_LineEditVisualSettings();

    QSpinBox* get_Decimal_point_Box();

signals:
    void transfer_Visual_Settings_textEdited(QList<QLineEdit*>);

};

#endif // DIALOG_SETTINGS_H
