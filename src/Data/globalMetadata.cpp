#include "globalMetadata.h"

#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTextStream>

#include <iostream>
#include <sstream>
#include <utility>

FetchMetaData::FetchMetaData() = default;

void FetchMetaData::getData(std::vector<std::vector<std::string>> *simianData)
{
    QFile file(QStringLiteral(":/simian_viewer/fullDataSimian.csv"));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        std::cout << "Could not open the file\n";
        return;
    }

    QTextStream input(&file);
    input.readLine(); // The first row contains the CSV column names.

    QString line = input.readLine();
    while (!line.isNull())
    {
        if (!line.isEmpty())
        {
            std::vector<std::string> row;
            std::stringstream rowStream(line.toStdString());
            std::string value;
            while (std::getline(rowStream, value, ','))
                row.push_back(value);

            simianData->push_back(std::move(row));
        }

        line = input.readLine();
    }
}

void FetchMetaData::getGeneExpressionData(QVariantMap *geneExpressionFinalData)
{
    QFile file(QStringLiteral(":/simian_viewer/GeneExpression.json"));
    if (!file.open(QIODevice::ReadOnly))
    {
        std::cout << "Could not open the file\n";
        return;
    }

    QTextStream input(&file);
    const QByteArray jsonBytes = input.readAll().toLocal8Bit();
    const QJsonDocument document = QJsonDocument::fromJson(jsonBytes);
    if (document.isNull())
    {
        std::cout << "Failed to create JSON doc.\n";
        return;
    }
    if (!document.isObject())
    {
        std::cout << "JSON is not an object.\n";
        return;
    }

    const QJsonObject object = document.object();
    if (object.isEmpty())
    {
        std::cout << "JSON object is empty.\n";
        return;
    }

    *geneExpressionFinalData = object.toVariantMap();
}
