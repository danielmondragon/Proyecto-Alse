#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "databasemanager.h"
#include "reservationmodel.h"







int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    qmlRegisterType<ReservationModel>("App", 1, 0, "ReservationModel");

    DatabaseManager dbm;
    if (!dbm.openDatabase()) {
        qWarning("Failed to open database.");
    }

    ReservationModel model(&dbm);

    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("databaseManager", &dbm);
    engine.rootContext()->setContextProperty("reservationModel", &model);

    const QUrl url(QStringLiteral("qrc:/qml/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
