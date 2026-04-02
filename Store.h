#pragma once

#include <QObject>
#include <QColor>

class Store : public QObject
{
    Q_OBJECT

    // 主题色
    Q_PROPERTY(QColor themeColor READ themeColor WRITE setThemeColor NOTIFY themeColorChanged)

    // 布局模式（横版 / 竖版）
    Q_PROPERTY(LayoutMode layoutMode READ layoutMode WRITE setLayoutMode NOTIFY layoutModeChanged)
    Q_PROPERTY(QString btnText READ btnText WRITE setBtnText NOTIFY btnTextChanged)
    //why FINAL
    Q_PROPERTY(QString realText READ realText NOTIFY realTextChanged FINAL)

public:
    explicit Store(QObject *parent = nullptr);

    // 布局枚举（关键点：要注册给 QML）
    enum LayoutMode {
        Horizontal,
        Vertical
    };
    Q_ENUM(LayoutMode)

    // getter
    QColor themeColor() const;
    LayoutMode layoutMode() const;
    QString btnText() const;
    QString realText() const;

    // setter
    void setThemeColor(const QColor &color);
    void setLayoutMode(LayoutMode mode);
    void setBtnText(const QString &text);

    Q_INVOKABLE void doOtherThing();

signals:
    void themeColorChanged();
    void layoutModeChanged();
    void btnTextChanged();
    // 计算属性的 notify
    void realTextChanged();

public slots:
    void doSomething();   // 👈 只声明

private:
    QColor m_themeColor = QColor("#409EFF"); // 默认主题色
    LayoutMode m_layoutMode = Horizontal;    // 默认横版
    QString m_btnText ="点击";                // 默认按钮文字
};