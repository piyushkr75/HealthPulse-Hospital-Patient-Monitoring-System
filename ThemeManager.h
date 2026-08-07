#ifndef THEMEMANAGER_H
#define THEMEMANAGER_H

#include <QApplication>
#include <QString>

class ThemeManager
{
public:
    static void applyTheme(QApplication *app, const QString &themeName);
    static QString normalizeThemeName(const QString &themeName);
    static bool isDarkTheme(const QString &themeName);
};

#endif // THEMEMANAGER_H
