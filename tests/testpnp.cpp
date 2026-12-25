/*
 *  SPDX-FileCopyrightText: 2013 Alejandro Fiestas Olivares <afiestas@kde.org>
 *  SPDX-FileCopyrightText: 2014 Sebastian Kügler <sebas@kde.org>
 *
 *  SPDX-License-Identifier: LGPL-2.1-or-later
 */

#include "testpnp.h"

#include "../src/configmonitor.h"
#include "../src/edid.h"
#include "../src/getconfigoperation.h"
#include "../src/mode.h"
#include "../src/output.h"

#include <QGuiApplication>
#include <QRect>
#include <QScreen>
#include <Sonic/Logging/Log>
#include <cstdint>

SONIC_LOGGING_COMPONENT("org.sonicde.screen-library.printconfig")
// #include <QX11Info>

using namespace KScreen;

QString typetoString(const Output::Type &type)
{
    switch (type) {
    case Output::Unknown:
        return QStringLiteral("Unknown");
    case Output::Panel:
        return QStringLiteral("Panel (Laptop)");
    case Output::VGA:
        return QStringLiteral("VGA");
    case Output::DVII:
        return QStringLiteral("DVI-I");
    case Output::DVIA:
        return QStringLiteral("DVI-A");
    case Output::DVID:
        return QStringLiteral("DVI-D");
    case Output::HDMI:
        return QStringLiteral("HDMI");
    case Output::TV:
        return QStringLiteral("TV");
    case Output::TVComposite:
        return QStringLiteral("TV-Composite");
    case Output::TVSVideo:
        return QStringLiteral("TV-SVideo");
    case Output::TVComponent:
        return QStringLiteral("TV-Component");
    case Output::TVSCART:
        return QStringLiteral("TV-SCART");
    case Output::TVC4:
        return QStringLiteral("TV-C4");
    case Output::DisplayPort:
        return QStringLiteral("DisplayPort");
    default:
        return QStringLiteral("Invalid Type");
    };
}

TestPnp::TestPnp(bool monitor, QObject *parent)
    : QObject(parent)
    , m_monitor(monitor)
{
    init();
}

TestPnp::~TestPnp()
{
}

void TestPnp::init()
{
    connect(new KScreen::GetConfigOperation(), &KScreen::GetConfigOperation::finished, this, &TestPnp::configReady);
}

void TestPnp::configReady(KScreen::ConfigOperation *op)
{
    m_config = qobject_cast<KScreen::GetConfigOperation *>(op)->config();
    if (!m_config) {
        sonicDebug() << "Config is invalid, probably backend couldn't load";
        qApp->quit();
        return;
    }
    if (!m_config->screen()) {
        sonicDebug() << "No screen in the configuration, broken backend";
        qApp->quit();
        return;
    }

    print();
    if (m_monitor) {
        ConfigMonitor::instance()->addConfig(m_config);
    } else {
        qApp->quit();
    }
}

void TestPnp::print()
{
    sonicDebug() << "Screen:";
    sonicDebug() << "\tmaxSize:" << m_config->screen()->maxSize();
    sonicDebug() << "\tminSize:" << m_config->screen()->minSize();
    sonicDebug() << "\tcurrentSize:" << m_config->screen()->currentSize();

    const OutputList outputs = m_config->outputs();
    for (const OutputPtr &output : outputs) {
        sonicDebug() << "\n-----------------------------------------------------\n";
        sonicDebug() << "Id: " << output->id();
        sonicDebug() << "Name: " << output->name();
        sonicDebug() << "Type: " << typetoString(output->type());
        sonicDebug() << "Connected: " << output->isConnected();
        if (!output->isConnected()) {
            continue;
        }
        sonicDebug() << "Enabled: " << output->isEnabled();
        sonicDebug() << "Priority: " << output->priority();
        sonicDebug() << "Rotation: " << output->rotation();
        sonicDebug() << "Pos: " << output->pos();
        sonicDebug() << "MMSize: " << output->sizeMm();
        if (output->currentMode()) {
            sonicDebug() << "Size: " << output->currentMode()->size();
        }
        if (output->clones().isEmpty()) {
            sonicDebug() << "Clones: "
                         << "None";
        } else {
            sonicDebug() << "Clones: " << output->clones().count();
        }
        sonicDebug() << "Mode: " << output->currentModeId();
        sonicDebug() << "Preferred Mode: " << output->preferredModeId();
        sonicDebug() << "Preferred modes: " << output->preferredModes();
        sonicDebug() << "Modes: ";

        const ModeList modes = output->modes();
        for (const ModePtr &mode : modes) {
            sonicDebug() << "\t" << mode->id() << "  " << mode->name() << " " << mode->size() << " " << mode->refreshRate();
        }

        const Edid *const edid = output->edid();
        sonicDebug() << "EDID Info: ";
        if (edid && edid->isValid()) {
            sonicDebug() << "\tDevice ID: " << edid->deviceId();
            sonicDebug() << "\tName: " << edid->name();
            sonicDebug() << "\tVendor: " << edid->vendor();
            sonicDebug() << "\tSerial: " << edid->serial();
            sonicDebug() << "\tEISA ID: " << edid->eisaId();
            sonicDebug() << "\tHash: " << edid->hash();
            sonicDebug() << "\tWidth: " << edid->width();
            sonicDebug() << "\tHeight: " << edid->height();
            sonicDebug() << "\tGamma: " << edid->gamma();
            sonicDebug() << "\tRed: " << edid->red();
            sonicDebug() << "\tGreen: " << edid->green();
            sonicDebug() << "\tBlue: " << edid->blue();
            sonicDebug() << "\tWhite: " << edid->white();
        } else {
            sonicDebug() << "\tUnavailable";
        }
    }
}

#include "moc_testpnp.cpp"
