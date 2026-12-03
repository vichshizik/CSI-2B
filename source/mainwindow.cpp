#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "splinetwobody_eigen.h"
#include "dialog_settings.h"
#include "dialog_result.h"
#include <QSettings>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    Settings_Window = new Dialog_settings(this);
    Program_settings_path = qApp->applicationDirPath() + "/config.ini";

    //Units select add types
    ui->UnitsType_Select->addItem("GeV|fm");
    ui->UnitsType_Select->addItem("Atomic units");
    DescriptionOfBoxes();


    LineEditCalcParams = {ui->Calc_settings_R_min_Box,
                          ui->Calc_settings_R_max_Box,
                          ui->Calc_settings_Step_Box,
                          ui->Calc_settings_SplineStep_Box,
                          ui->Calc_settings_l_Box,
                          ui->Calc_settings_Mass1_Box,
                          ui->Calc_settings_Mass2_Box,
                          ui->Calc_settings_Radius1_Box,
                          ui->Calc_settings_Radius2_Box,
                          ui->Calc_settings_EnergyLimit_Box};

    for (QLineEdit* LineEdit : LineEditCalcParams) {
        connect(LineEdit, &QLineEdit::textChanged, this, &MainWindow::Calc_Settings_textEdited);
    }
    connect(Settings_Window, &Dialog_settings::transfer_Visual_Settings_textEdited, this, &MainWindow::Visual_Settings_textEdited);
    connect(ui->PlotPotential, SIGNAL(mouseMove(QMouseEvent*)), SLOT(MouseMovePlotPotential(QMouseEvent*)));
    connect(ui->PlotPotential, SIGNAL(mouseWheel(QWheelEvent*)),  SLOT(MouseWheelPlotPotential(QWheelEvent*)));


    //Create and fill Success flags for LineEdit boxes
    LineEditCalcParams_success.resize(10);
    LineEditCalcParams_success.fill(true);
    VisualSettings_success.resize(3);
    VisualSettings_success.fill(true);
    Potential_success = true;


    //Set to zero progress bar
    ui->progressBar->setValue(0);

    //Settings Window
    Sci_times_notation = 1e4;

    //Settings for PlotPotential
    Set_Graph_Style(ui->PlotPotential);
    ui->PlotPotential->addGraph();
    ui->PlotPotential->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    ui->PlotPotential->graph(0)->setLineStyle(QCPGraph::LineStyle(QCPCurve::lsLine));
    ui->PlotPotential->graph(0)->setPen(QPen(Qt::blue, 1.5));
    ui->PlotPotential->xAxis->setLabelFont(QFont("Segoe UI", 12));
    ui->PlotPotential->yAxis->setLabelFont(QFont("Segoe UI", 12));
    ui->PlotPotential->xAxis->setLabel("r");
    ui->PlotPotential->xAxis->setLabelColor(Qt::black);
    ui->PlotPotential->yAxis->setLabel("U(r)");
    ui->PlotPotential->yAxis->setLabelColor(Qt::black);
    ui->PlotPotential->rescaleAxes();

    Potential_Equation_Parser.settings().disable_all_control_structures();
    Potential_Equation_Parser.settings().disable_all_logic_ops();
    Potential_Equation_Table.add_variable("r", Potential_Equation_Parse_R);
    Potential_Equation_Expression.register_symbol_table(Potential_Equation_Table);


    //Settings for display step points
    ui->PlotPotential->addGraph();
    ui->PlotPotential->graph(1)->setLineStyle(QCPGraph::lsNone);
    ui->PlotPotential->graph(1)->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle));
    ui->PlotPotential->graph(1)->setPen(QPen(Qt::red, 1.5, Qt::SolidLine));


    //Settings for display Coordinates
    ui->PlotPotential->addGraph();
    ui->PlotPotential->addGraph();
    ui->PlotPotential->graph(2)->setLineStyle(QCPGraph::LineStyle(QCPCurve::lsLine));
    ui->PlotPotential->graph(2)->setPen(QPen(Qt::blue, 0.5, Qt::DashLine));
    ui->PlotPotential->graph(3)->setLineStyle(QCPGraph::LineStyle(QCPCurve::lsLine));
    ui->PlotPotential->graph(3)->setPen(QPen(Qt::blue, 0.5, Qt::DashLine));
    CoordText = new QCPItemText(ui->PlotPotential);
    CoordText->setText(QString("(%1, %2)").arg(0).arg(0));
    CoordText->position->setCoords(QPointF(ui->PlotPotential->xAxis->pixelToCoord(50), ui->PlotPotential->yAxis->pixelToCoord(-10)));
    CoordText->setFont(QFont(font().family(), 10));

    LoadSettings(Program_settings_path);
    Calc_Settings_textEdited();
    Potential_Equation_Parse();

    //Calculate needed RAM (max)
    CalculateRAMNeeded();

    //Display calc mesh
    DrawMesh();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete Settings_Window;
}

void MainWindow::Close_Result_Window(int index)
{
    Result_Window[index]->deleteLater();
    Result_Window.removeAt(index);
    if(Result_Window.size() > 0)
    {
        for(int i = index; i < Result_Window.size(); i++)
        {
            Result_Window[i]->Index_Shift();
        }
    }
    for(int i = 0; i < Result_Window.size(); i++)
    {
        qDebug() << Result_Window[i]->Get_index();
    }
}

void MainWindow::Create_Result_Window(SplineTwoBody_Eigen &Task, QString &parameters, int index)
{
    Result_Window.append(new Dialog_result(Task, Settings_Window->get_Decimal_point_Box()->value(), Sci_times_notation, ui->UnitsType_Select->currentIndex(), parameters, index, this));
    Result_Window[index]->show();
    connect(Result_Window[index], &Dialog_result::transfer_Window_Closed, this, &MainWindow::Close_Result_Window);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    QMessageBox::StandardButton ExitMessageBox = QMessageBox::question( this, "Exiting the app",
                                                               tr("Are you sure?\n"),
                                                               QMessageBox::No | QMessageBox::Yes,
                                                               QMessageBox::Yes);
    switch (ExitMessageBox){
        case(QMessageBox::Yes):
            SaveSettings(Program_settings_path);
            event->accept();
        break;
        case(QMessageBox::No):
            event->ignore();
            break;
        default:
            event->accept();
            break;
        }
}

void MainWindow::DescriptionOfBoxes()
{
    ui->Rmin_Label->setToolTip("The lower limit of the calculation mesh");
    ui->Rmax_Label->setToolTip("The upper limit of the calculation mesh");
    ui->Step_Label->setToolTip("The step of the calculation mesh");
    ui->StepSpline_Label->setToolTip("The step of spline interpolation.\n"
                                     "It must be less than the step of the mesh");
    ui->l_Label->setToolTip("The orbital quantum number");
    ui->m1_Label->setToolTip("The mass of the first particle");
    ui->m2_Label->setToolTip("The mass of the second particle");
    ui->Radius1_Label->setToolTip("The rms charge radii of the first particle");
    ui->Radius2_Label->setToolTip("The rms charge radii of the second particle");
    ui->Units_Label->setToolTip("Units selection for output results\n");
    ui->Potential_Label->setToolTip("Potential input.\n"
                                    "* - for multiplication.\n"
                                    "^ - for raising a number to a power.\n"
                                    "/ - for division.\n"
                                    "+/- - for addition/substraction.\n"
                                    "It also supports functions like erf(), abs(), sin(), cos() etc.");
    ui->Switch_EnergyLimit->setToolTip("The energy which determines the upper limit of bound states energy");
}

