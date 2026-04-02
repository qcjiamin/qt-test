#include "Store.h"
#include <QDebug>

Store::Store(QObject *parent)
    : QObject(parent)
{
    // 构造函数中自动绑定计算属性的修改信号触发逻辑，这样不用在原子属性修改时再手动触发计算属性的修改信号了
    //todo 更高级（你可以做一个“computed 工具”）
    // template<typename... Signals>
    // void bindComputed(QObject* obj, Signals... signals) {
    //     (QObject::connect(obj, signals, obj, &Store::fullNameChanged), ...);
    // }
    connect(this, &Store::btnTextChanged,
            this, &Store::realTextChanged);
}

QColor Store::themeColor() const
{
    return m_themeColor;
}

void Store::setThemeColor(const QColor &color)
{
    if (m_themeColor != color) {
        m_themeColor = color;
        emit themeColorChanged();
    }
}

Store::LayoutMode Store::layoutMode() const
{
    return m_layoutMode;
}

void Store::setLayoutMode(LayoutMode mode)
{
    if (m_layoutMode != mode) {
        m_layoutMode = mode;
        emit layoutModeChanged();
    }
}

QString Store::btnText() const
{
    return m_btnText;
}

void Store::setBtnText(const QString &text)
{
    if (m_btnText != text) {
        m_btnText = text;
        emit btnTextChanged();
        // 重要，需要触发计算属性的修改信号
        // 构造函数中已经绑定自动触发
        // emit realTextChanged();
    }
}

QString Store::realText() const{
    return m_btnText + "real";
}

void Store::doOtherThing(){
    qDebug() << "other";
}

void Store::doSomething(){
    // this->setBtnText("slots");
    qDebug() << "some";
}