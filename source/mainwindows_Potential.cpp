#include "mainwindow.h"
#include "./ui_mainwindow.h"


void MainWindow::Potential_Equation_Parse()
{
    if(VisualSettings_success[0] && VisualSettings_success[1] && VisualSettings_success[2])
    {
        Potential_Expression = ui->Potential_Equation_Box->text().toStdString();
        if(Potential_Equation_Parser.compile(Potential_Expression, Potential_Equation_Expression))
        {
            int N = (Settings_Window->get_LineEditVisualSettings()[1]->text().toDouble() - Settings_Window->get_LineEditVisualSettings()[0]->text().toDouble())/Settings_Window->get_LineEditVisualSettings()[2]->text().toDouble() + 1;
            Potential_success = true;
            //Potential_Equation_Table.add_constants();
            ui->PlotPotential->graph(0)->data()->clear();
            DataPotentialPoints_x.clear();
            DataPotentialPoints_y.clear();
            LineEditSetNoErrorState(ui->Potential_Equation_Box);
            for(int i = 0; i < N; i++)
            {
                Potential_Equation_Parse_R = Settings_Window->get_LineEditVisualSettings()[0]->text().toDouble() + i*Settings_Window->get_LineEditVisualSettings()[2]->text().toDouble();
                DataPotentialPoints_x.append(Potential_Equation_Parse_R);
                DataPotentialPoints_y.append(Potential_Equation_Expression.value());
            }
            ui->PlotPotential->graph(0)->setData(DataPotentialPoints_x, DataPotentialPoints_y);
            ui->PlotPotential->replot();
        }
        else
        {
            LineEditSetErrorState(ui->Potential_Equation_Box, "The entered expression is incorrect");
            Potential_success = false;
        }
        Set_button_activity(ui->Calculate_Button, Potential_success);
    }
}
