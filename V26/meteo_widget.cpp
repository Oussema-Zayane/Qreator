#include "meteo_widget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDebug>
#include <QtMath>

MeteoWidget::MeteoWidget(QWidget *parent)
    : QGroupBox("🌡️ Salle Équipements", parent),
    lastTemperature(0.0),
    lastHumidity(0.0),
    hasValidData(false),
    debugMode(false)  // Initialize debugMode
{
    // COMPACT STYLING
    setStyleSheet(
        "QGroupBox { "
        "    font-weight: bold; "
        "    border: 1px solid #3498DB; "
        "    border-radius: 4px; "
        "    padding: 3px; "
        "    margin: 1px; "
        "    font-size: 10px; "
        "    background-color: #F8F9FA; "
        "} "
        "QGroupBox::title { "
        "    color: white; "
        "    background: #3498DB; "
        "    padding: 1px 6px; "
        "    border-radius: 2px; "
        "    subcontrol-origin: margin; "
        "    subcontrol-position: top left; "
        "    margin-left: 5px; "
        "} "
        );

    // Use horizontal layout for compact display
    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(5, 15, 5, 3);
    layout->setSpacing(10);

    // Temperature label
    tempLabel = new QLabel("🌡 -- °C");
    tempLabel->setObjectName("tempLabel");
    tempLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 13px; "
        "    font-weight: bold; "
        "    color: #95A5A6; "
        "    padding: 2px 5px; "
        "    background-color: rgba(149, 165, 166, 0.1); "
        "    border-radius: 3px; "
        "}"
        );
    tempLabel->setToolTip("En attente de données...");

    // Humidity label
    humLabel = new QLabel("💧 -- %");
    humLabel->setObjectName("humLabel");
    humLabel->setStyleSheet(
        "QLabel {"
        "    font-size: 13px; "
        "    font-weight: bold; "
        "    color: #95A5A6; "
        "    padding: 2px 5px; "
        "    background-color: rgba(149, 165, 166, 0.1); "
        "    border-radius: 3px; "
        "}"
        );
    humLabel->setToolTip("En attente de données...");

    layout->addWidget(tempLabel);
    layout->addWidget(humLabel);
    layout->addStretch();

    setFixedHeight(45);

    // SERIAL CONNECTION
    serial.setPortName("COM5");
    serial.setBaudRate(QSerialPort::Baud9600);

    if (!serial.open(QIODevice::ReadOnly)) {
        if (debugMode) qDebug() << "Serial error:" << serial.errorString();
        tempLabel->setText("🌡 COM5 Erreur");
        tempLabel->setStyleSheet("font-size: 11px; color: #E74C3C; font-weight: bold;");
        humLabel->setText("💧 --");
    } else {
        if (debugMode) qDebug() << "✅ COM5 opened";
    }

    connect(&serial, &QSerialPort::readyRead, this, &MeteoWidget::readSerial);

    timer.setInterval(5000);  // 5 seconds
    connect(&timer, &QTimer::timeout, this, &MeteoWidget::refreshLatest);
    timer.start();
}

void MeteoWidget::readSerial()
{
    if (!serial.isOpen()) return;

    buffer += serial.readAll();

    while (buffer.contains("\n")) {
        QString line = buffer.left(buffer.indexOf("\n")).trimmed();
        buffer.remove(0, buffer.indexOf("\n") + 1);

        if (!line.contains(",")) continue;

        QStringList parts = line.split(",");
        if (parts.size() != 2) continue;

        bool ok1, ok2;
        double t = parts[0].toDouble(&ok1);
        double h = parts[1].toDouble(&ok2);

        if (!ok1 || !ok2) {
            if (debugMode) qDebug() << "Invalid data:" << line;
            continue;
        }

        insertIntoDatabase(t, h);
        updateDisplay(t, h);
    }
}

void MeteoWidget::updateDisplay(double t, double h)
{
    // Skip update if change is too small
    if (hasValidData &&
        qAbs(t - lastTemperature) < 0.05 &&
        qAbs(h - lastHumidity) < 0.05) {
        return;
    }

    lastTemperature = t;
    lastHumidity = h;
    hasValidData = true;

    // Update text
    tempLabel->setText(QString("🌡 %1°C").arg(t, 0, 'f', 1));
    humLabel->setText(QString("💧 %1%").arg(h, 0, 'f', 0));

    // Update colors
    updateLabelColors(t, h);

    // Update tooltips
    tempLabel->setToolTip(QString("Température: %1°C").arg(t, 0, 'f', 1));
    humLabel->setToolTip(QString("Humidité: %1%").arg(h, 0, 'f', 1));
}

void MeteoWidget::updateLabelColors(double t, double h)
{
    // Temperature color
    QString tempColor;
    if (t > 30) {
        tempColor = "#C0392B";
    } else if (t < 15) {
        tempColor = "#3498DB";
    } else {
        tempColor = "#27AE60";
    }

    // Humidity color
    QString humColor;
    if (h > 70) {
        humColor = "#8E44AD";
    } else if (h < 30) {
        humColor = "#E67E22";
    } else {
        humColor = "#2980B9";
    }

    // Apply styles
    tempLabel->setStyleSheet(QString(
                                 "QLabel {"
                                 "    font-size: 13px; "
                                 "    font-weight: bold; "
                                 "    color: %1; "
                                 "    padding: 2px 5px; "
                                 "    background-color: rgba(%2, %3, %4, 0.1); "
                                 "    border-radius: 3px; "
                                 "}"
                                 ).arg(tempColor)
                                 .arg(QColor(tempColor).red())
                                 .arg(QColor(tempColor).green())
                                 .arg(QColor(tempColor).blue()));

    humLabel->setStyleSheet(QString(
                                "QLabel {"
                                "    font-size: 13px; "
                                "    font-weight: bold; "
                                "    color: %1; "
                                "    padding: 2px 5px; "
                                "    background-color: rgba(%2, %3, %4, 0.1); "
                                "    border-radius: 3px; "
                                "}"
                                ).arg(humColor)
                                .arg(QColor(humColor).red())
                                .arg(QColor(humColor).green())
                                .arg(QColor(humColor).blue()));
}

void MeteoWidget::refreshLatest()
{
    if (hasValidData) return;  // Skip if we have fresh data

    QSqlQuery q("SELECT temperature, humidity FROM METEO "
                "ORDER BY ID DESC FETCH FIRST 1 ROWS ONLY");

    if (q.next()) {
        double t = q.value(0).toDouble();
        double h = q.value(1).toDouble();

        if (!hasValidData ||
            qAbs(t - lastTemperature) > 1.0 ||
            qAbs(h - lastHumidity) > 5.0) {
            updateDisplay(t, h);
        }
    } else if (!hasValidData) {
        tempLabel->setText("🌡 -- °C");
        humLabel->setText("💧 -- %");
    }
}

void MeteoWidget::insertIntoDatabase(double t, double h)
{
    QSqlQuery q;
    q.prepare("INSERT INTO METEO (TEMPERATURE, HUMIDITY, DATE_MESURE) "
              "VALUES (:t, :h, SYSDATE)");

    q.bindValue(":t", t);
    q.bindValue(":h", h);

    if (!q.exec()) {
        if (debugMode) qDebug() << "DB error:" << q.lastError().text();
    }
}

QPair<double, double> MeteoWidget::getCurrentValues() const
{
    return qMakePair(lastTemperature, lastHumidity);
}

bool MeteoWidget::isConnected() const
{
    return serial.isOpen();
}
