#ifndef DIALOG_RESULT_H
#define DIALOG_RESULT_H

#include <QDialog>

#include "qcustomplot.h"
#include "splinetwobody_eigen.h"
#include "dialog_savefile.h"

namespace Ui {
class Dialog_result;
}

class Dialog_result : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog_result(SplineTwoBody_Eigen &Result, int Decimal_points_numbers, int Sci_times_notation, int Units_selected, QString parameters, int index_window, QWidget *parent = nullptr);
    ~Dialog_result();
    void Index_Shift();
    int Get_index();

signals:
    void transfer_Window_Closed(int);

private slots:
    void on_Energy_Select_currentIndexChanged(int index);

    void MouseMovePlotWaveAndRadial(QMouseEvent *event);

    void MouseWheelPlotWaveAndRadial(QWheelEvent *event);

    void on_FlipFunctionsButton_clicked();

    void on_SaveFileButton_clicked();

    void on_Switch_MeshPoints_stateChanged();

    void on_RadialWaveButton_clicked();

    void on_Dialog_result_finished();

private:
    Ui::Dialog_result *ui;
    Dialog_SaveFile *SaveFile_Window;
    bool eventFilter(QObject *object, QEvent *event);

    QCPItemText *CoordText;
    QVector<QVector<double>> Wave_functions;
    QVector<QVector<double>> Radial_functions;
    QVector<QVector<double>> Mesh_Wave_y;
    QVector<QVector<double>> Mesh_Radial_y;
    QVector<double> Energies;
    QVector<double> Radius;
    QVector<double> Radius_Wave;
    QVector<double> Functions_x;
    QVector<double> Mesh_x;
    bool Wave_Radial;

    int Size_splined;
    int Size_states;
    int Size_mesh;

    int Decimal_points_numbers;
    int Sci_times_notation;
    int index;

    void Replot_Graph();

    void DrawCrossAndCoord(QPoint Cursor);
    std::string GetFormattedNumber(double Value);
    void Window_Closed();


};

#endif // DIALOG_RESULT_H
