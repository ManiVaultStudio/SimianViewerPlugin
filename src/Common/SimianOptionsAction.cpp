#include "SimianOptionsAction.h"
#include "../Data/globalMetadata.h"
#include "SimianViewerPlugin.h"
#include "QtTooltipKit.h"

#include <QColor>
#include <QIcon>
#include <QMetaType>
#include <QPainter>
#include <QPen>
#include <QPixmap>
#include <QSize>
#include <QStringMatcher>
#include <QVariant>

#include <functional>
#include <string>
#include <vector>

using namespace mv;
using namespace mv::gui;

SimianOptionsAction::SimianOptionsAction(SimianViewerPlugin &simianViewerPlugin, mv::CoreInterface *core)
    : WidgetAction(&simianViewerPlugin, "simianViewerPlugin"), _simianViewerPlugin(simianViewerPlugin), _core(core),
      _species1SelectAction(this, "Species1(X-axis)"), _species2SelectAction(this, "Species2(Y-axis)"),
      _neighborhoodAction(this, "Neighborhood"), _scatterplotColorControlAction(this, "Scatterplot color control"),

      _optionsHolder(*this), _visSettingHolder(*this), _linkerSettingHolder(*this), _isStarted(false),
      _histBarAction(this, "Cell counts")

{
    setText("Settings");
    setSerializationName("SimianSettings");
    _species1SelectAction.setSerializationName("Species1(X-axis)");
    _species2SelectAction.setSerializationName("Species2(Y-axis)");
    _neighborhoodAction.setSerializationName("Neighborhood");
    _scatterplotColorControlAction.setSerializationName("Scatterplot color");
    _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().setSerializationName("Cross-species cluster dataset1");
    _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().setSerializationName("Cross-species  cluster dataset2");
    _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().setSerializationName(
        "Scatterplot color linker species1");
    _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().setSerializationName(
        "Scatterplot color linker species2");
    _linkerSettingHolder.getSpeciesEmbedding1LinkerAction().setSerializationName("Embedding dataset1");
    _linkerSettingHolder.getSpeciesEmbedding2LinkerAction().setSerializationName("Embedding dataset2");
    _linkerSettingHolder.getSpecies1DEStatsLinkerAction().setSerializationName("DEStats dataset1");
    _linkerSettingHolder.getSpecies2DEStatsLinkerAction().setSerializationName("DEStats dataset2");

    _linkerSettingHolder.getSmartSeqDataset1Action().setSerializationName("SmartSeq dataset1");
    _linkerSettingHolder.getSmartSeqDataset2Action().setSerializationName("SmartSeq dataset2");

    _linkerSettingHolder.getInSpecies1DatasetLinkerAction().setSerializationName("In-species  cluster dataset1");
    _linkerSettingHolder.getInSpecies2DatasetLinkerAction().setSerializationName("In-species  cluster dataset2");
    _linkerSettingHolder.getInSpecies1HeatMapCellAction().setSerializationName("Link in-species1 heatmap cell");
    _linkerSettingHolder.getInSpecies2HeatMapCellAction().setSerializationName("Link in-species2 heatmap cell");
    _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSerializationName("Link cross-species1 heatmap cell");
    _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSerializationName("Link cross-species2 heatmap cell");
    _linkerSettingHolder.getmodifyDifferentialExpressionAutoUpdateAction().setSerializationName(
        "Automatic Update Switch");
    _linkerSettingHolder.getRemoveLinkingOptionMenuFromUIAction().setSerializationName("Remove linking option");
    _linkerSettingHolder.getSpecies1Name().setSerializationName("Species1Name");
    _linkerSettingHolder.getSpecies2Name().setSerializationName("Species2Name");
    _linkerSettingHolder.getSelectedCrossspeciescluster().setSerializationName("Selected CrossSpecies Cluster");
    _linkerSettingHolder.getGeneExpressionDatasetVariant().setSerializationName("Gene Expression Variant");
    _linkerSettingHolder.getCommandAction().setSerializationName("Command Action Variant");

    _linkerSettingHolder.getSelectedCrossSpeciesNameList().setSerializationName("Selected Cross Species Name List");
    _linkerSettingHolder.getHarHcondelCountString().setSerializationName("Har-Hcondel Count String");
    _visSettingHolder.getColorMapAction().setSerializationName("Color map");

    _visSettingHolder.getPluginVisibilityAction().setSerializationName("PairwiseORMultiSpeciesComparison");
    _visSettingHolder.getFullHeatmapAction().setSerializationName("Full distancemap");
    _visSettingHolder.getSelectionColorAction().setSerializationName("Selection color");
    _histBarAction.setSerializationName("Cell counts");

    _species1SelectAction.setIconByName("globe");
    qttooltipkit::set(_species1SelectAction, tr("Species on the X axis"),
        tr("Choose the first species shown in the cross-species comparison."));
    _species2SelectAction.setIconByName("globe");
    qttooltipkit::set(_species2SelectAction, tr("Species on the Y axis"),
        tr("Choose the second species shown in the cross-species comparison."));
    _neighborhoodAction.setIconByName("users");
    qttooltipkit::set(_neighborhoodAction, tr("Cell neighborhood"),
        tr("Choose the cell neighborhood used to find linked cluster and expression data."));
    _scatterplotColorControlAction.setIconByName("palette");
    qttooltipkit::set(_scatterplotColorControlAction, tr("Scatterplot color"),
        tr("Choose which linked cluster or numeric field colors the scatterplots."));
    qttooltipkit::set(_visSettingHolder.getPluginVisibilityAction(), tr("Comparison layout"),
        tr("Choose pairwise or multi-species comparison layout."));
    qttooltipkit::set(_visSettingHolder.getFullHeatmapAction(), tr("Full distance map"),
        tr("Show the full distance map rather than only the current comparison."));
    qttooltipkit::set(_visSettingHolder.getColorMapAction(), tr("Numeric color scale"),
        tr("Choose the color gradient used for numeric scatterplot values."));
    _visSettingHolder.getSelectionColorAction().setIconByName("highlighter");
    qttooltipkit::set(_visSettingHolder.getSelectionColorAction(), tr("Selection color"),
        tr("Choose the color used to highlight selected cells and clusters."));
    _linkerSettingHolder.getSpecies1DEStatsLinkerAction().setIconByName("database");
    qttooltipkit::set(_linkerSettingHolder.getSpecies1DEStatsLinkerAction(), tr("Species 1 statistics"),
        tr("Link the differential-expression dataset used for the first species."));
    _linkerSettingHolder.getSpecies2DEStatsLinkerAction().setIconByName("database");
    qttooltipkit::set(_linkerSettingHolder.getSpecies2DEStatsLinkerAction(), tr("Species 2 statistics"),
        tr("Link the differential-expression dataset used for the second species."));
    _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().setIconByName("layer-group");
    qttooltipkit::set(_linkerSettingHolder.getCrossSpecies1DatasetLinkerAction(), tr("Species 1 cross-species clusters"),
        tr("Link the cross-species cluster labels for the first species."));
    _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().setIconByName("layer-group");
    qttooltipkit::set(_linkerSettingHolder.getCrossSpecies2DatasetLinkerAction(), tr("Species 2 cross-species clusters"),
        tr("Link the cross-species cluster labels for the second species."));

    _linkerSettingHolder.getSpecies1DEStatsLinkerAction().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool {
            if (dataset->getDataType() == PointType)
            {
                std::string str1 = dataset->getGuiName().toStdString();
                std::string str2 = "DE_Statistics";

                if (strstr(str1.c_str(), str2.c_str()))
                    return true;
            }

            return false;
        });

    _linkerSettingHolder.getSpecies2DEStatsLinkerAction().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool {
            if (dataset->getDataType() == PointType)
            {
                std::string str1 = dataset->getGuiName().toStdString();
                std::string str2 = "DE_Statistics";

                if (strstr(str1.c_str(), str2.c_str()))
                    return true;
            }

            return false;
        });

    _linkerSettingHolder.getSpeciesEmbedding1LinkerAction().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool {
            if (dataset->getDataType() == PointType)
            {
                std::string str1 = dataset->getGuiName().toStdString();
                std::string str2 = "embedding";

                if (strstr(str1.c_str(), str2.c_str()))
                    return true;
            }

            return false;
        });

    _linkerSettingHolder.getSpeciesEmbedding2LinkerAction().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool {
            if (dataset->getDataType() == PointType)
            {
                std::string str1 = dataset->getGuiName().toStdString();
                std::string str2 = "embedding";

                if (strstr(str1.c_str(), str2.c_str()))
                    return true;
            }

            return false;
        });

    _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool {
            if (dataset->getDataType() == ClusterType)
            {
                std::string str1 = dataset->getGuiName().toStdString();
                std::string str2 = "cluster";
                if (strstr(str1.c_str(), str2.c_str()))
                {
                    std::string str3 = "cross";
                    if (strstr(str1.c_str(), str3.c_str()))
                        return true;
                }
            }

            return false;
        });

    _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool {
            if (dataset->getDataType() == ClusterType)
            {
                std::string str1 = dataset->getGuiName().toStdString();
                std::string str2 = "cluster";
                if (strstr(str1.c_str(), str2.c_str()))
                {
                    std::string str3 = "cross";
                    if (strstr(str1.c_str(), str3.c_str()))
                        return true;
                }
            }

            return false;
        });

    _linkerSettingHolder.getInSpecies1DatasetLinkerAction().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool {
            if (dataset->getDataType() == ClusterType)
            {
                std::string str1 = dataset->getGuiName().toStdString();
                std::string str2 = "cluster";
                if (strstr(str1.c_str(), str2.c_str()))
                {
                    std::string str3 = "cross";
                    if (strstr(str1.c_str(), str3.c_str()))
                    {
                    }
                    else
                        return true;
                }
            }

            return false;
        });

    _linkerSettingHolder.getInSpecies2DatasetLinkerAction().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool {
            if (dataset->getDataType() == ClusterType)
            {
                std::string str1 = dataset->getGuiName().toStdString();
                std::string str2 = "cluster";
                if (strstr(str1.c_str(), str2.c_str()))
                {
                    std::string str3 = "cross";
                    if (strstr(str1.c_str(), str3.c_str()))
                    {
                    }
                    else
                    {
                        return true;
                    }
                }
            }

            return false;
        });

    _linkerSettingHolder.getSmartSeqDataset1Action().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool {
            if (dataset->getDataType() == ClusterType)
            {
                std::string str1 = dataset->getGuiName().toStdString();
                std::string str2 = "-SmartSeq-cluster";
                if (strstr(str1.c_str(), str2.c_str()))
                    return true;
            }

            return false;
        });

    _linkerSettingHolder.getSmartSeqDataset2Action().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool {
            if (dataset->getDataType() == ClusterType)
            {
                std::string str1 = dataset->getGuiName().toStdString();
                std::string str2 = "-SmartSeq-cluster";
                if (strstr(str1.c_str(), str2.c_str()))
                    return true;
            }

            return false;
        });

    _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool { return true; });

    _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().setFilterFunction(
        [this](const Dataset<DatasetImpl> &dataset) -> bool { return true; });

    _eventListener.addSupportedEventType(static_cast<std::uint32_t>(EventType::DatasetAdded));
    _eventListener.addSupportedEventType(static_cast<std::uint32_t>(EventType::DatasetRemoved));
    _eventListener.addSupportedEventType(static_cast<std::uint32_t>(EventType::DatasetChildAdded));
    _eventListener.addSupportedEventType(static_cast<std::uint32_t>(EventType::DatasetChildRemoved));
    _eventListener.addSupportedEventType(static_cast<std::uint32_t>(EventType::DatasetDataChanged));
    _eventListener.registerDataEventByType(PointType,
                                           std::bind(&SimianOptionsAction::onDataEvent, this, std::placeholders::_1));

    _metaData = new FetchMetaData();
    _metaData->getData(&_simianData);
    _metaData->getGeneExpressionData(&_geneExpressionData);
    _species1SelectAction.setDefaultWidgetFlags(OptionAction::ComboBox);
    _species1SelectAction.initialize(QStringList({"human", "chimp", "gorilla", "rhesus", "marmoset"}), "chimp");
    _species2SelectAction.setDefaultWidgetFlags(OptionAction::ComboBox);
    _species2SelectAction.initialize(QStringList({"human", "gorilla", "rhesus", "marmoset"}), "human");
    _visSettingHolder.getPluginVisibilityAction().initialize(QStringList({"pairwise", "multi"}), "multi");
    _linkerSettingHolder.getInSpecies1HeatMapCellAction().setDefaultWidgetFlags(OptionAction::ComboBox);

    _linkerSettingHolder.getInSpecies2HeatMapCellAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _visSettingHolder.getColorMapAction().initialize("Black to white");
    _visSettingHolder.setConfigurationFlag(WidgetAction::ConfigurationFlag::ForceCollapsedInGroup);
    _visSettingHolder.setConfigurationFlag(WidgetAction::ConfigurationFlag::NoLabelInGroup);
    _neighborhoodAction.setDefaultWidgetFlags(OptionAction::ComboBox);
    _neighborhoodAction.initialize(
        QStringList({"Non-neuronal cells", "IT-projecting excitatory", "Non-IT-projecting excitatory",
                     "CGE-derived inhibitory", "MGE-derived inhibitory"}),
        "CGE-derived inhibitory");
    QStringList defaultTotalValues = QStringList({" ",
                                                  "exc",
                                                  "glia",
                                                  "inh",
                                                  "Astro_2",
                                                  "Astro_3",
                                                  "Astro_4",
                                                  "Chandelier_1",
                                                  "Chandelier_2",
                                                  "Endo_1",
                                                  "Endo_2",
                                                  "L2/3 IT_1",
                                                  "L2/3 IT_2",
                                                  "L2/3 IT_3",
                                                  "L2/3 IT_4",
                                                  "L4 IT_1",
                                                  "L4 IT_2",
                                                  "L4 IT_3",
                                                  "L4 IT_4",
                                                  "L4 IT_5",
                                                  "L5 ET_1",
                                                  "L5 ET_2",
                                                  "L5 ET_3",
                                                  "L5 ET_4",
                                                  "L5 IT_1",
                                                  "L5 IT_2",
                                                  "L5 IT_3",
                                                  "L5/6 NP_1",
                                                  "L5/6 NP_2",
                                                  "L5/6 NP_3",
                                                  "L5/6 NP_4",
                                                  "L6 CT_1",
                                                  "L6 CT_2",
                                                  "L6 IT Car3_1",
                                                  "L6 IT Car3_2",
                                                  "L6 IT Car3_3",
                                                  "L6 IT_1",
                                                  "L6 IT_2",
                                                  "L6 IT_3",
                                                  "L6b_1",
                                                  "L6b_2",
                                                  "L6b_3",
                                                  "L6b_4",
                                                  "L6b_5",
                                                  "L6b_6",
                                                  "Lamp5_1",
                                                  "Lamp5_2",
                                                  "Lamp5_Lhx6_1",
                                                  "Lamp5_Lhx6_2",
                                                  "Micro-PVM_1",
                                                  "Micro-PVM_2",
                                                  "Micro-PVM_3",
                                                  "OPC_1",
                                                  "OPC_2",
                                                  "OPC_3",
                                                  "Oligo_1",
                                                  "Pax6_1",
                                                  "Pax6_2",
                                                  "Pax6_3",
                                                  "Pax6_4",
                                                  "Pvalb_1",
                                                  "Pvalb_2",
                                                  "Pvalb_3",
                                                  "Pvalb_4",
                                                  "Pvalb_5",
                                                  "Pvalb_6",
                                                  "Pvalb_7",
                                                  "Pvalb_8",
                                                  "Sncg_1",
                                                  "Sncg_2",
                                                  "Sncg_3",
                                                  "Sncg_4",
                                                  "Sncg_5",
                                                  "Sncg_6",
                                                  "Sncg_7",
                                                  "Sst Chodl_1",
                                                  "Sst Chodl_2",
                                                  "Sst Chodl_3",
                                                  "Sst_1",
                                                  "Sst_10",
                                                  "Sst_11",
                                                  "Sst_12",
                                                  "Sst_13",
                                                  "Sst_14",
                                                  "Sst_15",
                                                  "Sst_16",
                                                  "Sst_17",
                                                  "Sst_18",
                                                  "Sst_2",
                                                  "Sst_3",
                                                  "Sst_4",
                                                  "Sst_5",
                                                  "Sst_6",
                                                  "Sst_7",
                                                  "Sst_8",
                                                  "Sst_9",
                                                  "VLMC_1",
                                                  "VLMC_2",
                                                  "VLMC_3",
                                                  "VLMC_4",
                                                  "Vip_1",
                                                  "Vip_10",
                                                  "Vip_11",
                                                  "Vip_12",
                                                  "Vip_13",
                                                  "Vip_14",
                                                  "Vip_15",
                                                  "Vip_16",
                                                  "Vip_17",
                                                  "Vip_2",
                                                  "Vip_3",
                                                  "Vip_4",
                                                  "Vip_5",
                                                  "Vip_6",
                                                  "Vip_7",
                                                  "Vip_8",
                                                  "Vip_9",
                                                  "Astro_5",
                                                  "L2/3 IT_10",
                                                  "L2/3 IT_11",
                                                  "L2/3 IT_12",
                                                  "L2/3 IT_13",
                                                  "L2/3 IT_5",
                                                  "L2/3 IT_6",
                                                  "L2/3 IT_7",
                                                  "L2/3 IT_8",
                                                  "L2/3 IT_9",
                                                  "L5 IT_4",
                                                  "L5 IT_5",
                                                  "L5 IT_6",
                                                  "L5 IT_7",
                                                  "L5/6 NP_5",
                                                  "L5/6 NP_6",
                                                  "L6 CT_3",
                                                  "L6 CT_4",
                                                  "Lamp5_3",
                                                  "Lamp5_4",
                                                  "Lamp5_5",
                                                  "Lamp5_6",
                                                  "Oligo_2",
                                                  "Oligo_3",
                                                  "Oligo_4",
                                                  "Pvalb_10",
                                                  "Pvalb_11",
                                                  "Pvalb_12",
                                                  "Pvalb_13",
                                                  "Pvalb_14",
                                                  "Pvalb_15",
                                                  "Pvalb_9",
                                                  "Sncg_8",
                                                  "Sst_19",
                                                  "Sst_20",
                                                  "Sst_21",
                                                  "Sst_22",
                                                  "Sst_23",
                                                  "Sst_24",
                                                  "Sst_25",
                                                  "Sst_26",
                                                  "Vip_18",
                                                  "Vip_19",
                                                  "Vip_20",
                                                  "Vip_21",
                                                  "Vip_22",
                                                  "Vip_23",
                                                  "Endo_3",
                                                  "L4 IT_6",
                                                  "Micro-PVM_4",
                                                  "OPC_4",
                                                  "Sncg_9",
                                                  "L2/3 IT_14",
                                                  "L2/3 IT_15",
                                                  "L5/6 NP_7",
                                                  "L5/6 NP_8",
                                                  "L6 IT_4",
                                                  "Sncg_10",
                                                  "Glutamatergic",
                                                  "Non-Neuronal",
                                                  "Chandelier",
                                                  "Endo",
                                                  "L2/3 IT",
                                                  "L4 IT",
                                                  "L5 ET",
                                                  "L5 IT",
                                                  "L5/6 NP",
                                                  "L6 CT",
                                                  "L6 IT",
                                                  "L6 IT Car3",
                                                  "L6b",
                                                  "Lamp5",
                                                  "Lamp5_Lhx6",
                                                  "Micro-PVM",
                                                  "OPC",
                                                  "Oligo",
                                                  "Pax6",
                                                  "Pvalb",
                                                  "Sncg",
                                                  "Sst",
                                                  "Sst Chodl",
                                                  "VLMC",
                                                  "Vip",
                                                  "G19.32.002",
                                                  "G20.32.001",
                                                  "G20.32.002",
                                                  "H18.30.002",
                                                  "H19.30.001",
                                                  "H19.30.002",
                                                  "H200.1023",
                                                  "bi006",
                                                  "bi007",
                                                  "Q19.26.011",
                                                  "Q19.26.015",
                                                  "C19.32.002",
                                                  "C19.32.003",
                                                  "C19.32.004",
                                                  "C19.32.005",
                                                  "C19.32.006",
                                                  "C19.32.007",
                                                  "H18.30.001",
                                                  "bi005",
                                                  "Q19.26.010",
                                                  "C19.32.001",
                                                  "it_types",
                                                  "l5et_l56np_l6ct_l6b",
                                                  "lamp5_sncg_vip",
                                                  "sst_sst_chodl_pvalb",
                                                  "Astro_1",
                                                  "GABAergic",
                                                  "Astro",
                                                  "G19.32.001"});
    _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().initialize(defaultTotalValues, {""});
    _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().initialize(defaultTotalValues, {""});
    _linkerSettingHolder.getSpecies1Name().setString("");
    _linkerSettingHolder.getSpecies2Name().setString("");
    _linkerSettingHolder.getSelectedCrossspeciescluster().setString("");
    _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
    _linkerSettingHolder.getInSpecies2HeatMapCellAction().initialize(defaultTotalValues, "");
    _linkerSettingHolder.getInSpecies1HeatMapCellAction().initialize(defaultTotalValues, "");

    _scatterplotColorControlAction.setDefaultWidgetFlags(OptionAction::ComboBox);
    _scatterplotColorControlAction.initialize(QStringList({"cross-species cluster", "in-species cluster", "expression",
                                                           "cross-species sub-class", "in-species subclass", "donor"}),
                                              "cross-species cluster");
    _histBarAction.setDefaultWidgetFlags(ToggleAction::CheckBox);
    _histBarAction.setChecked(false);

    _linkerSettingHolder.getRemoveLinkingOptionMenuFromUIAction().setDefaultWidgetFlags(ToggleAction::CheckBox);
    _linkerSettingHolder.getRemoveLinkingOptionMenuFromUIAction().setChecked(false);
    _visSettingHolder.getFullHeatmapAction().setDefaultWidgetFlags(ToggleAction::CheckBox);
    _visSettingHolder.getFullHeatmapAction().setChecked(false);

    _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getSpeciesEmbedding1LinkerAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getSpeciesEmbedding2LinkerAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getSpecies2DEStatsLinkerAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getSpecies1DEStatsLinkerAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getInSpecies1DatasetLinkerAction().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getInSpecies2DatasetLinkerAction().setDefaultWidgetFlags(OptionAction::ComboBox);

    _linkerSettingHolder.getSmartSeqDataset1Action().setDefaultWidgetFlags(OptionAction::ComboBox);
    _linkerSettingHolder.getSmartSeqDataset2Action().setDefaultWidgetFlags(OptionAction::ComboBox);

    _visSettingHolder.getColorMapAction().getSettingsAction().setDisabled(true);
    _visSettingHolder.getColorMapAction().getSettingsAction().setVisible(false);

    const auto colormapFilter = [this]() -> void {
        const auto &mirrorAction = _visSettingHolder.getColorMapAction().getMirrorAction(ColorMapAction::Axis::X);
        std::string s1 = _visSettingHolder.getColorMapAction().getColorMap().toStdString();
        std::string s2 = "*%*";
        std::string s3;
        if (mirrorAction.isChecked())
        {
            s3 = "T";
        }
        else
        {
            s3 = "F";
        }
        std::string full = s1 + s2 + s3;
        _simianViewerPlugin.getSimianViewerWidget().setColor(QString::fromStdString(full));
    };

    const auto updateColorMapRange = [this]() -> void {
        const auto &rangeAction = _visSettingHolder.getColorMapAction().getRangeAction(ColorMapAction::Axis::X);
        std::string s1 = std::to_string(rangeAction.getMinimum());
        std::string s2 = " ";
        std::string s3 = std::to_string(rangeAction.getMaximum());
        std::string full = s1.substr(0, s1.find(".") + 3) + s2 + s3.substr(0, s3.find(".") + 3);
        _simianViewerPlugin.getSimianViewerWidget().setRangeValue(QString::fromStdString(full));
    };

    const auto updateSpecies1 = [this]() -> void {
        _stopMethodFlagFromSpecies1 = true;

        QString storeCrossSpeciesClusterSelection = _linkerSettingHolder.getSelectedCrossspeciescluster().getString();
        _linkerSettingHolder.getSelectedCrossspeciescluster().setString("");
        _linkerSettingHolder.getSpecies1Name().setString(_species1SelectAction.getCurrentText());

        if (_linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().getNumberOfOptions() > 0)
        {
            QString species1CrossSpeciesClusterDatasetName = _species1SelectAction.getCurrentText() + "_" +
                                                             _neighborhoodAction.getCurrentText() +
                                                             "_cross_species_cluster";
            _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().setCurrentText(
                species1CrossSpeciesClusterDatasetName);
        }
        if (_linkerSettingHolder.getSmartSeqDataset1Action().getNumberOfOptions() > 0 &&
                _species1SelectAction.getCurrentText() == "human" ||
            _species1SelectAction.getCurrentText() == "chimp" || _species1SelectAction.getCurrentText() == "gorilla")
        {
            QString species1InSpeciesClusterDatasetName = _species1SelectAction.getCurrentText() + "-SmartSeq-cluster";
            _linkerSettingHolder.getSmartSeqDataset1Action().setCurrentText(species1InSpeciesClusterDatasetName);
        }
        else
        {
            _linkerSettingHolder.getSmartSeqDataset2Action().setCurrentText("");
        }

        if (_linkerSettingHolder.getInSpecies1DatasetLinkerAction().getNumberOfOptions() > 0)
        {
            QString species1InSpeciesClusterDatasetName =
                _species1SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_cluster";
            _linkerSettingHolder.getInSpecies1DatasetLinkerAction().setCurrentText(species1InSpeciesClusterDatasetName);
        }

        if (_linkerSettingHolder.getSpeciesEmbedding1LinkerAction().getNumberOfOptions() > 0)
        {
            QString species1EmbeddingDatasetName =
                _species1SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_embedding";
            _linkerSettingHolder.getSpeciesEmbedding1LinkerAction().setCurrentText(species1EmbeddingDatasetName);
        }

        if (_linkerSettingHolder.getSpecies1DEStatsLinkerAction().getNumberOfOptions() > 0)
        {

            const QString child_DE_Statistics_DatasetName = "DE_Statistics";
            mv::Dataset<Clusters> clusterDataset =
                _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().getCurrentDataset();
            QString DatasetGUID = "";
            const auto &childDatasets = clusterDataset->getChildren({PointType});
            for (qsizetype i = 0; i < childDatasets.size(); ++i)
            {
                if (childDatasets[i]->getGuiName() == child_DE_Statistics_DatasetName)
                {
                    DatasetGUID = childDatasets[i].getDatasetId();
                    _linkerSettingHolder.getSpecies1DEStatsLinkerAction().setCurrentDataset(DatasetGUID);
                    break;
                }
            }
        }

        if (_species2SelectAction.getCurrentText() == _species1SelectAction.getCurrentText())
        {
            if (isInitSerialGate)
            {
                isInitSerialGate = false;
            }
            QStringList speciesNames = {"human", "chimp", "gorilla", "rhesus", "marmoset"};
            speciesNames.removeAll(_species1SelectAction.getCurrentText());
            _species2SelectAction.initialize(speciesNames, "");
            if (!isInitSerialGate)
            {
                isInitSerialGate = true;
            }

            _species2SelectAction.setCurrentText(speciesNames.takeFirst());
        }

        else
        {

            QString storeSpecies = _species2SelectAction.getCurrentText();
            QStringList speciesNames = {"human", "chimp", "gorilla", "rhesus", "marmoset"};
            speciesNames.removeAll(_species1SelectAction.getCurrentText());
            _species2SelectAction.initialize(speciesNames, storeSpecies);
            QString tempVal = _scatterplotColorControlAction.getCurrentText();
            _scatterplotColorControlAction.setCurrentText("");
            _scatterplotColorControlAction.setCurrentText(tempVal);
            updateData((_species1SelectAction.getCurrentText()).toStdString(),
                       (_species2SelectAction.getCurrentText()).toStdString(),
                       (_neighborhoodAction.getCurrentText()).toStdString());
            if (_neighborhoodAction.getCurrentText() == "Non-neuronal cells")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"Astro_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"Astro_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("Astro_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "IT-projecting excitatory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"L2/3 IT_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"L2/3 IT_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("L2/3 IT_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "Non-IT-projecting excitatory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"L6 CT_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"L6 CT_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("L6 CT_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "CGE-derived inhibitory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"Lamp5_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"Lamp5_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("Lamp5_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "MGE-derived inhibitory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"Sst Chodl_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"Sst Chodl_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("Sst Chodl_1");
            }
            if (_scatterplotColorControlAction.getCurrentText() == "expression")
            {
                _scatterplotColorControlAction.setCurrentText("cross-species cluster");
            }
        }
        _linkerSettingHolder.getSelectedCrossspeciescluster().setString("");
        _linkerSettingHolder.getSelectedCrossspeciescluster().setString(storeCrossSpeciesClusterSelection);
        _linkerSettingHolder.getmodifyDifferentialExpressionAutoUpdateAction().trigger();
        _stopMethodFlagFromSpecies1 = false;
    };

    const auto updateSpecies2 = [this]() -> void {
        if (_species2SelectAction.getCurrentText() != "")
        {
            isInitSerialGate = true;
        }
        if (isInitSerialGate)
        {
            _stopMethodFlagFromSpecies2 = true;
            QString storeCrossSpeciesClusterSelection =
                _linkerSettingHolder.getSelectedCrossspeciescluster().getString();
            _linkerSettingHolder.getSelectedCrossspeciescluster().setString("");
            _linkerSettingHolder.getSpecies2Name().setString(_species2SelectAction.getCurrentText());

            if (_linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().getNumberOfOptions() > 0)
            {
                QString species2CrossSpeciesClusterDatasetName = _species2SelectAction.getCurrentText() + "_" +
                                                                 _neighborhoodAction.getCurrentText() +
                                                                 "_cross_species_cluster";
                _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().setCurrentText(
                    species2CrossSpeciesClusterDatasetName);
            }

            if (_linkerSettingHolder.getSmartSeqDataset2Action().getNumberOfOptions() > 0 &&
                    _species2SelectAction.getCurrentText() == "human" ||
                _species2SelectAction.getCurrentText() == "chimp" ||
                _species2SelectAction.getCurrentText() == "gorilla")
            {
                QString species2InSpeciesClusterDatasetName =
                    _species2SelectAction.getCurrentText() + "-SmartSeq-cluster";
                _linkerSettingHolder.getSmartSeqDataset2Action().setCurrentText(species2InSpeciesClusterDatasetName);
            }
            else
            {
                _linkerSettingHolder.getSmartSeqDataset2Action().setCurrentText("");
            }

            if (_linkerSettingHolder.getInSpecies2DatasetLinkerAction().getNumberOfOptions() > 0)
            {
                QString species2InSpeciesClusterDatasetName =
                    _species2SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_cluster";
                _linkerSettingHolder.getInSpecies2DatasetLinkerAction().setCurrentText(
                    species2InSpeciesClusterDatasetName);
            }

            if (_linkerSettingHolder.getSpeciesEmbedding2LinkerAction().getNumberOfOptions() > 0)
            {
                QString species2EmbeddingDatasetName =
                    _species2SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_embedding";
                _linkerSettingHolder.getSpeciesEmbedding2LinkerAction().setCurrentText(species2EmbeddingDatasetName);
            }

            if (_linkerSettingHolder.getSpecies2DEStatsLinkerAction().getNumberOfOptions() > 0)
            {
                const QString child_DE_Statistics_DatasetName = "DE_Statistics";
                mv::Dataset<Clusters> clusterDataset =
                    _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().getCurrentDataset();
                QString DatasetGUID = "";
                const auto &childDatasets = clusterDataset->getChildren({PointType});
                for (qsizetype i = 0; i < childDatasets.size(); ++i)
                {
                    if (childDatasets[i]->getGuiName() == child_DE_Statistics_DatasetName)
                    {
                        DatasetGUID = childDatasets[i].getDatasetId();
                        _linkerSettingHolder.getSpecies2DEStatsLinkerAction().setCurrentDataset(DatasetGUID);
                        break;
                    }
                }
            }

            updateData((_species1SelectAction.getCurrentText()).toStdString(),
                       (_species2SelectAction.getCurrentText()).toStdString(),
                       (_neighborhoodAction.getCurrentText()).toStdString());
            QString tempVal = _scatterplotColorControlAction.getCurrentText();
            _scatterplotColorControlAction.setCurrentText("");
            _scatterplotColorControlAction.setCurrentText(tempVal);

            if (_neighborhoodAction.getCurrentText() == "Non-neuronal cells")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"Astro_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"Astro_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("Astro_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "IT-projecting excitatory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"L2/3 IT_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"L2/3 IT_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("L2/3 IT_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "Non-IT-projecting excitatory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"L6 CT_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"L6 CT_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("L6 CT_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "CGE-derived inhibitory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"Lamp5_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"Lamp5_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("Lamp5_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "MGE-derived inhibitory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({""});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("");
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"Sst Chodl_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"Sst Chodl_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("Sst Chodl_1");
            }
            if (_scatterplotColorControlAction.getCurrentText() == "expression")
            {
                _scatterplotColorControlAction.setCurrentText("cross-species cluster");
            }
            if (!_stopMethodFlagFromSpecies1)
            {
                _linkerSettingHolder.getSelectedCrossspeciescluster().setString("");
                _linkerSettingHolder.getSelectedCrossspeciescluster().setString(storeCrossSpeciesClusterSelection);
                _linkerSettingHolder.getmodifyDifferentialExpressionAutoUpdateAction().trigger();
            }
            _stopMethodFlagFromSpecies2 = false;
        }
    };

    const auto updateSelectedCrossSpeciesNameList = [this]() -> void {
        QVariantList commands;

        QVariantList command;

        if ((_species1SelectAction.getCurrentText() == "human" || _species2SelectAction.getCurrentText() == "human") &&
            _linkerSettingHolder.getSelectedCrossSpeciesNameList().getString() != "")
        {
            QVariant geneExpValue =
                CalculateGeneExpressionValues(_linkerSettingHolder.getSelectedCrossSpeciesNameList().getString());
            QVariantMap geneEXp;
            QVariantMap HARs;
            QVariantMap HCONDELs;
            QVariantMap HAQERs;

            int HARCount = 0;
            int HCONDELCount = 0;
            int HAQERCount = 0;
            QPixmap checkPixmap(16, 16);       // Size of the icon
            checkPixmap.fill(Qt::transparent); // Transparent background

            QPainter painter(&checkPixmap);
            painter.setRenderHint(QPainter::Antialiasing);
            painter.setPen(QPen(Qt::black, 2)); // Black checkmark
            painter.drawLine(2, 8, 6, 12);      // Draw the checkmark lines
            painter.drawLine(6, 12, 14, 4);
            QIcon checkIcon(checkPixmap);
            for (auto gene : geneExpValue.toMap().keys())
            {

                if (geneExpValue.toMap().value(gene).toMap().value("HARs").toString() != "0")
                {
                    QVariantMap tempHARVariantMap;
                    tempHARVariantMap[QString::number(Qt::DecorationRole)] = checkIcon;
                    tempHARVariantMap[QString::number(Qt::SizeHintRole)] = QSize(1, 1);
                    tempHARVariantMap[QString::number(Qt::DisplayRole)] = QString(" ");
                    tempHARVariantMap[QString::number(Qt::ToolTipRole)] =
                        QString(geneExpValue.toMap().value(gene).toMap().value("HARs").toString());

                    HARs.insert(gene, tempHARVariantMap);
                    HARCount = HARCount + 1;
                }

                if (geneExpValue.toMap().value(gene).toMap().value("hCONDELs").toString() != "0")
                {
                    QVariantMap tempHCONDELVariantMap;
                    tempHCONDELVariantMap[QString::number(Qt::DecorationRole)] = checkIcon;
                    tempHCONDELVariantMap[QString::number(Qt::SizeHintRole)] = QSize(1, 1);
                    tempHCONDELVariantMap[QString::number(Qt::DisplayRole)] = QString(" ");
                    tempHCONDELVariantMap[QString::number(Qt::ToolTipRole)] =
                        QString(geneExpValue.toMap().value(gene).toMap().value("hCONDELs").toString());

                    HCONDELs.insert(gene, tempHCONDELVariantMap);
                    HCONDELCount = HCONDELCount + 1;
                }

                if (geneExpValue.toMap().value(gene).toMap().value("HAQERs").toString() != "0")
                {
                    QVariantMap tempHAQERVariantMap;
                    tempHAQERVariantMap[QString::number(Qt::DecorationRole)] = checkIcon;
                    tempHAQERVariantMap[QString::number(Qt::SizeHintRole)] = QSize(1, 1);
                    tempHAQERVariantMap[QString::number(Qt::DisplayRole)] = QString(" ");
                    tempHAQERVariantMap[QString::number(Qt::ToolTipRole)] =
                        QString(geneExpValue.toMap().value(gene).toMap().value("HAQERs").toString());

                    HAQERs.insert(gene, tempHAQERVariantMap);
                    HAQERCount = HAQERCount + 1;
                }
            }
            geneEXp.insert("H A R s", HARs);
            geneEXp.insert("h C O N D E L s", HCONDELs);
            geneEXp.insert("H A Q E R s", HAQERs);
            _linkerSettingHolder.getHarHcondelCountString().setString(
                "Genes associated with HARs: <b>" + QString::number(HARCount) + "</b>, hCONDELs: <b>" +
                QString::number(HCONDELCount) + "</b> and HAQERs: <b>" + QString::number(HAQERCount) + "</b>");

            _linkerSettingHolder.getGeneExpressionDatasetVariant().setVariant(geneEXp);
            QVariantList command;
            command << QString("TableView") << QString("showColumn") << int(1);
            commands.push_back(command);
            command.clear();
            command << QString("TableView") << QString("showColumn") << int(2);
            commands.push_back(command);
            command.clear();
            command << QString("TableView") << QString("showColumn") << int(3);
            commands.push_back(command);
        }

        else
        {
            QVariantMap geneEXp;
            QVariantMap HARs;
            QVariantMap CONDELs;
            QVariantMap HAQERs;
            geneEXp.insert("H A R s", HARs);
            geneEXp.insert("h C O N D E L s", CONDELs);
            geneEXp.insert("H A Q E R s", HAQERs);
            _linkerSettingHolder.getGeneExpressionDatasetVariant().setVariant(geneEXp);
            _linkerSettingHolder.getHarHcondelCountString().setString("");
            QVariantList command;
            command << QString("TableView") << QString("hideColumn") << int(1);
            commands.push_back(command);
            command.clear();
            command << QString("TableView") << QString("hideColumn") << int(2);
            commands.push_back(command);
            command.clear();
            command << QString("TableView") << QString("hideColumn") << int(3);
            commands.push_back(command);
        }
        _linkerSettingHolder.getCommandAction().setVariant(commands);
    };
    const auto updateNeighborhood = [this]() -> void {
        if (_species1SelectAction.getCurrentText() != "" && _species2SelectAction.getCurrentText() != "")
        {
            updateData((_species1SelectAction.getCurrentText()).toStdString(),
                       (_species2SelectAction.getCurrentText()).toStdString(),
                       (_neighborhoodAction.getCurrentText()).toStdString());
            _linkerSettingHolder.getSelectedCrossspeciescluster().setString("");

            if (_linkerSettingHolder.getSpeciesEmbedding1LinkerAction().getNumberOfOptions() > 0)
            {
                QString species1EmbeddingDatasetName =
                    _species1SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_embedding";

                _linkerSettingHolder.getSpeciesEmbedding1LinkerAction().setCurrentText(species1EmbeddingDatasetName);
            }
            if (_linkerSettingHolder.getSpeciesEmbedding2LinkerAction().getNumberOfOptions() > 0)
            {
                QString species2EmbeddingDatasetName =
                    _species2SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_embedding";
                _linkerSettingHolder.getSpeciesEmbedding2LinkerAction().setCurrentText(species2EmbeddingDatasetName);
            }
            if (_scatterplotColorControlAction.getCurrentText() == "expression")
            {
                _scatterplotColorControlAction.setCurrentText("cross-species cluster");
            }
            if (_linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().getNumberOfOptions() > 0)
            {
                QString species1EmbeddingColorDatasetName = "";
                if (_scatterplotColorControlAction.getCurrentText() == "cross-species cluster")
                {
                    species1EmbeddingColorDatasetName = _species1SelectAction.getCurrentText() + "_" +
                                                        _neighborhoodAction.getCurrentText() + "_cross_species_cluster";
                }
                else if (_scatterplotColorControlAction.getCurrentText() == "in-species cluster")
                {
                    species1EmbeddingColorDatasetName = _species1SelectAction.getCurrentText() + "_" +
                                                        _neighborhoodAction.getCurrentText() + "_cluster";
                }

                else if (_scatterplotColorControlAction.getCurrentText() == "cross-species sub-class")
                {
                    species1EmbeddingColorDatasetName = _species1SelectAction.getCurrentText() + "_" +
                                                        _neighborhoodAction.getCurrentText() +
                                                        "_cross_species_subclass";
                }
                else if (_scatterplotColorControlAction.getCurrentText() == "in-species subclass")
                {
                    species1EmbeddingColorDatasetName = _species1SelectAction.getCurrentText() + "_" +
                                                        _neighborhoodAction.getCurrentText() + "_subclass";
                }
                else if (_scatterplotColorControlAction.getCurrentText() == "donor")
                {
                    species1EmbeddingColorDatasetName =
                        _species1SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_donor";
                }
                else if (_scatterplotColorControlAction.getCurrentText() == "expression")
                {
                    species1EmbeddingColorDatasetName =
                        "Cluster Differential Expression 1::SelectedIDMeanExpressionsDataset 0";
                }

                _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().setCurrentText(
                    species1EmbeddingColorDatasetName);
            }
            if (_linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().getNumberOfOptions() > 0)
            {
                QString species2EmbeddingColorDatasetName = "";
                if (_scatterplotColorControlAction.getCurrentText() == "cross-species cluster")
                {
                    species2EmbeddingColorDatasetName = _species2SelectAction.getCurrentText() + "_" +
                                                        _neighborhoodAction.getCurrentText() + "_cross_species_cluster";
                }
                else if (_scatterplotColorControlAction.getCurrentText() == "in-species cluster")
                {
                    species2EmbeddingColorDatasetName = _species2SelectAction.getCurrentText() + "_" +
                                                        _neighborhoodAction.getCurrentText() + "_cluster";
                }

                else if (_scatterplotColorControlAction.getCurrentText() == "cross-species sub-class")
                {
                    species2EmbeddingColorDatasetName = _species2SelectAction.getCurrentText() + "_" +
                                                        _neighborhoodAction.getCurrentText() +
                                                        "_cross_species_subclass";
                }
                else if (_scatterplotColorControlAction.getCurrentText() == "in-species subclass")
                {
                    species2EmbeddingColorDatasetName = _species2SelectAction.getCurrentText() + "_" +
                                                        _neighborhoodAction.getCurrentText() + "_subclass";
                }
                else if (_scatterplotColorControlAction.getCurrentText() == "donor")
                {
                    species2EmbeddingColorDatasetName =
                        _species2SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_donor";
                }
                else if (_scatterplotColorControlAction.getCurrentText() == "expression")
                {
                    species2EmbeddingColorDatasetName =
                        "Cluster Differential Expression 1::SelectedIDMeanExpressionsDataset 1";
                }

                _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().setCurrentText(
                    species2EmbeddingColorDatasetName);
            }
        }
        if (_linkerSettingHolder.getInSpecies1DatasetLinkerAction().getNumberOfOptions() > 0)
        {
            QString species1InSpeciesClusterDatasetName =
                _species1SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_cluster";
            _linkerSettingHolder.getInSpecies1DatasetLinkerAction().setCurrentText(species1InSpeciesClusterDatasetName);
        }
        if (_linkerSettingHolder.getInSpecies2DatasetLinkerAction().getNumberOfOptions() > 0)
        {
            QString species2InSpeciesClusterDatasetName =
                _species2SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_cluster";
            _linkerSettingHolder.getInSpecies2DatasetLinkerAction().setCurrentText(species2InSpeciesClusterDatasetName);
        }
        if (_linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().getNumberOfOptions() > 0)
        {
            QString species1CrossSpeciesClusterDatasetName = _species1SelectAction.getCurrentText() + "_" +
                                                             _neighborhoodAction.getCurrentText() +
                                                             "_cross_species_cluster";

            _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().setCurrentText(
                species1CrossSpeciesClusterDatasetName);
        }
        if (_linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().getNumberOfOptions() > 0)
        {
            QString species2CrossSpeciesClusterDatasetName = _species2SelectAction.getCurrentText() + "_" +
                                                             _neighborhoodAction.getCurrentText() +
                                                             "_cross_species_cluster";
            _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().setCurrentText(
                species2CrossSpeciesClusterDatasetName);
        }
        if (_linkerSettingHolder.getSpecies1DEStatsLinkerAction().getNumberOfOptions() > 0)
        {
            const QString child_DE_Statistics_DatasetName = "DE_Statistics";
            mv::Dataset<Clusters> clusterDataset =
                _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().getCurrentDataset();
            QString DatasetGUID = "";
            const auto &childDatasets = clusterDataset->getChildren({PointType});
            for (qsizetype i = 0; i < childDatasets.size(); ++i)
            {
                if (childDatasets[i]->getGuiName() == child_DE_Statistics_DatasetName)
                {
                    DatasetGUID = childDatasets[i].getDatasetId();
                    _linkerSettingHolder.getSpecies1DEStatsLinkerAction().setCurrentDataset(DatasetGUID);
                    break;
                }
            }
        }
        if (_linkerSettingHolder.getSpecies2DEStatsLinkerAction().getNumberOfOptions() > 0)
        {
            const QString child_DE_Statistics_DatasetName = "DE_Statistics";
            mv::Dataset<Clusters> clusterDataset =
                _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().getCurrentDataset();
            QString DatasetGUID = "";
            const auto &childDatasets = clusterDataset->getChildren({PointType});
            for (qsizetype i = 0; i < childDatasets.size(); ++i)
            {
                if (childDatasets[i]->getGuiName() == child_DE_Statistics_DatasetName)
                {
                    DatasetGUID = childDatasets[i].getDatasetId();
                    _linkerSettingHolder.getSpecies2DEStatsLinkerAction().setCurrentDataset(DatasetGUID);
                    break;
                }
            }

            if (_neighborhoodAction.getCurrentText() == "Non-neuronal cells")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"Astro_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"Astro_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("Astro_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "IT-projecting excitatory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"L2/3 IT_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"L2/3 IT_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("L2/3 IT_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "Non-IT-projecting excitatory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"L6 CT_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"L6 CT_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("L6 CT_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "CGE-derived inhibitory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"Lamp5_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"Lamp5_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("Lamp5_1");
            }
            else if (_neighborhoodAction.getCurrentText() == "MGE-derived inhibitory")
            {
                _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions({"Sst Chodl_1"});
                _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions({"Sst Chodl_1"});
                _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString("Sst Chodl_1");
            }

            if (!_stopMethodFlagFromSpecies1 && !_stopMethodFlagFromSpecies2)
            {
                _linkerSettingHolder.getmodifyDifferentialExpressionAutoUpdateAction().trigger();
            }
        }
    };
    const auto updateScatterplotColorControl = [this]() -> void {
        if (_linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().getNumberOfOptions() > 0)
        {
            QString species1EmbeddingColorDatasetName = "";
            if (_scatterplotColorControlAction.getCurrentText() == "cross-species cluster")
            {
                species1EmbeddingColorDatasetName = _species1SelectAction.getCurrentText() + "_" +
                                                    _neighborhoodAction.getCurrentText() + "_cross_species_cluster";
            }
            else if (_scatterplotColorControlAction.getCurrentText() == "in-species cluster")
            {
                species1EmbeddingColorDatasetName =
                    _species1SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_cluster";
            }

            else if (_scatterplotColorControlAction.getCurrentText() == "cross-species sub-class")
            {
                species1EmbeddingColorDatasetName = _species1SelectAction.getCurrentText() + "_" +
                                                    _neighborhoodAction.getCurrentText() + "_cross_species_subclass";
            }
            else if (_scatterplotColorControlAction.getCurrentText() == "in-species subclass")
            {
                species1EmbeddingColorDatasetName =
                    _species1SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_subclass";
            }
            else if (_scatterplotColorControlAction.getCurrentText() == "donor")
            {
                species1EmbeddingColorDatasetName =
                    _species1SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_donor";
            }
            else if (_scatterplotColorControlAction.getCurrentText() == "expression")
            {
                species1EmbeddingColorDatasetName =
                    "Cluster Differential Expression 1::SelectedIDMeanExpressionsDataset 0";
            }

            _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().setCurrentText(
                species1EmbeddingColorDatasetName);
        }
        if (_linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().getNumberOfOptions() > 0)
        {
            QString species2EmbeddingColorDatasetName = "";
            if (_scatterplotColorControlAction.getCurrentText() == "cross-species cluster")
            {
                species2EmbeddingColorDatasetName = _species2SelectAction.getCurrentText() + "_" +
                                                    _neighborhoodAction.getCurrentText() + "_cross_species_cluster";
            }
            else if (_scatterplotColorControlAction.getCurrentText() == "in-species cluster")
            {
                species2EmbeddingColorDatasetName =
                    _species2SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_cluster";
            }

            else if (_scatterplotColorControlAction.getCurrentText() == "cross-species sub-class")
            {
                species2EmbeddingColorDatasetName = _species2SelectAction.getCurrentText() + "_" +
                                                    _neighborhoodAction.getCurrentText() + "_cross_species_subclass";
            }
            else if (_scatterplotColorControlAction.getCurrentText() == "in-species subclass")
            {
                species2EmbeddingColorDatasetName =
                    _species2SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + "_subclass";
            }
            else if (_scatterplotColorControlAction.getCurrentText() == "donor")
            {
                species2EmbeddingColorDatasetName =
                    _species2SelectAction.getCurrentText() + "_" + _neighborhoodAction.getCurrentText() + +"_donor";
            }
            else if (_scatterplotColorControlAction.getCurrentText() == "expression")
            {
                species2EmbeddingColorDatasetName =
                    "Cluster Differential Expression 1::SelectedIDMeanExpressionsDataset 1";
            }
            _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().setCurrentText(
                species2EmbeddingColorDatasetName);
        }
    };

    const auto updateInSpecies1HeatMapCell = [this]() -> void {

    };

    const auto updateInSpecies2HeatMapCell = [this]() -> void {

    };

    const auto updateCrossSpecies1HeatMapCell = [this]() -> void {

    };

    const auto updateCrossSpecies2HeatMapCell = [this]() -> void {

    };

    const auto updateHistBar = [this]() -> void {
        if (_histBarAction.isChecked())
        {
            _simianViewerPlugin.getSimianViewerWidget().histChart(QString::fromStdString("T"));
        }
        else
        {
            _simianViewerPlugin.getSimianViewerWidget().histChart(QString::fromStdString("F"));
        }
    };

    const auto updateModifyDifferentialExpressionAutoUpdate = [this]() -> void {

    };

    const auto updateRemoveLinkingOptionMenuFromUIAction = [this]() -> void {
        if (_linkerSettingHolder.getRemoveLinkingOptionMenuFromUIAction().isChecked())
        {
            _linkerSettingHolder.setVisible(false);
        }
        else
        {
            _linkerSettingHolder.setVisible(true);
        }
    };

    const auto updateShowFullHeatmap = [this]() -> void {
        if (_visSettingHolder.getFullHeatmapAction().isChecked())
        {
            _simianViewerPlugin.getSimianViewerWidget().showFullHeatmap(QString::fromStdString("T"));
        }
        else
        {
            _simianViewerPlugin.getSimianViewerWidget().showFullHeatmap(QString::fromStdString("F"));
        }
    };

    const auto updateCrossSpecies1DatasetLinker = [this]() -> void {

    };

    const auto updateCrossSpecies2DatasetLinker = [this]() -> void {

    };

    const auto updateSpecies1ScatterplotColorLinker = [this]() -> void {

    };

    const auto updateSpecies2ScatterplotColorLinker = [this]() -> void {

    };

    const auto updateEmbedding1DatasetLinker = [this]() -> void {

    };

    const auto updateEmbedding2DatasetLinker = [this]() -> void {

    };
    const auto updateGeneExpressionDatasetVariant = [this]() -> void {

    };

    const auto updatecommandAction = [this]() -> void {

    };

    const auto updateHarHcondelCountString = [this]() -> void {

    };

    const auto updateDEStats1DatasetLinker = [this]() -> void {

    };
    const auto updateDEStats2DatasetLinker = [this]() -> void {

    };
    const auto updateInSpecies1DatasetLinker = [this]() -> void {
        if (_linkerSettingHolder.getInSpecies1DatasetLinkerAction().getCurrentText() != "" &&
            _linkerSettingHolder.getInSpecies2DatasetLinkerAction().getCurrentText() != "")
        {
            sendClusterCountInfoToJS();
            _histBarAction.setChecked(true);
            _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().setEnabled(true);
            _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().setEnabled(true);
            _scatterplotColorControlAction.setEnabled(true);
        }
        else
        {
            _histBarAction.setChecked(false);
            _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().setEnabled(false);
            _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().setEnabled(false);
            _scatterplotColorControlAction.setEnabled(false);
        }
    };

    const auto updateInSpecies2DatasetLinker = [this]() -> void {
        if (_linkerSettingHolder.getInSpecies1DatasetLinkerAction().getCurrentText() != "" &&
            _linkerSettingHolder.getInSpecies2DatasetLinkerAction().getCurrentText() != "")
        {
            sendClusterCountInfoToJS();

            _histBarAction.setChecked(true);
            _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().setEnabled(true);
            _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().setEnabled(true);
            _scatterplotColorControlAction.setEnabled(true);
        }
        else
        {
            _histBarAction.setChecked(false);
            _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().setEnabled(false);
            _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().setEnabled(false);
            _scatterplotColorControlAction.setEnabled(false);
        }
    };

    const auto updateSelectedCrossspeciescluster = [this]() -> void {
        _simianViewerPlugin.getSimianViewerWidget().borderSelectedCrossspeciesCluster(
            _linkerSettingHolder.getSelectedCrossspeciescluster().getString());

        if (_linkerSettingHolder.getSelectedCrossspeciescluster().getString() == "")

        {
            if (_linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().getCurrentText() != "")
            {
                auto dataset1 = _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().getCurrentDataset();
                const auto candidateDataset1 = mv::data().getDataset<Clusters>(dataset1.getDatasetId());
                std::vector<std::uint32_t> selectedIndices1;

                candidateDataset1->getParent()->setSelectionIndices(selectedIndices1);

                events().notifyDatasetDataSelectionChanged(candidateDataset1->getParent());
            }
            if (_linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().getCurrentText() != "")
            {
                auto dataset2 = _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().getCurrentDataset();
                const auto candidateDataset2 = mv::data().getDataset<Clusters>(dataset2.getDatasetId());
                std::vector<std::uint32_t> selectedIndices2;

                candidateDataset2->getParent()->setSelectionIndices(selectedIndices2);
                events().notifyDatasetDataSelectionChanged(candidateDataset2->getParent());
            }
        }
        else
        {
            _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().setSelectedOptions(
                {_linkerSettingHolder.getSelectedCrossspeciescluster().getString()});

            _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().setSelectedOptions(
                {_linkerSettingHolder.getSelectedCrossspeciescluster().getString()});

            _linkerSettingHolder.getSelectedCrossSpeciesNameList().setString(
                _linkerSettingHolder.getSelectedCrossspeciescluster().getString());

            if (_linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().getCurrentText() != "")
            {
                auto dataset1 = _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().getCurrentDataset();
                const auto candidateDataset1 = mv::data().getDataset<Clusters>(dataset1.getDatasetId());
                std::vector<std::uint32_t> selectedIndices1;

                for (const auto &cluster : candidateDataset1->getClusters())
                {
                    if (cluster.getName() == _linkerSettingHolder.getSelectedCrossspeciescluster().getString())
                    {
                        for (const auto &index : cluster.getIndices())
                        {
                            selectedIndices1.push_back(index);
                        }
                    }
                }

                candidateDataset1->getParent()->setSelectionIndices(selectedIndices1);

                events().notifyDatasetDataSelectionChanged(candidateDataset1->getParent());
            }
            if (_linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().getCurrentText() != "")
            {
                auto dataset2 = _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().getCurrentDataset();
                const auto candidateDataset2 = mv::data().getDataset<Clusters>(dataset2.getDatasetId());
                std::vector<std::uint32_t> selectedIndices2;
                for (const auto &cluster : candidateDataset2->getClusters())
                {
                    if (cluster.getName() == _linkerSettingHolder.getSelectedCrossspeciescluster().getString())
                    {
                        for (const auto &index : cluster.getIndices())
                        {
                            selectedIndices2.push_back(index);
                        }
                    }
                }

                candidateDataset2->getParent()->setSelectionIndices(selectedIndices2);
                events().notifyDatasetDataSelectionChanged(candidateDataset2->getParent());
            }
        }
        if (!_stopMethodFlagFromSpecies1 && !_stopMethodFlagFromSpecies2 &&
            _linkerSettingHolder.getSelectedCrossspeciescluster().getString() != "")
        {
            _linkerSettingHolder.getmodifyDifferentialExpressionAutoUpdateAction().trigger();
        }
    };

    connect(&_linkerSettingHolder.getSelectedCrossspeciescluster(), &StringAction::stringChanged, this,
            updateSelectedCrossspeciescluster);

    const auto updatePluginvisibility = [this]() -> void {
        if (_visSettingHolder.getPluginVisibilityAction().getCurrentText() == "pairwise")
        {
            _linkerSettingHolder.getPopPyramidPluginVisibility().setChecked(true);
            _linkerSettingHolder.getParallelBarPluginVisibility().setChecked(false);
        }
        else if (_visSettingHolder.getPluginVisibilityAction().getCurrentText() == "multi")
        {
            _linkerSettingHolder.getPopPyramidPluginVisibility().setChecked(false);
            _linkerSettingHolder.getParallelBarPluginVisibility().setChecked(true);
        }
    };
    const auto updateParallelBarPluginVisibility = [this]() -> void {

    };
    const auto updatePopPyramidPluginVisibility = [this]() -> void {

    };
    const auto updateSelectionColor = [this]() -> void {
        if (_visSettingHolder.getSelectionColorAction().getColor().isValid())
        {
            QColor color = _visSettingHolder.getSelectionColorAction().getColor();
            QString hexValueColor = "#" + QString::number(color.red(), 16).rightJustified(2, '0') +
                                    QString::number(color.green(), 16).rightJustified(2, '0') +
                                    QString::number(color.blue(), 16).rightJustified(2, '0');

            _simianViewerPlugin.getSimianViewerWidget().updateSelectionColor(hexValueColor);
            if (_linkerSettingHolder.getSelectedCrossspeciescluster().getString() != "")
            {
                QString temp = _linkerSettingHolder.getSelectedCrossspeciescluster().getString();
                _linkerSettingHolder.getSelectedCrossspeciescluster().setString("");
                _linkerSettingHolder.getSelectedCrossspeciescluster().setString(temp);
            }
            QVariantList commands;
            QVariantList command;

            command << QString("TableView") << QString("setStyleSheet")
                    << QString::fromStdString(
                           "QTableView { selection-background-color: " + hexValueColor.toStdString() + "; }");
            commands.push_back(command);
            command.clear();
            _linkerSettingHolder.getCommandAction().setVariant(commands);
        }
    };
    connect(&_visSettingHolder.getPluginVisibilityAction(), &OptionAction::currentTextChanged, this,
            updatePluginvisibility);
    connect(&_linkerSettingHolder.getParallelBarPluginVisibility(), &ToggleAction::toggled, this,
            updateParallelBarPluginVisibility);
    connect(&_linkerSettingHolder.getPopPyramidPluginVisibility(), &ToggleAction::toggled, this,
            updatePopPyramidPluginVisibility);

    connect(&_linkerSettingHolder.getSelectedCrossSpeciesNameList(), &StringAction::stringChanged, this,
            updateSelectedCrossSpeciesNameList);
    connect(&_visSettingHolder.getColorMapAction(), &ColorMapAction::imageChanged, this, colormapFilter);

    connect(&_visSettingHolder.getColorMapAction().getRangeAction(ColorMapAction::Axis::X),
            &DecimalRangeAction::rangeChanged, this, updateColorMapRange);

    connect(&_species1SelectAction, &OptionAction::currentIndexChanged,
            [this, updateSpecies1](const std::int32_t &currentIndex) { updateSpecies1(); });
    connect(&_species2SelectAction, &OptionAction::currentIndexChanged,
            [this, updateSpecies2](const std::int32_t &currentIndex) { updateSpecies2(); });
    connect(&_neighborhoodAction, &OptionAction::currentIndexChanged, this,
            [this, updateNeighborhood](const std::int32_t &currentIndex) { updateNeighborhood(); });
    connect(&_linkerSettingHolder.getGeneExpressionDatasetVariant(), &VariantAction::variantChanged, this,
            updateGeneExpressionDatasetVariant);
    connect(&_linkerSettingHolder.getCommandAction(), &VariantAction::variantChanged, this, updatecommandAction);

    connect(&_linkerSettingHolder.getHarHcondelCountString(), &StringAction::stringChanged, this,
            updateHarHcondelCountString);

    connect(
        &_scatterplotColorControlAction, &OptionAction::currentIndexChanged, this,
        [this, updateScatterplotColorControl](const std::int32_t &currentIndex) { updateScatterplotColorControl(); });
    connect(&_linkerSettingHolder.getInSpecies1HeatMapCellAction(), &OptionAction::currentIndexChanged, this,
            [this, updateInSpecies1HeatMapCell](const std::int32_t &currentIndex) { updateInSpecies1HeatMapCell(); });

    connect(&_linkerSettingHolder.getInSpecies2HeatMapCellAction(), &OptionAction::currentIndexChanged, this,
            [this, updateInSpecies2HeatMapCell](const std::int32_t &currentIndex) { updateInSpecies2HeatMapCell(); });

    connect(&_linkerSettingHolder.getCrossSpecies2HeatMapCellAction(), &OptionsAction::selectedOptionsChanged, this,
            updateCrossSpecies2HeatMapCell);
    connect(&_linkerSettingHolder.getCrossSpecies1HeatMapCellAction(), &OptionsAction::selectedOptionsChanged, this,
            updateCrossSpecies1HeatMapCell);

    connect(&_visSettingHolder.getSelectionColorAction(), &ColorAction::colorChanged, this, updateSelectionColor);
    connect(&_histBarAction, &ToggleAction::toggled, this,
            [this, updateHistBar](const bool &toggled) { updateHistBar(); });
    connect(&_linkerSettingHolder.getmodifyDifferentialExpressionAutoUpdateAction(), &TriggerAction::triggered, this,
            updateModifyDifferentialExpressionAutoUpdate);

    connect(&_linkerSettingHolder.getRemoveLinkingOptionMenuFromUIAction(), &ToggleAction::toggled, this,
            [this, updateRemoveLinkingOptionMenuFromUIAction](const bool &toggled) {
                updateRemoveLinkingOptionMenuFromUIAction();
            });
    connect(&_visSettingHolder.getFullHeatmapAction(), &ToggleAction::toggled, this,
            [this, updateShowFullHeatmap](const bool &toggled) { updateShowFullHeatmap(); });

    connect(
        &_linkerSettingHolder.getCrossSpecies1DatasetLinkerAction(), &OptionAction::currentIndexChanged, this,
        [this, updateCrossSpecies1DatasetLinker](const std::int32_t &value) { updateCrossSpecies1DatasetLinker(); });
    connect(
        &_linkerSettingHolder.getCrossSpecies2DatasetLinkerAction(), &OptionAction::currentIndexChanged, this,
        [this, updateCrossSpecies2DatasetLinker](const std::int32_t &value) { updateCrossSpecies2DatasetLinker(); });

    connect(&_linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction(), &OptionAction::currentIndexChanged, this,
            [this, updateSpecies1ScatterplotColorLinker](const std::int32_t &value) {
                updateSpecies1ScatterplotColorLinker();
            });
    connect(&_linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction(), &OptionAction::currentIndexChanged, this,
            [this, updateSpecies2ScatterplotColorLinker](const std::int32_t &value) {
                updateSpecies2ScatterplotColorLinker();
            });

    connect(&_linkerSettingHolder.getSpeciesEmbedding1LinkerAction(), &OptionAction::currentIndexChanged, this,
            [this, updateEmbedding1DatasetLinker](const std::int32_t &value) { updateEmbedding1DatasetLinker(); });
    connect(&_linkerSettingHolder.getSpeciesEmbedding2LinkerAction(), &OptionAction::currentIndexChanged, this,
            [this, updateEmbedding2DatasetLinker](const std::int32_t &value) { updateEmbedding2DatasetLinker(); });
    connect(&_linkerSettingHolder.getSpecies1DEStatsLinkerAction(), &OptionAction::currentIndexChanged, this,
            [this, updateDEStats1DatasetLinker](const std::int32_t &value) { updateDEStats1DatasetLinker(); });
    connect(&_linkerSettingHolder.getSpecies2DEStatsLinkerAction(), &OptionAction::currentIndexChanged, this,
            [this, updateDEStats2DatasetLinker](const std::int32_t &value) { updateDEStats2DatasetLinker(); });
    connect(&_linkerSettingHolder.getInSpecies1DatasetLinkerAction(), &OptionAction::currentIndexChanged, this,
            [this, updateInSpecies1DatasetLinker](const std::int32_t &value) { updateInSpecies1DatasetLinker(); });
    connect(&_linkerSettingHolder.getInSpecies2DatasetLinkerAction(), &OptionAction::currentIndexChanged, this,
            [this, updateInSpecies2DatasetLinker](const std::int32_t &value) { updateInSpecies2DatasetLinker(); });

    connect(&_linkerSettingHolder.getSmartSeqDataset1Action(), &OptionAction::currentIndexChanged, this,
            updateInSpecies1DatasetLinker);
    connect(&_linkerSettingHolder.getSmartSeqDataset2Action(), &OptionAction::currentIndexChanged, this,
            updateInSpecies2DatasetLinker);
}

SimianOptionsAction::Widget::Widget(QWidget *parent, SimianOptionsAction *SimianOptionsAction)
    : WidgetActionWidget(parent, SimianOptionsAction)
{
}

// Package in-species cluster labels and counts for the web view.
void SimianOptionsAction::sendClusterCountInfoToJS()
{
    auto dataset1 = _linkerSettingHolder.getInSpecies1DatasetLinkerAction().getCurrentDataset();
    auto dataset2 = _linkerSettingHolder.getInSpecies2DatasetLinkerAction().getCurrentDataset();
    const auto candidateDataset1 = mv::data().getDataset<Clusters>(dataset1.getDatasetId());
    const auto candidateDataset2 = mv::data().getDataset<Clusters>(dataset2.getDatasetId());

    std::string jsonSend = "";
    for (const auto &cluster : candidateDataset1->getClusters())
    {

        jsonSend = jsonSend + cluster.getName().toStdString();
        jsonSend = jsonSend + "*|*";
        jsonSend = jsonSend + std::to_string(cluster.getNumberOfIndices());
        jsonSend = jsonSend + "*||*";
    }
    jsonSend = jsonSend + "*|||*";
    for (const auto &cluster : candidateDataset2->getClusters())
    {

        jsonSend = jsonSend + cluster.getName().toStdString();
        jsonSend = jsonSend + "*|*";
        jsonSend = jsonSend + std::to_string(cluster.getNumberOfIndices());
        jsonSend = jsonSend + "*||*";
    }

    if (_linkerSettingHolder.getSmartSeqDataset1Action().getCurrentText() == "" &&
        _linkerSettingHolder.getSmartSeqDataset2Action().getCurrentText() == "")
    {
        jsonSend = jsonSend + "*|||*";
        jsonSend = jsonSend + "No Data";
        jsonSend = jsonSend + "*|||*";
        jsonSend = jsonSend + "No Data";
    }
    else
    {
        jsonSend = jsonSend + "*|||*";

        if (_species1SelectAction.getCurrentText() == "gorilla" || _species1SelectAction.getCurrentText() == "chimp" ||
            _species1SelectAction.getCurrentText() == "human" &&
                _linkerSettingHolder.getSmartSeqDataset1Action().getCurrentText() != "")
        {
            auto smartseqdataset1 = _linkerSettingHolder.getSmartSeqDataset1Action().getCurrentDataset();
            const auto candidateSmartSeqDataset1 = mv::data().getDataset<Clusters>(smartseqdataset1.getDatasetId());

            for (const auto &cluster : candidateSmartSeqDataset1->getClusters())
            {

                jsonSend = jsonSend + cluster.getName().toStdString();
                jsonSend = jsonSend + "*|*";
                jsonSend = jsonSend + std::to_string(cluster.getNumberOfIndices());
                jsonSend = jsonSend + "*||*";
            }
        }
        else
        {
            jsonSend = jsonSend + "No Data";
        }

        jsonSend = jsonSend + "*|||*";
        if (_species2SelectAction.getCurrentText() == "gorilla" || _species2SelectAction.getCurrentText() == "chimp" ||
            _species2SelectAction.getCurrentText() == "human" &&
                _linkerSettingHolder.getSmartSeqDataset2Action().getCurrentText() != "")
        {
            auto smartseqdataset2 = _linkerSettingHolder.getSmartSeqDataset2Action().getCurrentDataset();

            const auto candidateSmartSeqDataset2 = mv::data().getDataset<Clusters>(smartseqdataset2.getDatasetId());
            for (const auto &cluster : candidateSmartSeqDataset2->getClusters())
            {

                jsonSend = jsonSend + cluster.getName().toStdString();
                jsonSend = jsonSend + "*|*";
                jsonSend = jsonSend + std::to_string(cluster.getNumberOfIndices());
                jsonSend = jsonSend + "*||*";
            }
        }
        else
        {
            jsonSend = jsonSend + "No Data";
        }
    }

    _simianViewerPlugin.getSimianViewerWidget().inspeciesClusterCounts(QString::fromStdString(jsonSend));
}

// Filter the bundled metadata for the selected species and neighborhood, then update the view and its range.
void SimianOptionsAction::onDataEvent(mv::DatasetEvent *dataEvent)
{
    Q_UNUSED(dataEvent);
}

void SimianOptionsAction::updateData(std::string Species1, std::string Species2, std::string neighborhood)
{
    _isStarted = false;
    std::vector<std::vector<std::string>> filteredVisData;

    for (int i = 0; i < _simianData.size(); i++)

    {
        if (_simianData[i][7] == _simianData[i][8] && _simianData[i][1] == Species1 && _simianData[i][3] == Species2 &&
            _simianData[i][6] == neighborhood)
        {
            std::vector<std::string> temp;
            for (int j = 0; j < _simianData[i].size(); j++)
            {
                temp.push_back(_simianData[i][j]);
            }
            filteredVisData.push_back(temp);
        }
    }

    if (filteredVisData.size() > 0)
    {

        QString _jsonObject;
        _jsonObject += "[";

        QStringList columnNames = {"RowNumber",
                                   "species_1",
                                   "cluster_1",
                                   "species_2",
                                   "cluster_2",
                                   "dist",
                                   "neighborhood",
                                   "cross_species_cluster1_species_1",
                                   "cross_species_cluster2_species_2",
                                   "sortColumn",
                                   "subclass_1",
                                   "class_1",
                                   "subclass_2",
                                   "class_2"};

        for (int i = 0; i < filteredVisData.size(); i++)
        {
            _jsonObject += "{";

            for (int j = 0; j < filteredVisData[i].size(); j++)
            {
                QString columnName = columnNames[j];
                _jsonObject += QString("\"%1\":\"%2\",").arg(columnName, filteredVisData[i][j].c_str());
            }

            _jsonObject.chop(1);

            _jsonObject += "},";
        }
        _jsonObject.chop(1);
        _jsonObject += "]";
        _simianViewerPlugin.getSimianViewerWidget().setData(_jsonObject.toStdString());

        auto &colorMapRangeAction = _visSettingHolder.getColorMapAction().getRangeAction(ColorMapAction::Axis::X);
        float colorMapRangeMin = 1200.0;
        float colorMapRangeMax = 0.0;
        for (int i = 0; i < filteredVisData.size(); i++)
        {
            const float temp = std::stof(filteredVisData[i][5]);
            if (temp < colorMapRangeMin)
            {
                colorMapRangeMin = temp;
            }
            if (temp > colorMapRangeMax)
            {
                colorMapRangeMax = temp;
            }
        }
        colorMapRangeAction.initialize({colorMapRangeMin, colorMapRangeMax}, {colorMapRangeMin, colorMapRangeMax});

        if (!_isStarted)
        {
            _isStarted = true;
        }

        QStringList inSpecies1List;
        QStringList inSpecies2List;
        QStringList crossSpecies1List;
        QStringList crossSpecies2List;
        for (int i = 0; i < filteredVisData.size(); i++)
        {
            if (!QStringlistContainsQString(inSpecies1List, QString::fromStdString(filteredVisData[i][2])))
            {
                inSpecies1List.append(QString::fromStdString(filteredVisData[i][2]));
            }
            if (!QStringlistContainsQString(inSpecies2List, QString::fromStdString(filteredVisData[i][4])))
            {
                inSpecies2List.append(QString::fromStdString(filteredVisData[i][4]));
            }
            if (!QStringlistContainsQString(crossSpecies1List, QString::fromStdString(filteredVisData[i][7])))
            {
                crossSpecies1List.append(QString::fromStdString(filteredVisData[i][7]));
            }
            if (!QStringlistContainsQString(crossSpecies2List, QString::fromStdString(filteredVisData[i][8])))
            {
                crossSpecies2List.append(QString::fromStdString(filteredVisData[i][8]));
            }
        }
    }
}

inline SimianOptionsAction::OptionsHolder::OptionsHolder(SimianOptionsAction &simianOptionsAction)
    : HorizontalGroupAction(&simianOptionsAction, "Toolbar"), _simianOptionsAction(simianOptionsAction)
{
    addAction(&_simianOptionsAction._species1SelectAction);
    addAction(&_simianOptionsAction._species2SelectAction);
    addAction(&_simianOptionsAction._neighborhoodAction);
    addAction(&_simianOptionsAction._scatterplotColorControlAction);
    addAction(&_simianOptionsAction._histBarAction);
    addAction(&_simianOptionsAction._visSettingHolder);
}

inline SimianOptionsAction::VisSettingHolder::VisSettingHolder(SimianOptionsAction &simianOptionsAction)
    : GroupAction(&simianOptionsAction, "Setting Options"), _simianOptionsAction(simianOptionsAction),
      _fullHeatMapAction(this, "Full distancemap"), _colorMapAction(this, "Color map"),
      _pluginVisibility(this, "Expression type"), _selectionColorAction(this, "Selection color")

{
    setText("Setting Options");
    setIcon(mv::util::StyledIcon("cog"));
    setPopupSizeHint(QSize(350, 0));
    addAction(&_fullHeatMapAction);
    addAction(&_colorMapAction);
    addAction(&_pluginVisibility);
    addAction(&_selectionColorAction);
}

inline SimianOptionsAction::LinkerSettingHolder::LinkerSettingHolder(SimianOptionsAction &simianOptionsAction)
    : GroupAction(&simianOptionsAction, "Linking Options"), _simianOptionsAction(simianOptionsAction),
      _crossSpecies1DatasetLinkerAction(this, "Cross-species Dataset1"),
      _crossSpecies2DatasetLinkerAction(this, "Cross-species Dataset2"),
      _species1ScatterplotColorLinkerAction(this, "ScatterplotView1Color"),
      _species2ScatterplotColorLinkerAction(this, "ScatterplotView2Color"),
      _speciesEmbedding1LinkerAction(this, "ScatterplotView1Position"),
      _speciesEmbedding2LinkerAction(this, "ScatterplotView2Position"),
      _species1DEStatsLinkerAction(this, "DE Dataset1"), _species2DEStatsLinkerAction(this, "DE Dataset2"),
      _inSpecies1DatasetLinkerAction(this, "In-species  cluster dataset1"),
      _inSpecies2DatasetLinkerAction(this, "In-species  cluster dataset2"),
      _inSpecies1HeatMapCellAction(this, "Link in-species1 heatmap cell"),
      _inSpecies2HeatMapCellAction(this, "Link in-species2 heatmap cell"),
      _crossSpecies1HeatMapCellAction(this, "Select cross-species Clusters1"),
      _crossSpecies2HeatMapCellAction(this, "Select cross-species Clusters2"),
      _modifyDifferentialExpressionAutoUpdate(this, "CalculateDifferentialExpression"),
      _removeLinkingOptionMenuFromUIAction(this, "Remove widget"), _species1Name(this, "Species1Name"),
      _species2Name(this, "Species2Name"), _selectedCrossspeciescluster(this, "Selected CrossSpecies Cluster"),
      _geneExpressionDatasetVariant(this, "TableViewLeftSideInfo"), _commandAction(this, "InvokeMethods"),
      _selectedCrossSpeciesNameList(this, "Selected Cross Species Name List"),
      _harHcondelCountString(this, "Har-Hcondel IntoText"),
      _popPyramidPluginVisibility(this, "PopPyramidPluginVisibility"),
      _parallelBarPluginVisibility(this, "ParallelBarPluginVisibility"), _smartSeqDataset1(this, "SmartSecDataset1"),
      _smartSeqDataset2(this, "SmartSecDataset2")
{
    setText("Linking Options");
    setIcon(mv::util::StyledIcon("link"));
    setPopupSizeHint(QSize(350, 0));
}

bool SimianOptionsAction::QStringlistContainsQString(const QStringList &list, const QString &str)
{
    QStringMatcher matcher(str);
    foreach (const QString &listitem, list)
    {
        if (matcher.indexIn(listitem) != -1)
            return true;
    }
    return false;
}

// Push the restored option state into the web page after its bridge is ready.
void SimianOptionsAction::initLoader()
{
    if (_species1SelectAction.getCurrentText() != "" && _species2SelectAction.getCurrentText() != "")
    {
        updateData((_species1SelectAction.getCurrentText()).toStdString(),
                   (_species2SelectAction.getCurrentText()).toStdString(),
                   (_neighborhoodAction.getCurrentText()).toStdString());

        if (_linkerSettingHolder.getInSpecies1DatasetLinkerAction().getCurrentText() != "" &&
            _linkerSettingHolder.getInSpecies2DatasetLinkerAction().getCurrentText() != "")
        {
            sendClusterCountInfoToJS();
        }

        if (_histBarAction.isChecked())
        {
            _simianViewerPlugin.getSimianViewerWidget().histChart(QString::fromStdString("T"));
        }
        else
        {
            _simianViewerPlugin.getSimianViewerWidget().histChart(QString::fromStdString("F"));
        }

        const auto &mirrorAction = _visSettingHolder.getColorMapAction().getMirrorAction(ColorMapAction::Axis::X);
        std::string s1 = _visSettingHolder.getColorMapAction().getColorMap().toStdString();
        std::string s2 = "*%*";
        std::string s3;
        if (mirrorAction.isChecked())
        {
            s3 = "T";
        }
        else
        {
            s3 = "F";
        }
        std::string full = s1 + s2 + s3;
        _simianViewerPlugin.getSimianViewerWidget().setColor(QString::fromStdString(full));

        if (_visSettingHolder.getFullHeatmapAction().isChecked())
        {
            _simianViewerPlugin.getSimianViewerWidget().showFullHeatmap(QString::fromStdString("T"));
        }
        else
        {
            _simianViewerPlugin.getSimianViewerWidget().showFullHeatmap(QString::fromStdString("F"));
        }
    }

    auto crossSpeciesNameList = _linkerSettingHolder.getSelectedCrossSpeciesNameList().getString();
    emit _linkerSettingHolder.getSelectedCrossSpeciesNameList().stringChanged(crossSpeciesNameList);

    QVariantList commands;

    QVariantList command;
    command << QString("TableView") << QString("SLOT_setColumnWidth") << int(0) << int(120);
    commands.push_back(command);
    command.clear();
    command << QString("TableView") << QString("SLOT_setColumnWidth") << int(1) << int(40);
    commands.push_back(command);
    command.clear();
    command << QString("TableView") << QString("SLOT_setColumnWidth") << int(2) << int(40);
    commands.push_back(command);
    command.clear();
    command << QString("TableView") << QString("SLOT_setColumnWidth") << int(3) << int(40);
    commands.push_back(command);
    command.clear();
    command << QString("TableView") << QString("SLOT_setColumnWidth") << int(4) << int(120);
    commands.push_back(command);
    command.clear();
    command << QString("TableView") << QString("SLOT_setColumnWidth") << int(5) << int(120);
    commands.push_back(command);
    command.clear();
    command << QString("TableView") << QString("SLOT_setColumnWidth") << int(6) << int(120);
    commands.push_back(command);
    command.clear();
    command << QString("TableViewClusterSelection1") << QString("setDisabled") << bool(true);
    commands.push_back(command);
    command.clear();
    command << QString("TableViewClusterSelection2") << QString("setDisabled") << bool(true);
    commands.push_back(command);
    command.clear();

    command << QString("LoadedDataSettings") << "hide";
    commands.push_back(command);
    command.clear();
    QColor color = _visSettingHolder.getSelectionColorAction().getColor();
    QString hexValueColor = "#" + QString::number(color.red(), 16).rightJustified(2, '0') +
                            QString::number(color.green(), 16).rightJustified(2, '0') +
                            QString::number(color.blue(), 16).rightJustified(2, '0');

    command << QString("TableView") << QString("setStyleSheet")
            << QString::fromStdString("QTableView { selection-background-color: " + hexValueColor.toStdString() +
                                      "; }");
    commands.push_back(command);
    command.clear();

    Qt::SortOrder sortOrder = Qt::DescendingOrder;
    QVariant sortOrderVariant(QMetaType::fromType<Qt::SortOrder>(), &sortOrder);
    command << QString("TableView") << QString("sortByColumn") << int(4) << sortOrderVariant;
    commands.push_back(command);
    _linkerSettingHolder.getCommandAction().setVariant(commands);

    if (!_stopMethodFlagFromSpecies1 && !_stopMethodFlagFromSpecies2)
    {
        _linkerSettingHolder.getmodifyDifferentialExpressionAutoUpdateAction().trigger();
    }
}
// Refresh the view and ask the connected differential-expression plugin to recalculate when enabled.
void SimianOptionsAction::triggerDEMethod()
{
    initLoader();
    if (!_stopMethodFlagFromSpecies1 && !_stopMethodFlagFromSpecies2)
    {
        _linkerSettingHolder.getmodifyDifferentialExpressionAutoUpdateAction().trigger();
    }
}

void SimianOptionsAction::fromVariantMap(const QVariantMap &variantMap)
{
    WidgetAction::fromVariantMap(variantMap);

    _species1SelectAction.fromParentVariantMap(variantMap);
    _species2SelectAction.fromParentVariantMap(variantMap);
    _neighborhoodAction.fromParentVariantMap(variantMap);
    _scatterplotColorControlAction.fromParentVariantMap(variantMap);
    _visSettingHolder.getPluginVisibilityAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSpeciesEmbedding1LinkerAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSpeciesEmbedding2LinkerAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSpecies1DEStatsLinkerAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSpecies2DEStatsLinkerAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getInSpecies1DatasetLinkerAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getInSpecies2DatasetLinkerAction().fromParentVariantMap(variantMap);

    _linkerSettingHolder.getSmartSeqDataset1Action().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSmartSeqDataset2Action().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getPopPyramidPluginVisibility().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getParallelBarPluginVisibility().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getInSpecies1HeatMapCellAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getInSpecies2HeatMapCellAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getmodifyDifferentialExpressionAutoUpdateAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getRemoveLinkingOptionMenuFromUIAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSpecies1Name().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSpecies2Name().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSelectedCrossspeciescluster().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getGeneExpressionDatasetVariant().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getCommandAction().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getSelectedCrossSpeciesNameList().fromParentVariantMap(variantMap);
    _linkerSettingHolder.getHarHcondelCountString().fromParentVariantMap(variantMap);
    _visSettingHolder.getColorMapAction().fromParentVariantMap(variantMap);
    _visSettingHolder.getFullHeatmapAction().fromParentVariantMap(variantMap);
    _visSettingHolder.getSelectionColorAction().fromParentVariantMap(variantMap);
    _histBarAction.fromParentVariantMap(variantMap);
}

QVariantMap SimianOptionsAction::toVariantMap() const
{
    QVariantMap variantMap = WidgetAction::toVariantMap();

    _species1SelectAction.insertIntoVariantMap(variantMap);
    _species2SelectAction.insertIntoVariantMap(variantMap);
    _neighborhoodAction.insertIntoVariantMap(variantMap);
    _scatterplotColorControlAction.insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getCrossSpecies1DatasetLinkerAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getCrossSpecies2DatasetLinkerAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSpecies1ScatterplotColorLinkerAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSpecies2ScatterplotColorLinkerAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSpeciesEmbedding1LinkerAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSpeciesEmbedding2LinkerAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSpecies1DEStatsLinkerAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSpecies2DEStatsLinkerAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getInSpecies1DatasetLinkerAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getInSpecies2DatasetLinkerAction().insertIntoVariantMap(variantMap);

    _linkerSettingHolder.getSmartSeqDataset1Action().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSmartSeqDataset2Action().insertIntoVariantMap(variantMap);

    _linkerSettingHolder.getInSpecies1HeatMapCellAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getInSpecies2HeatMapCellAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getCrossSpecies1HeatMapCellAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getCrossSpecies2HeatMapCellAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getmodifyDifferentialExpressionAutoUpdateAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getRemoveLinkingOptionMenuFromUIAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSpecies1Name().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSpecies2Name().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSelectedCrossspeciescluster().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getGeneExpressionDatasetVariant().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getCommandAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getSelectedCrossSpeciesNameList().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getHarHcondelCountString().insertIntoVariantMap(variantMap);
    _visSettingHolder.getFullHeatmapAction().insertIntoVariantMap(variantMap);
    _visSettingHolder.getSelectionColorAction().insertIntoVariantMap(variantMap);
    _visSettingHolder.getPluginVisibilityAction().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getPopPyramidPluginVisibility().insertIntoVariantMap(variantMap);
    _linkerSettingHolder.getParallelBarPluginVisibility().insertIntoVariantMap(variantMap);
    _visSettingHolder.getColorMapAction().insertIntoVariantMap(variantMap);
    _histBarAction.insertIntoVariantMap(variantMap);
    return variantMap;
}

QVariant SimianOptionsAction::CalculateGeneExpressionValues(QString crossSpeciesCluster)
{
    QVariant QVariantMapValue;
    for (auto e : _geneExpressionData.keys())
    {
        if (e == crossSpeciesCluster)
        {
            QVariantMapValue = _geneExpressionData.value(e);
        }
    }

    return QVariantMapValue;
}
