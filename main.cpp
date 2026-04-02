#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include "Store.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);

    //? static 必须，不然可能被销毁
    static Store store;
    qmlRegisterSingletonInstance("Store", 1, 0, "UIStore", &store);

    // A发生了什么事，就让B去执行一个行为。 类似 EventEmitter
    //todo 跨线程发送信号， 同步异步情况
    QObject::connect(&store, &Store::btnTextChanged,
                     &store, &Store::doSomething);


    engine.loadFromModule("qmlTest", "Main");

    return QCoreApplication::exec();
}
