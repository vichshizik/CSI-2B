#include "mainwindow.h"
#include "./ui_mainwindow.h"

void MainWindow::LoadSettings(QString path)
{
    if(std::filesystem::exists(path.toStdString()))
    {
        QSettings settings(path, QSettings::IniFormat);
        QString settings_text;
        //Main Window
        for(int i = 0; i < LineEditCalcParams.size(); i++)
        {
            settings_text = settings.value(LineEditCalcParams[i]->objectName(), "-1").toString();
            LineEditCalcParams[i]->setText(settings_text);
        }
        qDebug() << Settings_Window->get_LineEditVisualSettings().size();
        for(int i = 0; i < Settings_Window->get_LineEditVisualSettings().size(); i++)
        {
            settings_text = settings.value(Settings_Window->get_LineEditVisualSettings()[i]->objectName(), "-1").toString();
            Settings_Window->get_LineEditVisualSettings()[i]->setText(settings_text);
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
    }
    else
    {
        QSettings settings(path, QSettings::IniFormat);
        QString settings_text;
        //Main Window
        LineEditCalcParams[0]->setText(QString::number(0));
        LineEditCalcParams[1]->setText(QString::number(10));
        LineEditCalcParams[2]->setText(QString::number(0.1));
        LineEditCalcParams[3]->setText(QString::number(0.01));
        LineEditCalcParams[4]->setText(QString::number(0));
        LineEditCalcParams[5]->setText(QString::number(1));
        LineEditCalcParams[6]->setText(QString::number(1));
        LineEditCalcParams[7]->setText(QString::number(0));
        LineEditCalcParams[8]->setText(QString::number(0));
        LineEditCalcParams[9]->setText(QString::number(0));
        //Calc_settings_R_min[0];
        //Calc_settings_R_max[1];
        //Calc_settings_h_step[2];
        //Calc_settings_h_spline_step[3];
        //Calc_settings_l[4];
        //Calc_settings_mass1[5];
        //Calc_settings_mass2[6];
        //Calc_settings_radius1[7];
        //Calc_settings_radius2[8];
        //Calc_settings_EnergyLimit[9];

        //Settings Window
        Settings_Window->get_LineEditVisualSettings()[0]->setText(QString::number(0));
        Settings_Window->get_LineEditVisualSettings()[1]->setText(QString::number(100));
        Settings_Window->get_LineEditVisualSettings()[2]->setText(QString::number(0.01));
        //Visual_Rmax_d = [0];
        //Visual_Rmin_d = [1];
        //Visual_Step_d = [2];

        Potential_Expression = "-7.5*r*r*exp(-r)";
        ui->Potential_Equation_Box->setText("-7.5*r*r*exp(-r)");

        ui->UnitsType_Select->setCurrentIndex(0);

        ui->Switch_EnergyLimit->setChecked(0);
        ChangeLineEditEnableState(LineEditCalcParams[9], 0);

        ui->Switch_ChargeRadius->setChecked(0);
        ChangeLineEditEnableState(ui->Calc_settings_Radius1_Box, 0);
        ChangeLineEditEnableState(ui->Calc_settings_Radius2_Box, 0);

        Settings_Window->get_Decimal_point_Box()->setValue(3);
    }
    Calc_Settings_textEdited();
}

void MainWindow::SaveSettings(QString path)
{
    QSettings settings(path, QSettings::IniFormat);
    QString settings_text;

    //Main Window

    for(int i = 0; i < LineEditCalcParams.size(); i++)
    {
        settings_text = LineEditCalcParams[i]->text();
        settings.setValue(LineEditCalcParams[i]->objectName(), settings_text);
    }

    for(int i = 0; i < Settings_Window->get_LineEditVisualSettings().size(); i++)
    {
        settings_text = Settings_Window->get_LineEditVisualSettings()[i]->text();
        settings.setValue(Settings_Window->get_LineEditVisualSettings()[i]->objectName(), settings_text);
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
