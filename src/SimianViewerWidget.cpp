#include "SimianViewerWidget.h"

#include <QResource>

SimianViewerCommunicationObject::SimianViewerCommunicationObject(SimianViewerWidget *parent) : _parent(parent)
{
}

void SimianViewerCommunicationObject::js_passClusterToQt(QVariant data)
{
    _parent->js_passClusterToQt(data.toString().toStdString());
}

void SimianViewerCommunicationObject::js_removeSelectionFromScatterplot(QVariant data)
{
    _parent->js_removeSelectionFromScatterplot(data.toString().toStdString());
}

SimianViewerWidget::SimianViewerWidget() : loaded(false)
{
    Q_INIT_RESOURCE(simian_viewer_resources);
    _communicationObject = new SimianViewerCommunicationObject(this);
    init(_communicationObject);
}

SimianViewerWidget::~SimianViewerWidget() = default;

void SimianViewerWidget::addDataOption(const QString option)
{
    if (loaded)
    {
        emit _communicationObject->qt_addAvailableData(option);
        return;
    }

    // The page cannot receive bridge calls until its web channel is ready.
    dataOptionBuffer.append(option);
}

void SimianViewerWidget::setData(std::string visDataContent)
{
    emit _communicationObject->qt_setData(QString(visDataContent.c_str()));
}

void SimianViewerWidget::setClusters(QStringList visClusterContent)
{
    // The page expects a single object keyed by each selected cluster's index.
    std::string jsonObject = "[{";
    for (int index = 0; index < visClusterContent.size(); ++index)
    {
        if (index > 0)
            jsonObject += ',';

        jsonObject.push_back('"');
        jsonObject += std::to_string(index);
        jsonObject += "\":\"";
        jsonObject += visClusterContent[index].toStdString();
        jsonObject += '"';
    }
    jsonObject += "}]";

    emit _communicationObject->qt_setClusters(QString::fromStdString(jsonObject));
}

void SimianViewerWidget::setColor(QString visColorContent)
{
    emit _communicationObject->qt_setColor(visColorContent);
}

void SimianViewerWidget::histChart(QString visColorContent)
{
    emit _communicationObject->qt_histChart(visColorContent);
}

void SimianViewerWidget::showFullHeatmap(QString visColorContent)
{
    emit _communicationObject->qt_showFullHeatmap(visColorContent);
}

void SimianViewerWidget::updateSelectionColor(QString visColorContent)
{
    emit _communicationObject->qt_updateSelectionColor(visColorContent);
}

void SimianViewerWidget::borderSelectedCrossspeciesCluster(QString visColorContent)
{
    emit _communicationObject->qt_borderSelectedCrossspeciesCluster(visColorContent);
}

void SimianViewerWidget::inspeciesClusterCounts(QString visCountClusterContent)
{
    emit _communicationObject->qt_inspeciesClusterCounts(visCountClusterContent);
}

void SimianViewerWidget::setRangeValue(QString visRangeValueContent)
{
    emit _communicationObject->qt_setRangeValue(visRangeValueContent);
}

void SimianViewerWidget::initWebPage()
{
    loaded = true;

    for (const QString &option : dataOptionBuffer)
        emit _communicationObject->qt_addAvailableData(option);

    dataOptionBuffer.clear();
    emit widgetInitialized();
}

void SimianViewerWidget::js_passClusterToQt(std::string clusterName)
{
    emit passClusterToQt(clusterName);
}

void SimianViewerWidget::js_removeSelectionFromScatterplot(std::string clusterName)
{
    emit removeSelectionFromScatterplot(clusterName);
}
