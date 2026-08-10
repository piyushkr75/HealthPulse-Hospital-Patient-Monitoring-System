# MediWatch

MediWatch is a Qt 6 desktop application for monitoring hospital patient vitals. It displays simulated real-time heart rate, SpO2, temperature, blood pressure, respiration, alerts, patient records, and activity logs.

## Requirements

- Qt Creator 17 or newer (recommended), with the **Desktop Qt 6.11.1 MinGW 64-bit** kit installed
- Qt 6 with the `Widgets` and `Charts` components
- CMake 3.16 or newer
- A C++17 compiler compatible with the selected Qt kit

## Run in Qt Creator

1. Open `C:\Users\Ayushsingh\Desktop\PIYUSHHHHHHH\react_projects\MediWatch\CMakeLists.txt` in Qt Creator.
2. When asked to configure the project, select **Desktop Qt 6.11.1 MinGW 64-bit** (or another Qt 6 MinGW kit with Widgets and Charts).
3. Select **Build > Clean CMake Configuration** if the project was previously opened from a different folder.
4. Select **Build > Build Project "MediWatch"** (`Ctrl+B`).
5. Select **Run > Run** (`Ctrl+R`).

Qt Creator creates the executable in its configured build directory, usually:

```text
build\Desktop_Qt_6_11_1_MinGW_64_bit_Debug\MediWatch.exe
```

## Build from a Qt Command Prompt

Open a terminal where the selected Qt kit is on `PATH`, then run:

```powershell
cd C:\Users\Ayushsingh\Desktop\PIYUSHHHHHHH\react_projects\MediWatch
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug -DCMAKE_PREFIX_PATH="C:\Qt\6.11.1\mingw_64"
cmake --build build --parallel
.\build\MediWatch.exe
```

If CMake cannot find `mingw32-make`, add the kit's MinGW `bin` directory to `PATH` first-for example `C:\Qt\Tools\mingw1310_64\bin`.

## Troubleshooting

- **`no declaration matches MainWindow::refreshAlertsTable()`**: update to the current sources; the method is declared in `mainwindow.h`.
- **CMake cache refers to another project folder**: in Qt Creator use **Build > Clean CMake Configuration**, then build again. This happens when a build directory was copied or the project folder was renamed.
- **Qt packages cannot be found**: select a Qt 6 kit that includes both `Widgets` and `Charts`.
- **Missing Qt DLLs when starting the EXE outside Qt Creator**: launch it from the Qt environment or deploy it with `windeployqt`.

## Project Structure

- `mainwindow.*` - main UI and window logic
- `AppController.*` - application coordination and business logic
- `Patient*`, `AlertManager*`, `Logger*`, `Database*`, `Sensor*`, `ThemeManager*` - domain and service layers
- `VitalCardWidget*`, `VitalChartWidget*` - dashboard visual components
- `resources.qrc` - Qt resource manifest