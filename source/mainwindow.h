#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QFrame>
#include <math.h>
#include <QDebug>
#include <QCloseEvent>
#include "qcustomplot.h"
#include "dialog_settings.h"
#include "dialog_result.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT
private:
    void closeEvent(QCloseEvent *event);


public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:

private slots:
    void on_Potential_Equation_Box_textEdited();

    void on_actionSettings_triggered();

    void on_Calculate_Button_clicked();

    void MouseMovePlotPotential(QMouseEvent *event);

    void MouseWheelPlotPotential(QWheelEvent *event);

    void on_Switch_ChargeRadius_stateChanged(int arg1);

    void on_actionSave_triggered();

    void on_actionLoad_triggered();

    void on_Switch_EnergyLimit_stateChanged(int arg1);

private:
    Ui::MainWindow *ui;
    Dialog_settings *Settings_Window;
    QList<Dialog_result*> Result_Window;
    QCPItemText *CoordText;
    QString Program_settings_path;
    //Calc settings/////////////////////////////////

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
    QList<QLineEdit*> LineEditCalcParams;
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
    QList<bool> LineEditCalcParams_success;

    //Potential settings////////////////////////////

    //Visual_Rmax_d_success = [0]
    //Visual_Rmin_d_success = [1]
    //Visual_Step_d_success = [2]
    QVector<bool> VisualSettings_success;
    QVector<double> DataPotentialPoints_x, DataPotentialPoints_y;
    double Potential_Equation_Parse_R;
    std::string Potential_Expression;
    exprtk::symbol_table<double> Potential_Equation_Table;
    exprtk::expression<double> Potential_Equation_Expression;
    exprtk::parser<double> Potential_Equation_Parser;

    //Potential mesh points////////////////////////////
    QVector<double> DataMeshPoints_x, DataMeshPoints_y;
    int CountMeshPoints;

    //Potential/////////////////////////////////////
    bool Potential_success;

    //Misc/////////////////////////////////////////
    int Sci_times_notation;

    ///////////////////////////////////////////////
    void GetFormattedNumber(double Value, std::string &FormattedNumber);
    void CalculateRAMNeeded();

    void Set_button_activity(QPushButton *Button, QVector<bool> Success);
    void Set_button_activity(QPushButton *Button, bool Success);

    void Potential_Equation_Parse();
    void Set_Graph_Style(QCustomPlot *Graph);
    void DrawMesh();
    void DrawCrossAndCoord(QPoint Cursor);

    void LoadSettings(QString path);
    void SaveSettings(QString path);
    void DescriptionOfBoxes();

    void Close_Result_Window(int index);
    void Create_Result_Window(SplineTwoBody_Eigen &Task, QString &parameters, int index);

    void Check_container(QLineEdit *_lineedit, bool &Success);
    void Visual_Settings_textEdited(QList<QLineEdit*> VisualSettings);
    void Calc_Settings_textEdited();

    void LineEditSetErrorState(QLineEdit* lineedit, QString ToolTipError);
    void LineEditSetNoErrorState(QLineEdit* lineedit);
    void ChangeLineEditEnableState(QLineEdit* lineedit, bool state);
};
#endif // MAINWINDOW_H
