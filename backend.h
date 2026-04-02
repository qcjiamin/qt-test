#pragma once

#include <QObject>
#include <QString>

class MyModel : public QObject
{
    Q_OBJECT

    // 属性定义
    Q_PROPERTY(QString myProperty READ myProperty WRITE setMyProperty NOTIFY myPropertyChanged FINAL)

public:
    explicit MyModel(QObject *parent = nullptr);

    QString myProperty() const;
    void setMyProperty(const QString &property);

signals:
    void myPropertyChanged();

private:
    QString m_property;
};