#pragma once

#include "Common/SimianOptionsAction.h"
#include "SimianViewerWidget.h"
#include <ViewPlugin.h>
#include <string>

using namespace mv::plugin;

/** Main view plugin that hosts the Simian web visualization. */
class SimianViewerPlugin : public ViewPlugin
{
    Q_OBJECT

  public:
    explicit SimianViewerPlugin(const PluginFactory *factory);
    ~SimianViewerPlugin() override;

    void init() override;
    void onDataEvent(mv::DatasetEvent *dataEvent);

    mv::CoreInterface *getCore()
    {
        return _core;
    }
    SimianViewerWidget &getSimianViewerWidget()
    {
        return _simian_viewer;
    }
    SimianOptionsAction &getSimianOptionsAction()
    {
        return _simianOptionsAction;
    }

    /** Restore the plugin and its options from a saved project. */
    void fromVariantMap(const QVariantMap &variantMap) override;

    /** Serialize the plugin and its options into a project. */
    QVariantMap toVariantMap() const override;

  private:
    void publishCluster(std::string clusterName);
    void removeSelectionFromScatterplot(std::string clusterName);

    /** Embedded web visualization for the Simian view. */
    SimianViewerWidget _simian_viewer;
    SimianOptionsAction _simianOptionsAction;
    mv::EventListener _eventListener;
};

/** Factory used by ManiVault to create Simian viewer instances. */
class SimianViewerPluginFactory : public ViewPluginFactory
{
    Q_INTERFACES(mv::plugin::ViewPluginFactory mv::plugin::PluginFactory)
    Q_OBJECT
    Q_PLUGIN_METADATA(IID "nl.tudelft.SimianViewerPlugin" FILE "SimianViewerPlugin.json")

  public:
    SimianViewerPluginFactory();
    ~SimianViewerPluginFactory() override = default;

    ViewPlugin *produce() override;
    mv::DataTypes supportedDataTypes() const override;

    /** Return actions for datasets that can be opened in this view. */
    PluginTriggerActions getPluginTriggerActions(const mv::Datasets &datasets) const override;
};
