#include "mainwindow.h"
#include "./ui_mainwindow.h"

void MainWindow::ChangeLineEditEnableState(QLineEdit* lineedit, bool state)
{
    if(state)
    {
        lineedit->setEnabled(state);
        lineedit->setStyleSheet("QLineEdit { border: 1px solid; border-color: rgb(0, 0, 0); border-radius: 2px; background-color: white; color: black;}");
    }
    else
    {
        lineedit->setEnabled(state);
        lineedit->setStyleSheet("QLineEdit { border: 1px solid; border-color: rgb(0, 0, 0); border-radius: 2px; background-color: gray; color: black;}");
    }
}

void MainWindow::LineEditSetErrorState(QLineEdit* lineedit, QString ToolTipError)
{
    lineedit->setStyleSheet("QLineEdit { border: 1px solid; border-color: rgb(0, 0, 0); border-radius: 2px; background-color: orange; color: black;}");
    lineedit->setToolTip(ToolTipError);
}

void MainWindow::LineEditSetNoErrorState(QLineEdit* lineedit)
{
    lineedit->setStyleSheet("QLineEdit { border: 1px solid; border-color: rgb(0, 0, 0); border-radius: 2px; background-color: white; color: black;}");
    lineedit->setToolTip("");
}

void MainWindow::Set_Graph_Style(QCustomPlot *Graph)
{
    Graph->xAxis->setLabelFont(QFont("Segoe UI", 12));
    Graph->yAxis->setLabelFont(QFont("Segoe UI", 12));
    Graph->xAxis->setLabelColor(Qt::black);
    Graph->yAxis->setLabelColor(Qt::black);
    Graph->xAxis->setLabel("r");
    Graph->yAxis->setLabel("U(r)");
    Graph->axisRect()->setupFullAxesBox();
    Graph->xAxis->setRange(-20, 20);
    Graph->yAxis->setRange(-20, 20);
    Graph->xAxis->setVisible(true);
    Graph->yAxis->setVisible(true);
    Graph->xAxis->grid()->setPen(QPen(QColor(140, 140, 140), 1, Qt::DotLine));
    Graph->yAxis->grid()->setPen(QPen(QColor(140, 140, 140), 1, Qt::DotLine));
    Graph->xAxis->grid()->setSubGridPen(QPen(QColor(80, 80, 80), 1, Qt::DotLine));
    Graph->yAxis->grid()->setSubGridPen(QPen(QColor(80, 80, 80), 1, Qt::DotLine));
    Graph->xAxis->grid()->setSubGridVisible(true);
    Graph->yAxis->grid()->setSubGridVisible(true);
    Graph->xAxis->grid()->setZeroLinePen(Qt::SolidLine);
    Graph->yAxis->grid()->setZeroLinePen(Qt::SolidLine);
}

void MainWindow::Check_container(QLineEdit *_lineedit, bool &Success)
{
    bool Success_new = Success;
    _lineedit->text().toDouble(&Success_new);
    if(Success != Success_new)
    {
        Success = Success_new;
        if(!Success || _lineedit->text().isEmpty())
        {
            LineEditSetErrorState(_lineedit, "The entered value is not a number");
        }
        else
        {
            LineEditSetNoErrorState(_lineedit);
        }
    }
}

void MainWindow::Set_button_activity(QPushButton *Button, QVector<bool> Success)
{
    bool active = true;
    for(int i =0; i < Success.size(); i++)
    {
        active = active && Success[i];
    }
    if(active)
    {
        Button->setEnabled(true);
    } else
    {
        Button->setEnabled(false);
    }
}

void MainWindow::Set_button_activity(QPushButton *Button, bool Success)
{
    bool active = true;
    active = active && Success;
    if(active)
    {
        Button->setEnabled(true);
    } else
    {
        Button->setEnabled(false);
    }
}

void MainWindow::GetFormattedNumber(double Value, std::string &FormattedNumber)
{
    if(abs(Value) > Sci_times_notation)
    {
        FormattedNumber = std::string(std::format("{:.{}E}", Value, Settings_Window->get_Decimal_point_Box()->value()));
    }
    else
    {
        FormattedNumber = std::string(std::format("{:.{}f}", Value, Settings_Window->get_Decimal_point_Box()->value()));
    }
}

