/*
 * SPDX-FileCopyrightText: 2014 Daniel Vratil <dvratil@redhat.com>
 *
 * SPDX-License-Identifier: LGPL-2.1-or-later
 *
 */

#include <QDBusConnection>
#include <QGuiApplication>

#include "backendloader.h"

#include <Sonic/Logging/Logging>

SONIC_LOGGING_COMPONENT("org.sonicde.screen-library.backend-launcher")

int main(int argc, char **argv)
{
    Sonic::Logging::install();
    QGuiApplication::setDesktopSettingsAware(false);
    QCoreApplication::setAttribute(Qt::AA_DisableSessionManager);
    QGuiApplication app(argc, argv);

    if (!QDBusConnection::sessionBus().registerService(QStringLiteral("org.kde.KScreen"))) {
        sonicWarning() << "Cannot register org.kde.KScreen service. Another launcher already running?";
        return -1;
    }

    BackendLoader *loader = new BackendLoader;
    if (!loader->init()) {
        return -2;
    }

    const int ret = app.exec();

    // Make sure the backend is destroyed and unloaded before we return (i.e.
    // as long as QApplication object and it's XCB connection still exist
    delete loader;

    return ret;
}
