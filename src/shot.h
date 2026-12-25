#pragma once
#include <QQuickWindow>
#include <functional>
class QQmlComponent;
// Renders the scene to PNG without opening a window (used for testing).
int runShots(QQmlComponent &component, QSize size, const QStringList &specs, int warmupMs);
