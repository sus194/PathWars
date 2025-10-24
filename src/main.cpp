#include <QCoreApplication>
#include <QCommandLineParser>
#include "GameServer.h"

using namespace pw;

int main(int argc, char** argv){
    QCoreApplication app(argc, argv);
    QCoreApplication::setApplicationName("PathWars");
    QCoreApplication::setApplicationVersion("0.1.0");

    QCommandLineParser parser;
    parser.addHelpOption();
    parser.addVersionOption();
    QCommandLineOption portOpt(QStringList() << "p" << "port", "WebSocket port", "port", "12345");
    QCommandLineOption widthOpt(QStringList() << "w" << "width", "Grid width", "width", "40");
    QCommandLineOption heightOpt(QStringList() << "h" << "height", "Grid height", "height", "25");
    parser.addOption(portOpt);
    parser.addOption(widthOpt);
    parser.addOption(heightOpt);
    parser.process(app);

    quint16 port = parser.value(portOpt).toUShort();
    int W = parser.value(widthOpt).toInt();
    int H = parser.value(heightOpt).toInt();

    GameServer server(W,H,6, port, GridType::Square);
    server.start();
    return app.exec();
}
