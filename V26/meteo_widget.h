#ifndef METEO_WIDGET_H
#define METEO_WIDGET_H

#include <QGroupBox>
#include <QLabel>
#include <QTimer>
#include <QSerialPort>
#include <QtSql>

class MeteoWidget : public QGroupBox
{
    Q_OBJECT

public:
    explicit MeteoWidget(QWidget *parent = nullptr);

    // Add these public methods
    QPair<double, double> getCurrentValues() const;
    bool isConnected() const;

private slots:
    void readSerial();
    void refreshLatest();

private:
    QSerialPort serial;
    QTimer timer;
    QString buffer;

    QLabel *tempLabel;
    QLabel *humLabel;

    // Add these private members
    double lastTemperature;
    double lastHumidity;
    bool hasValidData;
    bool debugMode;  // Add debugMode

    void insertIntoDatabase(double t, double h);
    void updateDisplay(double t, double h);
    void updateLabelColors(double t, double h);
};

#endif
