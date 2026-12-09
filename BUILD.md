# Build and run

## Prerequisites
- Windows 10 or 11, x64.
- Visual Studio 2022 with Desktop development with C++, MSVC v143 and Windows SDK.
- Qt 6.8.3 MSVC 64-bit kit (development environment used by the author).
- Qt Visual Studio Tools extension, including Qt MSBuild integration.
- A Git client compatible with the repository's SHA-256 object format.

## Steps
1. Clone `https://github.com/Jmatt3441/Nexus-Bank.git`.
2. Open `Bank Simulator.sln`.
3. Register your installed Qt kit under Extensions > Qt VS Tools > Qt Versions.
4. Select Debug or Release and x64. In project Qt settings, select the registered kit; enable Core, GUI and Widgets.
5. Build Solution (Ctrl+Shift+B), then run with F5 or Ctrl+F5.

If QtMsBuild cannot locate qt.targets or Qt.props, check the extension installation and project Qt settings. If Qt DLLs are missing when running outside Visual Studio, use the matching kit's windeployqt on the built executable.

The vcpkg manifest is currently empty; Qt is configured through Qt Visual Studio Tools, not that manifest. Runtime files use relative paths, so use a writable, isolated working directory. Keep test data separate from the source tree. No standalone installer or independently verified clean build is supplied.
