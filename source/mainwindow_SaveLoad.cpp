#include "mainwindow.h"
#include "./ui_mainwindow.h"

void MainWindow::LoadSettings(QString path)
{
    QSettings settings(path, QSettings::IniFormat);
    QString settings_text;
    //Main Window

    for(QLineEdit* LineEdit: LineEditCalcParams)
    {
        settings_text = settings.value(LineEdit->objectName(), "-1").toString();
        LineEdit->setText(settings_text);
    }

    for(QLineEdit* LineEdit: Settings_Window->get_LineEditVisualSettings())
    {
        settings_text = settings.value(LineEdit->objectName(), "-1").toString();
        LineEdit->setText(settings_text);
    }

    settings_text = settings.value(ui->Potential_Equation_Box->objectName(), "-7.5*r*r*exp(-r)").toString();
    Potential_Expression = settings_text.toStdString();
    ui->Potential_Equation_Box->setText(settings_text);

    settings_text = settings.value(ui->UnitsType_Select->objectName(), "0").toString();
    ui->UnitsType_Select->setCurrentIndex(settings_text.toInt());

    settings_text = settings.value(ui->Switch_EnergyLimit->objectName(), "0").toString();
    ui->Switch_EnergyLimit->setChecked(settings_text.toInt());
    ChangeLineEditEnableState(LineEditCalcParams[9], settings_text.toInt());


    settings_text = settings.value(ui->Switch_ChargeRadius->objectName(), "0").toString();
    ui->Switch_ChargeRadius->setChecked(settings_text.toInt());
    ChangeLineEditEnableState(ui->Calc_settings_Radius1_Box, settings_text.toInt());
    ChangeLineEditEnableState(ui->Calc_settings_Radius2_Box, settings_text.toInt());

    settings_text = settings.value(Settings_Window->get_Decimal_point_Box()->objectName(), "3").toString();
    Settings_Window->get_Decimal_point_Box()->setValue(settings_text.toInt());

    Potential_Equation_Parse();
    DrawMesh();
}

void MainWindow::SaveSettings(QString path)
{
    QSettings settings(path, QSettings::IniFormat);
    QString settings_text;

    //Main Window

    for(QLineEdit* LineEdit: LineEditCalcParams)
    {
        settings_text = LineEdit->text();
        settings.setValue(LineEdit->objectName(), settings_text);
    }

    for(QLineEdit* LineEdit: Settings_Window->get_LineEditVisualSettings())
    {
        settings_text = LineEdit->text();
        settings.setValue(LineEdit->objectName(), settings_text);
    }

    settings_text = QString::fromStdString(Potential_Expression);
    settings.setValue(ui->Potential_Equation_Box->objectName(), settings_text);

    settings_text = QString::number(ui->UnitsType_Select->currentIndex());
    settings.setValue(ui->UnitsType_Select->objectName(), settings_text);

    settings_text = QString::number(ui->Switch_EnergyLimit->isChecked());
    settings.setValue(ui->Switch_EnergyLimit->objectName(), settings_text);

    settings_text = QString::number(ui->Switch_ChargeRadius->isChecked());
    settings.setValue(ui->Switch_ChargeRadius->objectName(), settings_text);

    settings_text = QString::number(Settings_Window->get_Decimal_point_Box()->value());
    settings.setValue(Settings_Window->get_Decimal_point_Box()->objectName(), settings_text);
}

void MainWindow::on_actionSave_triggered()
{
    QString DirectoryPath = QDir::toNativeSeparators(QFileDialog::getSaveFileName(this, tr("Choose Directory"), qApp->applicationDirPath(), "*.ini"));
    if(!DirectoryPath.isEmpty())
    {
        if(!std::filesystem::exists(DirectoryPath.toStdString()))
        {
            SaveSettings(DirectoryPath);
        }
        else
        {
            QMessageBox::StandardButton RewriteQustionFile = QMessageBox::question( this, "Confirm the action", tr("File already exist with such name \n Do you want to overwrite it?"),
                                                                                   QMessageBox::No | QMessageBox::Yes,
                                                                                   QMessageBox::Yes);
            switch (RewriteQustionFile){
            case(QMessageBox::Yes):
                SaveSettings(DirectoryPath);
                break;
            case(QMessageBox::No):
                break;
            default:
                break;
            }
        }
    }
}

void MainWindow::on_actionLoad_triggered()
{
    QString DirectoryPath = QDir::toNativeSeparators(QFileDialog::getOpenFileName(this, tr("Choose Directory"), qApp->applicationDirPath(), "*.ini"));
    if(!DirectoryPath.isEmpty())
    {
        LoadSettings(DirectoryPath);
    }
}
