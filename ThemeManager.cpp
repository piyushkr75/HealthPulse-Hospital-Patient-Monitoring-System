#include "ThemeManager.h"

#include <QFile>

namespace {

QString loadResourceStylesheet(const QString &resourcePath)
{
    QFile file(resourcePath);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        return {};
    }
    return QString::fromUtf8(file.readAll());
}

} // namespace

QString ThemeManager::normalizeThemeName(const QString &themeName)
{
    const QString trimmed = themeName.trimmed().toLower();
    if (trimmed == QStringLiteral("dark")
        || trimmed == QStringLiteral("dark-mode")
        || trimmed == QStringLiteral("night")) {
        return QStringLiteral("dark");
    }
    return QStringLiteral("light");
}

bool ThemeManager::isDarkTheme(const QString &themeName)
{
    return normalizeThemeName(themeName) == QStringLiteral("dark");
}

void ThemeManager::applyTheme(QApplication *app, const QString &themeName)
{
    if (!app) {
        return;
    }

    const QString normalized = normalizeThemeName(themeName);
    const QString resourcePath = normalized == QStringLiteral("dark")
        ? QStringLiteral(":/styles_dark.qss")
        : QStringLiteral(":/styles_light.qss");

    const QString stylesheet = loadResourceStylesheet(resourcePath);
    if (!stylesheet.isEmpty()) {
        app->setStyleSheet(stylesheet);
    }

    app->setProperty("mediwatchTheme", normalized);
}