void MainWindow::CalculateRAMNeeded()
{
    if(LineEditCalcParams_success[0] && LineEditCalcParams_success[1] && LineEditCalcParams_success[2] && LineEditCalcParams_success[3])
    {
        double RAM = ((LineEditCalcParams[1]->text().toDouble()- LineEditCalcParams[0]->text().toDouble())/(LineEditCalcParams[2]->text().toDouble())
                          *((LineEditCalcParams[1]->text().toDouble() - LineEditCalcParams[0]->text().toDouble())/LineEditCalcParams[2]->text().toDouble())*2
                 + (LineEditCalcParams[1]->text().toDouble() - LineEditCalcParams[0]->text().toDouble())/LineEditCalcParams[3]->text().toDouble()
                            *(LineEditCalcParams[1]->text().toDouble() - LineEditCalcParams[0]->text().toDouble())/LineEditCalcParams[2]->text().toDouble())*2;
        RAM = RAM*8/1024/1024;
        RAM = RAM*8/1024/1024;
        RAM = 1.0*int(RAM * 1000)/1000;
        ui->SizeOfRAMNeeded_Label->setText("Estimated (max)\n" + QString::number(RAM) + " MB of RAM");
    }
}

void MainWindow::on_actionSettings_triggered()
{
    if(Settings_Window->isHidden())
    {
        Settings_Window->show();
    }
}

void MainWindow::on_Calculate_Button_clicked()
{
    ui->Calculate_Button->setEnabled(false);
    bool SuccessCalc = false;
    SplineTwoBody_Eigen Task;
    ui->progressBar->setValue(0);
    auto start = std::chrono::high_resolution_clock::now();
    QVector<double> Mesh;
    int N = (LineEditCalcParams[1]->text().toDouble()-LineEditCalcParams[0]->text().toDouble())/LineEditCalcParams[2]->text().toDouble()+ 1;
    for(int i = 0; i < N; i++)
    {
        Mesh.append(LineEditCalcParams[0]->text().toDouble()+i*LineEditCalcParams[2]->text().toDouble());
    }
    Task.Initialize_Param(Mesh,
                          LineEditCalcParams[3]->text().toDouble(),
                          ui->UnitsType_Select->currentIndex(),
                          LineEditCalcParams[5]->text().toDouble(),
                          LineEditCalcParams[6]->text().toDouble(),
                          LineEditCalcParams[7]->text().toDouble(),
                          LineEditCalcParams[8]->text().toDouble(),
                          ui->Potential_Equation_Box->text().toStdString());
    if(Task.IsMemAllocFailed())
    {
        std::string message = "Not enough memory.";
        QMessageBox::warning(this, "Error", tr(message.c_str()), QMessageBox::Ok);
    }
    else if(Result_Window.size() > 255)
    {
        std::string message = "The limit on the number of windows has been exceeded.\n";
        QMessageBox::warning(this, "Error", tr(message.c_str()), QMessageBox::Ok);
    }
    else{
        if(ui->Switch_EnergyLimit->isChecked())
        {
            SuccessCalc = Task.Calculate_on_CPU(LineEditCalcParams[4]->text().toDouble(), ui->progressBar, LineEditCalcParams[9]->text().toDouble());
        }
        else
        {
            SuccessCalc = Task.Calculate_on_CPU(LineEditCalcParams[4]->text().toDouble(), ui->progressBar);
        }
        if(SuccessCalc)
        {
            QString parameters = "Rmax=" + QString::number(LineEditCalcParams[1]->text().toDouble())
            + "|" + "Rmin=" + QString::number(LineEditCalcParams[0]->text().toDouble())
                + "|" + "h=" + QString::number(LineEditCalcParams[2]->text().toDouble())
                + "|" + "hspline=" + QString::number(LineEditCalcParams[3]->text().toDouble())
                + "|" + "l=" + QString::number(LineEditCalcParams[4]->text().toDouble())
                + "|" + "mass1=" + QString::number(LineEditCalcParams[5]->text().toDouble())
                + "|" + "mass2=" + QString::number(LineEditCalcParams[6]->text().toDouble())
                + "|" + "Rch1=" + QString::number(LineEditCalcParams[7]->text().toDouble())
                + "|" + "Rch2=" + QString::number(LineEditCalcParams[8]->text().toDouble())
                + "|" + "Potential=" + QString::fromStdString(Potential_Expression) + "|";
            switch(ui->UnitsType_Select->currentIndex())
            {
            case(0):
                parameters = parameters + "Units=" + "Gev/fm";
                break;
            case(1):
                parameters = parameters + "Units=" + "Atmoic units";
                break;
            default:
                parameters = parameters + "Units=" + "Atmoic units";
                break;
            }
            //Task.Show_WaveFunctions();
            if(Result_Window.size() < 1)
            {
                Create_Result_Window(Task, parameters, 0);
            }
            else
            {
                Create_Result_Window(Task, parameters, Result_Window[Result_Window.size()-1]->Get_index()+1);
            }

        }
        else
        {
            if(Task.IsMemAllocFailed())
            {
                std::string message = "Not enough memory.";
                QMessageBox::warning(this, "Error", tr(message.c_str()), QMessageBox::Ok);
            }
            else if (!Task.IsBoundStatesExist())
            {
                std::string message = "There is no bound states or the parameters are wrong.\n"
                                      "The lowest bound state is E = " + std::to_string(Task.GetGroundState());
                QMessageBox::warning(this, "Error", tr(message.c_str()), QMessageBox::Ok);
            }
        }
    }
    ui->Calculate_Button->setEnabled(true);
    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    ui->TimeSpend_Label->setText("Elapsed time \n"+QString::number(elapsed.count())+ " ms");

}

