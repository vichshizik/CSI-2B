#include "mainwindow.h"
#include "./ui_mainwindow.h"

void MainWindow::on_Potential_Equation_Box_textEdited()
{
    Potential_Equation_Parse();
    DrawMesh();
}

void MainWindow::Calc_Settings_textEdited()
{
    for(int i = 0; i < LineEditCalcParams.size(); i++)
    {
        Check_container(LineEditCalcParams[i], LineEditCalcParams_success[i]);
        if(LineEditCalcParams_success[i])
        {
            if(LineEditCalcParams[i]->text().toDouble() < 0 && (LineEditCalcParams[i]->objectName().toStdString() == "Switch_EnergyLimit"))
            {
                LineEditSetErrorState(LineEditCalcParams[i], "The entered value cannot be lower than 0");
                LineEditCalcParams_success[i] = false;
            }
        }
    }
    if(LineEditCalcParams_success[0] && LineEditCalcParams_success[1])
    {
        if(LineEditCalcParams[0]->text().toDouble() > LineEditCalcParams[1]->text().toDouble())
        {
            LineEditSetErrorState(LineEditCalcParams[0], "The entered value cannot be higher than Rmax");
            LineEditSetErrorState(LineEditCalcParams[1], "The entered value cannot be lower than Rmin");
            LineEditCalcParams_success[0] = false;
            LineEditCalcParams_success[1] = false;
        }
    }
    for(int i = 2; i <4; i++)
    {
        if(LineEditCalcParams_success[i])
        {
            if(LineEditCalcParams[i]->text().toDouble() < 1e-15)
            {
                LineEditSetErrorState(LineEditCalcParams[i], "The entered value cannot be lower or equal to 0");
                LineEditCalcParams_success[i] = false;
            }
        }
    }
    if(LineEditCalcParams_success[2] && LineEditCalcParams_success[3])
    {
        if(LineEditCalcParams[2]->text().toDouble() < LineEditCalcParams[3]->text().toDouble())
        {
            LineEditSetErrorState(LineEditCalcParams[2], "The entered value cannot be lower than spline step");
            LineEditSetErrorState(LineEditCalcParams[3], "The entered value cannot be lower than mesh step");
            LineEditCalcParams_success[2] = false;
            LineEditCalcParams_success[3] = false;
        }
    }
    if(LineEditCalcParams_success[0] && LineEditCalcParams_success[1] && LineEditCalcParams_success[2])
    {
        if(((LineEditCalcParams[1]->text().toDouble() - LineEditCalcParams[0]->text().toDouble())/LineEditCalcParams[2]->text().toDouble() + 1) < 3)
        {
            for(int i = 0; i < 3; i++)
            {
                LineEditSetErrorState(LineEditCalcParams[i], "The entered values provides too few mesh points");
                LineEditCalcParams_success[i] = false;
            }
        }
    }
    Set_button_activity(ui->Calculate_Button, LineEditCalcParams_success);
    CalculateRAMNeeded();
    DrawMesh();
}

void MainWindow::Visual_Settings_textEdited(QList<QLineEdit*> VisualSettings)
{
    for(int i = 0; i < VisualSettings.size(); i++)
    {
        Check_container(VisualSettings[i], VisualSettings_success[i]);
    }

    for(int i = 0; i < VisualSettings.size(); i++)
    {
        Check_container(VisualSettings[i], VisualSettings_success[i]);
        if(VisualSettings_success[i])
        {
            if(VisualSettings[i]->text().toDouble() < 0)
            {
                LineEditSetErrorState(VisualSettings[i], "The entered value cannot be lower than 0");
                VisualSettings_success[i] = false;
            }
        }
    }
    if(VisualSettings_success[0] && VisualSettings_success[1])
    {
        if(VisualSettings[0]->text().toDouble() > VisualSettings[1]->text().toDouble())
        {
            LineEditSetErrorState(VisualSettings[0], "The entered value cannot be higher than Rmax");
            LineEditSetErrorState(VisualSettings[1], "The entered value cannot be lower than Rmin");
            VisualSettings_success[0] = false;
            VisualSettings_success[1] = false;
        }
    }
    if(VisualSettings_success[2])
    {
        if(VisualSettings[2]->text().toDouble() < 1e-15)
        {
            LineEditSetErrorState(VisualSettings[2], "The entered value cannot be equal or lower than 0");
            VisualSettings_success[2] = false;
        }
    }
    Potential_Equation_Parse();
}

void MainWindow::on_Switch_ChargeRadius_stateChanged(int arg1)
{
    if(arg1 > 0)
    {
        ChangeLineEditEnableState(LineEditCalcParams[7], true);
        ChangeLineEditEnableState(LineEditCalcParams[8], true);
    }
    else
    {
        ChangeLineEditEnableState(LineEditCalcParams[7], false);
        ChangeLineEditEnableState(LineEditCalcParams[8], false);
    }
}

void MainWindow::on_Switch_EnergyLimit_stateChanged(int arg1)
{
    if(arg1 > 0)
    {
        ChangeLineEditEnableState(LineEditCalcParams[9], true);
    }
    else
    {
        ChangeLineEditEnableState(LineEditCalcParams[9], false);
    }
}
