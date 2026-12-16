#ifndef MYSTHEAVEN_BOUNDS_H
#define MYSTHEAVEN_BOUNDS_H

#include <QObject>
#include <QtQml/qqmlregistration.h>

class Bounds : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

  public:
    Q_INVOKABLE double min(double a, double b) const;
    Q_INVOKABLE double min(double a, double b, double c) const;
    Q_INVOKABLE double min(double a, double b, double c, double d) const;
    Q_INVOKABLE double max(double a, double b) const;
    Q_INVOKABLE double max(double a, double b, double c) const;
};

#endif
