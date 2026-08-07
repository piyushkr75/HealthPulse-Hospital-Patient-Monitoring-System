# MediWatch

MediWatch is a Qt 6 desktop monitoring application for hospital patient vitals. It provides real-time tracking of heart rate, SpO2, temperature, blood pressure, respiration, alerts, patient management, activity logging, and theme settings.

## Features

- Real-time vital sign simulation and visualization
- Patient records management (add, edit, delete, search)
- Alert tracking and popup notifications
- Activity log and persisted history
- Dashboard summary and charts
- Light/dark theme support

## Prerequisites

- C++17 compatible compiler
- CMake 3.16 or newer
- Qt 6 with `Widgets` and `Charts` modules installed

## Build Instructions

1. Open a terminal in the project directory:
   ```sh
   cd c:\Users\Ayushsingh\Desktop\PIYUSHHHHHHH\react_projects\HealthPulse
   ```
2. Create a build directory:
   ```sh
   mkdir build
   cd build
   ```
3. Generate the build files with CMake:
   ```sh
   cmake ..
   ```
4. Build the application:
   ```sh
   cmake --build .
   ```

## Run the Project

- On Windows, run the generated executable from the build folder:
  ```sh
  .\MediWatch.exe
  ```
- On other platforms, run:
  ```sh
  ./MediWatch
  ```

## Notes

- The project uses Qt resource files for UI and assets.
- Make sure Qt binaries are available on the PATH or use the Qt-provided terminal environment.

## Project Structure

- `main.cpp` — application entry point
- `mainwindow.*` — main UI and window logic
- `AppController.*` — application coordination and business logic
- `Patient*`, `AlertManager*`, `Logger*`, `Database*`, `Sensor*`, `ThemeManager*` — domain and service layers
- `resources.qrc` — Qt resource manifest

## Troubleshooting

- If CMake cannot find Qt, verify your Qt installation and environment settings.
- If the build fails due to missing Qt modules, install Qt 6 and enable `Widgets` / `Charts`.
