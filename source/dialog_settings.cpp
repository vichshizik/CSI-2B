#include "dialog_settings.h"
#include "ui_dialog_settings.h"

Dialog_settings::Dialog_settings(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog_settings)
{
    ui->setupUi(this);
    ui->DecimalPoint_Label->setToolTip("How many numbers will be displayed\n"
                                       "after the decimal point");
    ui->Potential_Rmin_Label->setToolTip("The lower limit of the displaying potential");
    ui->Potential_Rmax_Label->setToolTip("The upper limit of the displaying potential");
    ui->Potential_Step_Label->setToolTip("The step between points of the displaying potential");
    LineEditVisualSettings = {ui->Visual_R_min_Box, ui->Visual_R_max_Box, ui->Visual_Step_Box};

    for (QLineEdit* LineEdit : LineEditVisualSettings) {
        connect(LineEdit, &QLineEdit::textChanged, this, &Dialog_settings::Visual_Settings_textEdited);
    }
}

QList<QLineEdit*> &Dialog_settings::get_LineEditVisualSettings()
{
    return LineEditVisualSettings;
}

QSpinBox *Dialog_settings::get_Decimal_point_Box()
{
    return ui->Decimal_point_Box;
}

Dialog_settings::~Dialog_settings()
{
    delete ui;
}

void Dialog_settings::Visual_Settings_textEdited()
{
    emit transfer_Visual_Settings_textEdited(LineEditVisualSettings);
}

