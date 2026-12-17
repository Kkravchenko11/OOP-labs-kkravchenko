#ifndef MYSTHEAVEN_CATALOGEDITOR_H
#define MYSTHEAVEN_CATALOGEDITOR_H

#include <QObject>
#include <QVariantList>
#include <memory>
#include "GameCatalog.h"

using namespace std;

class CatalogEditor final : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool dirty READ IsDirty NOTIFY changed)
  public:
    explicit CatalogEditor(QObject *parent = nullptr);
    bool IsDirty() const
    {
        return dirty;
    }
    Q_INVOKABLE QVariantList Query(int type, int difficulty, const QString &name) const;
    Q_INVOKABLE QString Apply(int index, const QStringList &fields);
    Q_INVOKABLE bool Remove(int index);
    Q_INVOKABLE bool Save();
    Q_INVOKABLE bool Load();
  signals:
    void changed();

  private:
    static ComputerGame *Decode(const QStringList &fields);
    static QString Encode(const ComputerGame &item);
    std::unique_ptr<GameCatalog> catalog;
    bool dirty = false;
};
#endif
