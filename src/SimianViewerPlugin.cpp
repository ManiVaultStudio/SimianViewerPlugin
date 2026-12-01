#include "SimianViewerPlugin.h"

#include "ClusterData/ClusterData.h"
#include "PointData/PointData.h"
#include "event/Event.h"
#include <QApplication>
#include <QDebug>
#include <QDesktopServices>
#include <QFile>
#include <QHBoxLayout>
#include <QMainWindow>
#include <QMenu>
#include <QMenuBar>
#include <QStandardPaths>
#include <QUrl>
#include <QVBoxLayout>
#include <actions/PluginTriggerAction.h>

#include <functional>

using namespace mv;

namespace
{
QMenu *findHelpMenu()
{
    for (QWidget *widget : qApp->topLevelWidgets())
    {
        auto *mainWindow = qobject_cast<QMainWindow *>(widget);
        if (!mainWindow)
            continue;

        for (QAction *action : mainWindow->menuBar()->actions())
        {
            if (action->text() == QStringLiteral("Help"))
                return QMenu::menuInAction(action);
        }
    }

    return nullptr;
}
} // namespace

SimianViewerPlugin::SimianViewerPlugin(const PluginFactory *factory)
    : ViewPlugin(factory), _simian_viewer(), _simianOptionsAction(*this, _core)
{
    setSerializationName("SimianViewer");
}

SimianViewerPlugin::~SimianViewerPlugin() = default;

void SimianViewerPlugin::init()
{
    // Initialize the options after the embedded page has registered its JS bridge.
    connect(&_simian_viewer, &SimianViewerWidget::widgetInitialized, &_simianOptionsAction,
            &SimianOptionsAction::initLoader);
    connect(&projects(), &AbstractProjectManager::projectOpened, &_simianOptionsAction,
            &SimianOptionsAction::triggerDEMethod);

    _simian_viewer.setPage(":/simian_viewer/simian_viewer/simian_viewer.html", "qrc:/simian_viewer/simian_viewer/");
    _simian_viewer.setContentsMargins(0, 0, 0, 0);
    _simian_viewer.layout()->setContentsMargins(0, 0, 0, 0);

    connect(&_simian_viewer, &SimianViewerWidget::passClusterToQt, this, &SimianViewerPlugin::publishCluster);
    connect(&_simian_viewer, &SimianViewerWidget::removeSelectionFromScatterplot, this,
            &SimianViewerPlugin::removeSelectionFromScatterplot);

    // Cluster selection events are forwarded to the web visualization.
    _eventListener.addSupportedEventType(static_cast<std::uint32_t>(EventType::DatasetDataSelectionChanged));
    _eventListener.registerDataEventByType(ClusterType,
                                           std::bind(&SimianViewerPlugin::onDataEvent, this, std::placeholders::_1));

    auto *toolbarLayout = new QHBoxLayout();
    toolbarLayout->setContentsMargins(4, 4, 4, 4);
    toolbarLayout->setSpacing(0);
    toolbarLayout->addWidget(_simianOptionsAction.getOptionsHolder().createWidget(&getWidget()));
    toolbarLayout->addStretch(1);

    auto *layout = new QVBoxLayout();
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addLayout(toolbarLayout);
    layout->addWidget(&_simian_viewer, 1);
    getWidget().setLayout(layout);
}

void SimianViewerPlugin::onDataEvent(mv::DatasetEvent *dataEvent)
{
    if (dataEvent->getType() != EventType::DatasetDataSelectionChanged)
        return;

    auto *selectionChangedEvent = static_cast<DatasetDataSelectionChangedEvent *>(dataEvent);
    const auto clusterDataset = mv::data().getDataset<Clusters>(selectionChangedEvent->getDataset()->getId());
    _simian_viewer.setClusters(clusterDataset->getSelectionNames());
}

void SimianViewerPlugin::fromVariantMap(const QVariantMap &variantMap)
{
    ViewPlugin::fromVariantMap(variantMap);
    _simianOptionsAction.fromParentVariantMap(variantMap);
}

QVariantMap SimianViewerPlugin::toVariantMap() const
{
    auto variantMap = ViewPlugin::toVariantMap();
    _simianOptionsAction.insertIntoVariantMap(variantMap);
    return variantMap;
}

void SimianViewerPlugin::publishCluster(std::string clusterName)
{
    if (!clusterName.empty())
    {
        _simianOptionsAction.getLinkerSettingHolder().getSelectedCrossspeciescluster().setString(
            QString::fromStdString(clusterName));
    }
}

void SimianViewerPlugin::removeSelectionFromScatterplot(std::string clusterName)
{
    if (clusterName.empty())
    {
        _simianOptionsAction.getLinkerSettingHolder().getSelectedCrossspeciescluster().setString(
            QString::fromStdString(clusterName));
    }
}

SimianViewerPluginFactory::SimianViewerPluginFactory() : ViewPluginFactory()
{
    setIconByName("chart-area");
}

ViewPlugin *SimianViewerPluginFactory::produce()
{
    static bool documentationActionAdded = false;

    if (!documentationActionAdded)
    {
        if (QMenu *helpMenu = findHelpMenu())
        {
            auto *documentation = new TriggerAction(this, "Simian Viewer documentation");
            documentation->setIcon(mv::util::StyledIcon("file-pdf"));

            connect(documentation, &QAction::triggered, this, [](bool) {
                const QString temporaryFileName =
                    QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/SimianViewerDoc.pdf";

                QFile temporaryFile(temporaryFileName);
                if (temporaryFile.isOpen())
                    temporaryFile.close();

                if (temporaryFile.permissions() & QFile::ReadOwner)
                    temporaryFile.setPermissions(QFile::WriteOwner);

                if (temporaryFile.exists() && !temporaryFile.remove())
                {
                    qDebug() << "Failed to remove existing temporary file.";
                    return;
                }

                if (!QFile::copy(":/simian_viewer/SimianViewerDocumentation.pdf", temporaryFileName))
                {
                    qDebug() << "Failed to create temporary documentation file.";
                    return;
                }

                QDesktopServices::openUrl(QUrl::fromLocalFile(temporaryFileName));
            });

            helpMenu->addAction(documentation);
            documentationActionAdded = true;
        }
    }

    return new SimianViewerPlugin(this);
}

mv::DataTypes SimianViewerPluginFactory::supportedDataTypes() const
{
    return {};
}

mv::gui::PluginTriggerActions SimianViewerPluginFactory::getPluginTriggerActions(const mv::Datasets &datasets) const
{
    mv::gui::PluginTriggerActions actions;

    if (!PluginFactory::areAllDatasetsOfTheSameType(datasets, PointType) || datasets.isEmpty() ||
        datasets.first()->getDataType() != PointType)
    {
        return actions;
    }

    const auto getInstance = [this]() -> SimianViewerPlugin * {
        return dynamic_cast<SimianViewerPlugin *>(plugins().requestViewPlugin(getKind()));
    };

    auto *action = new PluginTriggerAction(const_cast<SimianViewerPluginFactory *>(this), this, "Simian viewer",
                                           "Load dataset in Simian viewer", mv::util::StyledIcon("chart-area"),
                                           [getInstance, datasets](PluginTriggerAction &) {
                                               for (const auto &dataset : datasets)
                                                   getInstance()->loadData(Datasets({dataset}));
                                           });

    actions << action;
    return actions;
}
