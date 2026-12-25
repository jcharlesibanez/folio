#include "shot.h"
#include <QCoreApplication>
#include <QElapsedTimer>
#include <QHash>
#include <QKeyEvent>
#include <QKeySequence>
#include <QOffscreenSurface>
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickRenderControl>
#include <QQuickRenderTarget>
#include <QThread>
#include <QTextStream>
#include <rhi/qrhi.h>
#include <algorithm>

// Each spec is "file.png[:item,item...]", applied in order before the picture is taken:
//   prop=value or room.prop=value   set a property
//   key=Shift+Left                  tap a key       hold=Left/800   hold it for 800 ms
//   wait=500                        let 500 ms pass  call=name/1/0.5  call a function of Main.qml
int runShots(QQmlComponent &component, QSize size, const QStringList &specs, int warmupMs)
{
    QTextStream err(stderr);
    QQuickRenderControl control;
    QQuickWindow window(&control);
    window.setGeometry(0, 0, size.width(), size.height());
    window.contentItem()->setSize(size);
    window.setColor(Qt::black);
    auto *root = qobject_cast<QQuickItem *>(component.create());
    if (!root) { err << component.errorString(); return 1; }
    root->setParentItem(window.contentItem());
    root->setSize(size);
    root->forceActiveFocus();
    if (!control.initialize()) { err << "no graphics device\n"; return 1; }
    QRhi *rhi = control.rhi();
    err << "gpu: " << rhi->driverInfo().deviceName << " (" << rhi->backendName() << ")\n";

    std::unique_ptr<QRhiTexture> tex(rhi->newTexture(QRhiTexture::RGBA8, size, 1, QRhiTexture::RenderTarget | QRhiTexture::UsedAsTransferSource));
    std::unique_ptr<QRhiRenderBuffer> ds(rhi->newRenderBuffer(QRhiRenderBuffer::DepthStencil, size, 1));
    tex->create(); ds->create();
    std::unique_ptr<QRhiTextureRenderTarget> rt(rhi->newTextureRenderTarget({ QRhiColorAttachment(tex.get()), ds.get() }));
    std::unique_ptr<QRhiRenderPassDescriptor> rp(rt->newCompatibleRenderPassDescriptor());
    rt->setRenderPassDescriptor(rp.get());
    rt->create();
    window.setRenderTarget(QQuickRenderTarget::fromRhiRenderTarget(rt.get()));

    QRhiReadbackResult result;
    auto frame = [&](bool read) {
        QCoreApplication::processEvents();
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        control.polishItems();
        control.beginFrame();
        control.sync();
        control.render();
        if (read) {
            auto *u = rhi->nextResourceUpdateBatch();
            u->readBackTexture({ tex.get() }, &result);
            control.commandBuffer()->resourceUpdate(u);
        }
        control.endFrame();
    };
    bool first = true;
    for (const QString &spec : specs) {
        const QString file = spec.section(':', 0, 0);
        for (const QString &kv : spec.section(':', 1).split(',', Qt::SkipEmptyParts)) {
            const QByteArray k = kv.section('=', 0, 0).toUtf8();
            if (k == "key" || k == "hold") {
                static const QHash<QString, QString> named{ { "Comma", "," }, { "Less", "<" }, { "Equal", "=" } };
                const QString name = named.value(kv.section('=', 1).section('/', 0, 0), kv.section('=', 1).section('/', 0, 0));
                const auto kc = QKeySequence(name, QKeySequence::PortableText)[0];
                QString text;
                if (name.size() == 1) text = name.at(0).isLetter() ? name.toLower() : name;
                else if (name.startsWith("Shift+") && name.size() == 7) text = name.mid(6);
                const int ms = k == "hold" ? kv.section('/', 1).toInt() : 0;
                QKeyEvent press(QEvent::KeyPress, kc.key(), kc.keyboardModifiers(), text);
                QCoreApplication::sendEvent(&window, &press);
                QList<double> took;
                for (QElapsedTimer h; !h.isValid() || h.elapsed() < ms;) {
                    if (!h.isValid()) h.start();
                    QElapsedTimer f; f.start(); frame(false); rhi->finish(); took << f.nsecsElapsed() / 1e6;
                    QThread::msleep(2);
                }
                if (ms > 0) {
                    std::sort(took.begin(), took.end());
                    err << "held " << name << ": " << took.size() << " frames, median " << took[took.size() / 2] << " ms, 95% " << took[took.size() * 95 / 100] << " ms, worst " << took.last() << " ms\n";
                }
                QKeyEvent release(QEvent::KeyRelease, kc.key(), kc.keyboardModifiers(), text);
                QCoreApplication::sendEvent(&window, &release);
                continue;
            }
            if (k == "wait") {
                for (QElapsedTimer h; !h.isValid() || h.elapsed() < kv.section('=', 1).toInt();) { if (!h.isValid()) h.start(); frame(false); QThread::msleep(4); }
                continue;
            }
            if (k == "until") {              // until=property: go on once it is true
                QElapsedTimer h; h.start();
                while (!root->property(kv.section('=', 1).toUtf8().constData()).toBool() && h.elapsed() < 8000) { frame(false); QThread::msleep(4); }
                if (h.elapsed() >= 8000) err << "gave up waiting for " << kv.section('=', 1) << "\n";
                continue;
            }
            if (k == "call") {               // call=function/number/number: a function of the scene
                const auto a = kv.section('=', 1).split('/');
                QVariant r;
                const bool ok = a.size() == 1 ? QMetaObject::invokeMethod(root, a[0].toUtf8().constData(), qReturnArg(r))
                              : a.size() == 2 ? QMetaObject::invokeMethod(root, a[0].toUtf8().constData(), qReturnArg(r), QVariant(a[1].toDouble()))
                              : QMetaObject::invokeMethod(root, a[0].toUtf8().constData(), qReturnArg(r), QVariant(a[1].toDouble()), QVariant(a[2].toDouble()));
                if (!ok) err << "no such function: " << a[0] << "\n";
                continue;
            }
            if (k.startsWith("room.")) {
                auto *room = root->property("room").value<QObject *>();
                if (!room || !room->setProperty(k.mid(5), kv.section('=', 1).toDouble())) err << "no such property: " << k << "\n";
                continue;
            }
            if (!root->setProperty(k, QVariant(kv.section('=', 1)))) err << "no such property: " << k << "\n";
        }
        QElapsedTimer t; t.start();
        while (t.elapsed() < (first ? warmupMs : warmupMs / 2)) { frame(false); QThread::msleep(4); }
        first = false;
        frame(true);
        rhi->finish();
        QImage img(reinterpret_cast<const uchar *>(result.data.constData()), size.width(), size.height(), QImage::Format_RGBA8888_Premultiplied);
        const QImage out = rhi->isYUpInFramebuffer() ? img.flipped(Qt::Vertical) : img.copy();
        if (!out.convertToFormat(QImage::Format_RGB888).save(file)) { err << "cannot write " << file << "\n"; return 1; }
        if (auto *room = root->property("room").value<QObject *>(); room && qEnvironmentVariableIsSet("FOLIO_VALUES")) {
            for (const char *v : { "lamp", "warmth", "windowGlow", "ambient", "zoom", "yaw", "pitch", "seatX", "seatY", "seatZ", "sway", "pullX", "pullZ" })
                err << v << "=" << QString::number(room->property(v).toDouble(), 'g', 4) << " ";
            err << "\n";
        }
        // Frame times including a full readback, which forces the GPU to finish (so slightly pessimistic); nudging the camera so every frame is really redrawn
        const double fov = root->property("fov").toDouble();
        QList<double> ms;
        for (int k = 0; k < 40; ++k) { root->setProperty("fov", fov + (k % 2 ? 0.001 : -0.001)); QElapsedTimer f; f.start(); frame(true); rhi->finish(); ms << f.nsecsElapsed() / 1e6; }
        std::sort(ms.begin(), ms.end());
        err << file << "  frame median " << ms[20] << " ms, worst " << ms.last() << " ms\n";
    }
    err.flush();
    delete root;
    return 0;
}
