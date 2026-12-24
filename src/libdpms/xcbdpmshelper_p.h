//
// SPDX-FileCopyrightText: 2015 by Martin Gräßlin <mgraesslin@kde.org>
//
// SPDX-FileCopyrightText: 2022 Aleix Pol Gonzalez <aleixpol@kde.org>
//
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "abstractdpmshelper_p.h"

#include <QAbstractNativeEventFilter>
#include <QScopedPointer>

class XcbDpmsHelper : public KScreen::AbstractDpmsHelper, public QAbstractNativeEventFilter {
public:
    XcbDpmsHelper();
    ~XcbDpmsHelper() override;

    void trigger(KScreen::Dpms::Mode mode, const QList<QScreen *> &screens) override;

    bool nativeEventFilter(const QByteArray &eventType, void *message, qintptr *result) override;

private:
    // Reports the X server's DPMS state for every screen; X11 has one state for all of them
    void reportMode(uint16_t powerLevel, bool enabled);
    void reportCurrentMode();

    // Major opcode of the DPMS extension, set while the server sends DPMS events (version 1.2)
    uint8_t m_majorOpcode = 0;
};