void MainWindow::DrawCrossAndCoord(QPoint Cursor)
{
    ui->PlotPotential->graph(3)->data()->clear();
    ui->PlotPotential->graph(4)->data()->clear();
    QVector<double> xData;
    QVector<double> yData;
    xData.append(ui->PlotPotential->xAxis->pixelToCoord(Cursor.x()));
    yData.append(ui->PlotPotential->yAxis->pixelToCoord(0));

    xData.append(ui->PlotPotential->xAxis->pixelToCoord(Cursor.x()));
    yData.append(ui->PlotPotential->yAxis->pixelToCoord(ui->PlotPotential->height()));
    ui->PlotPotential->graph(3)->setData(xData, yData);

    xData.clear();
    yData.clear();

    xData.append(ui->PlotPotential->xAxis->pixelToCoord(0));
    yData.append(ui->PlotPotential->yAxis->pixelToCoord(Cursor.y()));

    xData.append(ui->PlotPotential->xAxis->pixelToCoord(ui->PlotPotential->width()));
    yData.append(ui->PlotPotential->yAxis->pixelToCoord(Cursor.y()));

    ui->PlotPotential->graph(4)->setData(xData, yData);

    double coord_x = ui->PlotPotential->xAxis->pixelToCoord(Cursor.x());
    double coord_y = ui->PlotPotential->yAxis->pixelToCoord(Cursor.y());
    std::string coord_x_formatted;
    std::string coord_y_formatted;
    GetFormattedNumber(coord_x, coord_x_formatted);
    GetFormattedNumber(coord_y, coord_y_formatted);
    CoordText->setText(QString("(%1, %2)").arg(coord_x_formatted).arg(coord_y_formatted));
    CoordText->position->setCoords(QPointF( ui->PlotPotential->xAxis->pixelToCoord(Cursor.x() + 50), ui->PlotPotential->yAxis->pixelToCoord(Cursor.y()-10)));
    CoordText->setFont(QFont(font().family(), 10));
    ui->PlotPotential->replot();
}

void MainWindow::DrawMesh()
{
    if(Potential_success && LineEditCalcParams_success[0] && LineEditCalcParams_success[1] && LineEditCalcParams_success[2])
    {
        ui->PlotPotential->graph(1)->data()->clear();
        ui->PlotPotential->graph(2)->data()->clear();
        CountMeshPoints = (LineEditCalcParams[1]->text().toDouble()- LineEditCalcParams[0]->text().toDouble())/LineEditCalcParams[2]->text().toDouble() + 1;
        DataMeshPoints_x.clear();
        DataMeshPoints_y.clear();
        Potential_Equation_Parse_R = LineEditCalcParams[0]->text().toDouble();
        ui->PlotPotential->graph(2)->addData(Potential_Equation_Parse_R, Potential_Equation_Expression.value());
        for(int i = 1; i < CountMeshPoints-1; i++)
        {
            Potential_Equation_Parse_R = LineEditCalcParams[0]->text().toDouble()+ i * LineEditCalcParams[2]->text().toDouble();
            if(!(std::isinf(Potential_Equation_Expression.value()) || std::isnan(Potential_Equation_Expression.value())))
            {
                DataMeshPoints_x.append(Potential_Equation_Parse_R);
                DataMeshPoints_y.append(Potential_Equation_Expression.value());
            }
        }
        Potential_Equation_Parse_R = LineEditCalcParams[0]->text().toDouble()+ (CountMeshPoints-1) * LineEditCalcParams[2]->text().toDouble();
        ui->PlotPotential->graph(2)->addData(Potential_Equation_Parse_R, Potential_Equation_Expression.value());
        ui->PlotPotential->graph(1)->setData(DataMeshPoints_x, DataMeshPoints_y);
        ui->PlotPotential->replot();
    }
}

void MainWindow::MouseMovePlotPotential(QMouseEvent *event)
{
    DrawCrossAndCoord(event->pos());
}

void MainWindow::MouseWheelPlotPotential(QWheelEvent *event)
{
    DrawCrossAndCoord(event->position().toPoint());
}
