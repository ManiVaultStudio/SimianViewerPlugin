#pragma once

#include "widgets/WebWidget.h"
#include <QList>
#include <QString>
#include <QStringList>
#include <QVariant>
#include <string>

class SimianViewerWidget;

/** Receives JavaScript calls and exposes Qt signals to the embedded page. */
class SimianViewerCommunicationObject : public mv::gui::WebCommunicationObject
{
    Q_OBJECT

  public:
    explicit SimianViewerCommunicationObject(SimianViewerWidget *parent);

  signals:
    void qt_setData(QString data);
    void qt_setClusters(QString data);
    void qt_setColor(QString data);
    void qt_histChart(QString data);
    void qt_showFullHeatmap(QString data);
    void qt_updateSelectionColor(QString data);
    void qt_borderSelectedCrossspeciesCluster(QString data);
    void qt_inspeciesClusterCounts(QString data);
    void qt_setRangeValue(QString data);
    void qt_addAvailableData(QString name);

  public slots:
    void js_passClusterToQt(QVariant data);
    void js_removeSelectionFromScatterplot(QVariant data);

  private:
    SimianViewerWidget *_parent;
};

/** Qt web widget that bridges the Simian page and plugin actions. */
class SimianViewerWidget : public mv::gui::WebWidget
{
    Q_OBJECT

  public:
    SimianViewerWidget();
    ~SimianViewerWidget() override;

    void addDataOption(const QString option);
    void setData(std::string visDataContent);
    void setClusters(QStringList visClusterContent);
    void setColor(QString visColorContent);
    void histChart(QString visColorContent);
    void showFullHeatmap(QString visColorContent);
    void updateSelectionColor(QString visColorContent);
    void borderSelectedCrossspeciesCluster(QString visColorContent);
    void inspeciesClusterCounts(QString visCountClusterContent);
    void setRangeValue(QString visRangeValueContent);

  signals:
    void widgetInitialized();
    void passClusterToQt(std::string clusterName);
    void removeSelectionFromScatterplot(std::string clusterName);

  public:
    void js_passClusterToQt(std::string clusterName);
    void js_removeSelectionFromScatterplot(std::string clusterName);

  private slots:
    void initWebPage() override;

  private:
    SimianViewerCommunicationObject *_communicationObject;

    /** Whether the web view is ready to receive bridge calls. */
    bool loaded;
    /** Options queued until the web view has initialized. */
    QList<QString> dataOptionBuffer;
};
