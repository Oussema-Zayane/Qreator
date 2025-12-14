#ifndef PDFEXPORTER_H
#define PDFEXPORTER_H

#include <QObject>
#include <QString>
#include <QSqlQuery>

class PdfExporter : public QObject
{
    Q_OBJECT

public:
    explicit PdfExporter(QObject *parent = nullptr);

    // Méthodes existantes
    bool exportClientsToPdf(const QString &fileName);
    bool exportEquipementsToPdf(const QString& filename);
    QString createEquipementsPdfHtml();

    // NOUVELLES MÉTHODES POUR EMPLOYÉS (comme équipement)
    bool exportEmployesToPdf(const QString &fileName);        // AJOUTER CETTE LIGNE
    QString createEmployesPdfHtml();                          // AJOUTER CETTE LIGNE

private:
    QString createClientsPdfHtml();
    bool creerPdfVide(const QString &fileName, const QString &message);
    bool creerPdfEmployesVide(const QString &fileName, const QString &message);  // AJOUTER CETTE LIGNE
};

#endif // PDFEXPORTER_H
