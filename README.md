# Cytosplore Simian Viewer

Cytosplore Simian Viewer is a ManiVault plugin for exploring and comparing single-cell gene-expression data across species. This repository implements the central Simian view and coordinates user choices and selections with companion views through ManiVault actions.

## Workflow and integration

The view operates on point datasets and uses child cluster datasets for cross-species group selection. It can publish dataset, color, neighborhood, and visibility settings and respond to selections from connected differential-expression views. Companion chart panels are maintained in separate repositories: [`SimianViewerPairExpCompPlugin`](../SimianViewerPairExpCompPlugin/README.md), [`SimianViewerMultExpCompPlugin`](../SimianViewerMultExpCompPlugin/README.md), and [`ChartLegendViewPlugin`](../ChartLegendViewPlugin/README.md). The plugin coordinates these components; it is not itself the loader or differential-expression computation engine.

## Follow the implementation

- [`src/SimianViewerPlugin.cpp`](src/SimianViewerPlugin.cpp): plugin lifecycle, action publication/connections, and cross-view selection handling.
- [`src/SimianViewerWidget.cpp`](src/SimianViewerWidget.cpp): central view UI.
- [`src/Common/SimianOptionsAction.cpp`](src/Common/SimianOptionsAction.cpp): shared options and dataset controls.
- [`src/Data/globalMetadata.cpp`](src/Data/globalMetadata.cpp): metadata helpers used by the view.
- [`res/SimianViewerDocumentation.pdf`](res/SimianViewerDocumentation.pdf): in-project user documentation bundled into the plugin.

## Build

Build with CMake 3.22+ in a ManiVault development environment with Qt 6 Widgets and WebEngineWidgets, plus ManiVault Core, PointData, and ClusterData. The target requests C++20. For a complete Simian workspace, install the companion view plugins and the data/analysis plugins expected by the project.

```powershell
cmake -S . -B build -DManiVault_INSTALL_DIR="C:/Path/To/ManiVault"
cmake --build build --config RelWithDebInfo
```

The project page and publication details are available from the [Cytosplore Viewer site](https://viewer.cytosplore.org/) and the paper [Cytosplore Simian Viewer](https://doi.org/10.2312/vcbm.20231219).

## Build and test

This plugin is built from the source workspace with ManiVault Core and its declared Qt and data-plugin dependencies. Enable the workspace test option to build its GoogleTest suite and register it with CTest.

```powershell
cmake -S source -B build -DMV_BUILD_TESTING=ON
cmake --build build --config Release --target SimianViewerPlugin
ctest --test-dir build -R SimianViewerPluginStreamingApiGTest --output-on-failure
```

The streaming API contract test checks row-major view layout, row stride, and payload lifetime.

Run `cmake --build build --target lint_streaming_api` to check that requested plugin sources do not use legacy random-access point reads. The workspace `.clang-format` file defines the C++ formatting policy.

## License

This project is distributed under the GNU Lesser General Public License, version 3. See [LICENSE](LICENSE).
