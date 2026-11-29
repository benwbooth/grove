#include "app.h"
#include <QGuiApplication>
#include <QQuickWindow>
#include <QTimer>
#include <QImage>
static QGuiApplication *app;
void create_app() {
    static int argc = 1;
    static char name[] = "grove-torrent";
    static char *argv[] = {name, nullptr};
    app = new QGuiApplication(argc, argv);
    app->setApplicationName("Grove Torrent");
    app->setDesktopFileName("grove-torrent");
    QQuickWindow::setTextRenderType(QQuickWindow::NativeTextRendering);
    const auto shot = qEnvironmentVariable("GROVE_TORRENT_SCREENSHOT");
    if (!shot.isEmpty()) QTimer::singleShot(1500, app, [shot] {
        for (auto *w : QGuiApplication::allWindows()) {
            if (auto *q = qobject_cast<QQuickWindow *>(w)) {
                app->exit(q->grabWindow().save(shot) ? 0 : 1);
                return;
            }
        }
        app->exit(1);
    });
}
int exec_app() { return app->exec(); }
