#include "book.h"
#include "library.h"
#include "pdf.h"
#include "shapes.h"
#include "shot.h"
#include <QCommandLineParser>
#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLocalServer>
#include <QLocalSocket>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQuickItem>
#include <QQuickView>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <fcntl.h>
#include <unistd.h>

// run.sh waits for this before it closes the terminal Folio was started from
static void sayReady(bool allGood)
{
    if (!qEnvironmentVariableIsSet("FOLIO_READY")) return;
    qunsetenv("FOLIO_READY");
    puts(allGood ? "ready" : "ready, but there is something to read");
    fflush(stdout);
    const int none = open("/dev/null", O_RDWR);
    dup2(none, 1);
    dup2(none, 2);
    close(none);
}

int main(int argc, char **argv)
{
    QGuiApplication app(argc, argv);
    app.setApplicationName("folio");
    app.setDesktopFileName("folio");
    QCommandLineParser cl;
    cl.setApplicationDescription("Read PDFs as books on a desk");
    cl.addHelpOption();
    cl.addPositionalArgument("path", "PDFs to put on the desk. The first one is opened.", "[path...]");
    QCommandLineOption shot("shot", "Render to a PNG instead of opening a window.", "file[:prop=value,...]");
    QCommandLineOption size("size", "Screenshot size.", "WxH", "1920x1200");
    QCommandLineOption warm("warmup", "Milliseconds to run before a screenshot.", "ms", "2500");
    for (auto *o : { &shot, &size, &warm }) o->setFlags(QCommandLineOption::HiddenFromHelp);
    QCommandLineOption state("state", "File that remembers the room settings.", "file");
    state.setFlags(QCommandLineOption::HiddenFromHelp);
    cl.addOptions({ shot, size, warm, state });
    cl.process(app);

    QStringList pdfs;
    for (const QString &a : cl.positionalArguments()) {
        const QFileInfo fi(a.startsWith("file://") ? QUrl(a).toLocalFile() : a);
        if (!fi.isFile()) { fprintf(stderr, "folio: no such file: %s\n", qPrintable(a)); continue; }
        pdfs << fi.canonicalFilePath();
    }
    if (pdfs.isEmpty() && !cl.positionalArguments().isEmpty()) return 1;

    const bool allGood = pdfs.size() == cl.positionalArguments().size();

    // If Folio is already running, hand the books to it and stop here
    const bool alone = cl.isSet(shot) || cl.isSet(state);
    const QString door = "folio-" + qEnvironmentVariable("USER") + '-' + qEnvironmentVariable("WAYLAND_DISPLAY", qEnvironmentVariable("DISPLAY"));
    if (!alone) {
        QLocalSocket s;
        s.connectToServer(door);
        if (s.waitForConnected(300)) {
            s.write(QJsonDocument(QJsonObject{ { "open", QJsonArray::fromStringList(pdfs) }, { "token", qEnvironmentVariable("XDG_ACTIVATION_TOKEN") } }).toJson(QJsonDocument::Compact));
            s.waitForBytesWritten(1000);
            s.disconnectFromServer();
            if (s.state() != QLocalSocket::UnconnectedState) s.waitForDisconnected(1000);
            sayReady(allGood);
            return 0;
        }
    }

    qmlRegisterType<RoundedBox>("Folio", 1, 0, "RoundedBox");
    qmlRegisterType<Lathe>("Folio", 1, 0, "Lathe");
    qmlRegisterType<Tube>("Folio", 1, 0, "Tube");
    qmlRegisterType<Extrude>("Folio", 1, 0, "Extrude");
    qmlRegisterType<Sheet>("Folio", 1, 0, "Sheet");
    qmlRegisterType<Rose>("Folio", 1, 0, "Rose");
    qmlRegisterType<Leaf>("Folio", 1, 0, "Leaf");
    qmlRegisterType<Stitches>("Folio", 1, 0, "Stitches");
    qmlRegisterType<CoverTexture>("Folio", 1, 0, "CoverTexture");
    qmlRegisterType<PageTexture>("Folio", 1, 0, "PageTexture");
    qmlRegisterType<BookModel>("Folio", 1, 0, "BookModel");
    qmlRegisterType<BookMesh>("Folio", 1, 0, "BookMesh");
    qmlRegisterType<PdfText>("Folio", 1, 0, "PdfText");

    // Files live beside the program: <project>/qml and <project>/assets
    const QString base = QFileInfo(QCoreApplication::applicationFilePath()).canonicalPath();
    // Screenshots start from the defaults and never touch your settings
    QTemporaryDir scratch;
    const QString stateDir = QStandardPaths::writableLocation(QStandardPaths::GenericStateLocation) + "/folio";
    const QString stateFile = cl.isSet(state) ? QFileInfo(cl.value(state)).absoluteFilePath()
                            : cl.isSet(shot) ? scratch.filePath("room.ini") : stateDir + "/room.ini";
    QDir().mkpath(QFileInfo(stateFile).path());
    Library library(cl.isSet(state) ? stateFile + ".books.json" : QFileInfo(stateFile).path() + "/books.json");
    auto setup = [&](QQmlEngine *e) {
        e->rootContext()->setContextProperty("library", &library);
        e->rootContext()->setContextProperty("startPdfs", pdfs);
        e->rootContext()->setContextProperty("autoOpen", !cl.isSet(shot));
        e->rootContext()->setContextProperty("stateFile", QUrl::fromLocalFile(stateFile));
        e->rootContext()->setContextProperty("homeDir", QDir::homePath());
    };
    const QUrl url = QUrl::fromLocalFile(base + "/qml/Main.qml");

    if (cl.isSet(shot)) {
        QQmlEngine engine;
        setup(&engine);
        QQmlComponent c(&engine, url);
        const auto s = cl.value(size).split('x');
        return runShots(c, { s.value(0).toInt(), s.value(1).toInt() }, cl.values(shot), cl.value(warm).toInt());
    }
    QQuickView view;
    setup(view.engine());
    view.setTitle("Folio");
    view.setColor(Qt::black);
    view.setResizeMode(QQuickView::SizeRootObjectToView);
    QObject::connect(view.engine(), &QQmlEngine::quit, &app, &QGuiApplication::quit);
    view.setSource(url);
    if (view.status() == QQuickView::Error) return 1;
    QLocalServer server;
    if (!alone) {
        server.setSocketOptions(QLocalServer::UserAccessOption);
        if (!server.listen(door)) { QLocalServer::removeServer(door); server.listen(door); }     // left over from a crash
        QObject::connect(&server, &QLocalServer::newConnection, &view, [&] {
            auto *s = server.nextPendingConnection();
            QObject::connect(s, &QLocalSocket::disconnected, &view, [&view, s] {
                const auto o = QJsonDocument::fromJson(s->readAll()).object();
                s->deleteLater();
                const QStringList more = o["open"].toVariant().toStringList();
                QMetaObject::invokeMethod(view.rootObject(), "bringBooks", Q_ARG(QVariant, more));
                if (const auto token = o["token"].toString(); !token.isEmpty()) qputenv("XDG_ACTIVATION_TOKEN", token.toUtf8());
                view.requestActivate();
            });
        });
    }
    QObject::connect(view.rootObject(), SIGNAL(titleWanted(QString)), &view, SLOT(setTitle(QString)));
    view.resize(1600, 1000);
    QObject::connect(&view, &QQuickWindow::frameSwapped, &app, [allGood] { sayReady(allGood); }, Qt::ConnectionType(Qt::QueuedConnection | Qt::SingleShotConnection));
    view.show();
    return app.exec();
}
