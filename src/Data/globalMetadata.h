#pragma once

#include <QVariantMap>

#include <string>
#include <vector>

/** Loads the packaged metadata datasets used by the Simian options. */
class FetchMetaData
{
  public:
    FetchMetaData();

    /** Append CSV rows, excluding the header, to simianData. */
    void getData(std::vector<std::vector<std::string>> *simianData);

    /** Load the gene-expression JSON object into a QVariant map. */
    void getGeneExpressionData(QVariantMap *geneExpressionFinalData);
};
