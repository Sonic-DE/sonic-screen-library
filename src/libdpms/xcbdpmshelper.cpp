// SPDX-FileCopyrightText: 2010 by Dario Freddi <drf@kde.org>
// SPDX-FileCopyrightText: 2015 by Kai Uwe Broulik <kde@privat.broulik.de>
// SPDX-FileCopyrightText: 2015 by Martin Gräßlin <mgraesslin@kde.org>
// SPDX-FileCopyrightText: 2022 Aleix Pol Gonzalez <aleixpol@kde.org>
//
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "xcbdpmshelper_p.h"

#include <QGuiApplication>
#include <QScreen>
#include <QTimer>
#include <QtGui/private/qtx11extras_p.h>

#include <kscreendpms_debug.h>

#include <xcb/dpms.h>

template<typename T>
using ScopedCPointer = QScopedPointer<T, QScopedPointerPodDeleter>;

XcbDpmsHelper::XcbDpmsHelper()
    : AbstractDpmsHelper()
{
    auto *c = QX11Info::connection();

    xcb_prefetch_extension_data(c, &xcb_dpms_id);
    auto *extension = xcb_get_extension_data(c, &xcb_dpms_id);
    if (!extension || !extension->present) {
        qCWarning(KSCREEN_DPMS) << "DPMS extension not available";
        setSupported(false);
        return;
    }

    ScopedCPointer<xcb_dpms_capable_reply_t> capableReply(xcb_dpms_capable_reply(c, xcb_dpms_capable(c), nullptr));
    setSupported(capableReply && capableReply->capable);

    // Disable a default timeout, if any
    xcb_dpms_set_timeouts(QX11Info::connection(), 0, 0, 0);

    // DPMS 1.2 servers tell us when the state changes, also when something else changed it
    ScopedCPointer<xcb_dpms_get_version_reply_t> versionReply(xcb_dpms_get_version_reply(c, xcb_dpms_get_version(c, 1, 2), nullptr));
    if (versionReply && (versionReply->server_major_version > 1 || (versionReply->server_major_version == 1 && versionReply->server_minor_version >= 2))) {
        m_majorOpcode = extension->major_opcode;
        xcb_dpms_select_input(c, XCB_DPMS_EVENT_MASK_INFO_NOTIFY);
        qGuiApp->installNativeEventFilter(this);
    }

    // The current state, once the caller has connected to modeChanged
    QTimer::singleShot(0, this, &XcbDpmsHelper::reportCurrentMode);
}

XcbDpmsHelper::~XcbDpmsHelper()
{
    if (m_majorOpcode && qGuiApp) {
        qGuiApp->removeNativeEventFilter(this);
    }
}

bool XcbDpmsHelper::nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result)
{
    Q_UNUSED(result)
    if (!m_majorOpcode || eventType != "xcb_generic_event_t") {
        return false;
    }
    auto *event = static_cast<xcb_generic_event_t *>(message);
    if ((event->response_type & ~0x80) != XCB_GE_GENERIC) {
        return false;
    }
    auto *genericEvent = reinterpret_cast<xcb_ge_generic_event_t *>(event);
    if (genericEvent->extension != m_majorOpcode || genericEvent->event_type != XCB_DPMS_INFO_NOTIFY) {
        return false;
    }
    auto *notify = reinterpret_cast<xcb_dpms_info_notify_event_t *>(event);
    reportMode(notify->power_level, notify->state);
    return false;
}

void XcbDpmsHelper::reportCurrentMode()
{
    auto *c = QX11Info::connection();
    ScopedCPointer<xcb_dpms_info_reply_t> infoReply(xcb_dpms_info_reply(c, xcb_dpms_info(c), nullptr));
    if (infoReply) {
        reportMode(infoReply->power_level, infoReply->state);
    }
}

void XcbDpmsHelper::reportMode(uint16_t powerLevel, bool enabled)
{
    KScreen::Dpms::Mode mode = KScreen::Dpms::On;
    if (enabled) {
        switch (powerLevel) {
        case XCB_DPMS_DPMS_MODE_STANDBY:
            mode = KScreen::Dpms::Standby;
            break;
        case XCB_DPMS_DPMS_MODE_SUSPEND:
            mode = KScreen::Dpms::Suspend;
            break;
        case XCB_DPMS_DPMS_MODE_OFF:
            mode = KScreen::Dpms::Off;
            break;
        default:
            break;
        }
    }
    const auto screens = qGuiApp->screens();
    for (QScreen *screen : screens) {
        Q_EMIT modeChanged(mode, screen);
    }
}

void XcbDpmsHelper::trigger(KScreen::Dpms::Mode mode, const QList<QScreen *> &screens)
{
    setHasPendingChanges(true);
    auto *c = QX11Info::connection();

    if (screens != qGuiApp->screens()) {
        qCWarning(KSCREEN_DPMS) << "DPMS actions are applied to all screens on X11";
    }

    ScopedCPointer<xcb_dpms_info_reply_t> infoReply(xcb_dpms_info_reply(c, xcb_dpms_info(c), nullptr));

    if (!infoReply) {
        qCWarning(KSCREEN_DPMS) << "Failed to query DPMS state, cannot trigger";
        return;
    }

    xcb_dpms_dpms_mode_t level = XCB_DPMS_DPMS_MODE_ON;
    switch (mode) {
    case KScreen::Dpms::Toggle:
        if (infoReply->power_level == XCB_DPMS_DPMS_MODE_ON) {
            level = XCB_DPMS_DPMS_MODE_OFF;
        } else {
            level = XCB_DPMS_DPMS_MODE_ON;
        }
        break;
    case KScreen::Dpms::Off:
        level = XCB_DPMS_DPMS_MODE_OFF;
        break;
    case KScreen::Dpms::Standby:
        level = XCB_DPMS_DPMS_MODE_STANDBY;
        break;
    case KScreen::Dpms::Suspend:
        level = XCB_DPMS_DPMS_MODE_SUSPEND;
        break;
    case KScreen::Dpms::On:
        level = XCB_DPMS_DPMS_MODE_ON;
        break;
    }

    if (!infoReply->state) {
        xcb_dpms_enable(c);
    }

    xcb_dpms_force_level(c, level);

    setHasPendingChanges(false);
}
