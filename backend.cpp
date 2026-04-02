#include "backend.h"

MyModel::MyModel(QObject *parent)
    : QObject(parent)
{
}

QString MyModel::myProperty() const
{
    return m_property;
}

void MyModel::setMyProperty(const QString &property)
{
    if (m_property != property) {
        m_property = property;
        emit myPropertyChanged();
    }
}