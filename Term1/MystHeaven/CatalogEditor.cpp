#include "CatalogEditor.h"
#include "FileManager.h"
#include <QFile>
#include <QSaveFile>
#include <QStringList>

using namespace std;

namespace
{
constexpr auto CatalogPath = "data/encyclopedia.txt";
constexpr auto InitialPath = "data/mystheaven.txt";
} // namespace

CatalogEditor::CatalogEditor(QObject *parent)
    : QObject(parent), catalog(std::make_unique<GameCatalog>())
{
}

QString CatalogEditor::Encode(const ComputerGame &item)
{
    char line[LINE_SIZE]{};
    item.ToFileString(line, LINE_SIZE);
    return QString::fromUtf8(line);
}

ComputerGame *CatalogEditor::Decode(const QStringList &f)
{
    const bool level = f.value(0) == "Level";
    const bool hero = f.value(0) == "Warrior";
    if ((!level && !hero && f.value(0) != "Enemy") || f.size() != (level ? 8 : 12))
        return nullptr;
    for (const auto &part : f)
        if (part.contains('|') || part.contains('\n') || part.contains('\r') ||
            part.contains(QChar::Null) || part.contains(QChar::ReplacementCharacter))
            return nullptr;
    auto number = [](const QString &s, int low, int high)
    {
        bool ok = false;
        const int n = s.toInt(&ok);
        return ok && n >= low && n <= high && QString::number(n) == s;
    };
    auto validName = [](const QString &s)
    { return !s.trimmed().isEmpty() && s.toUtf8().size() < NAME_SIZE; };
    if (!validName(f.at(1)) || !validName(f.at(2)) || !number(f.at(3), 1, 9999) ||
        !validName(f.at(level ? 5 : 4)))
        return nullptr;
    if (level)
    {
        if (!number(f.at(4), 1, 9999) || !number(f.at(6), 1, 5) || !number(f.at(7), 0, 999999))
            return nullptr;
    }
    else if (hero)
    {
        if (!number(f.at(5), 1, 99999) || !number(f.at(6), 1, 99999) || !number(f.at(7), 0, 100) ||
            !number(f.at(8), 0, 3) || !number(f.at(10), 0, f.at(5).toInt()) ||
            !number(f.at(11), 0, f.at(6).toInt()))
            return nullptr;
        if (!f.at(9).isEmpty())
        {
            const auto gear = f.at(9).split(';');
            if (gear.size() > 16)
                return nullptr;
            for (const auto &entry : gear)
            {
                const auto parts = entry.split(':');
                if (parts.size() != 3 || !number(parts.first(), 0, 3) || !validName(parts.at(1)) ||
                    !number(parts.last(), 0, 99999))
                    return nullptr;
            }
        }
    }
    else if (!number(f.at(5), 0, 3) || !number(f.at(6), 0, 2) || !number(f.at(7), 0, 3) ||
             !number(f.at(8), 1, 99999) || !number(f.at(9), 0, 99999) ||
             f.at(10).toUtf8().size() >= TEXT_SIZE || !number(f.at(11), 1, 9999))
        return nullptr;
    const QString line = f.join('|');
    const auto bytes = line.toUtf8();
    if (bytes.size() >= LINE_SIZE - 1)
        return nullptr;
    std::unique_ptr<ComputerGame> item(FileManager::ParseLine(bytes.constData()));
    if (!item || Encode(*item) != line)
        return nullptr;
    return item.release();
}

QVariantList CatalogEditor::Query(int type, int difficulty, const QString &name) const
{
    QVariantList rows;
    const int count = catalog->GetCount();
    std::unique_ptr<int[]> matches;
    int size = count;
    if (difficulty > 0)
    {
        matches.reset(new int[count]);
        size = catalog->FindLevelsByDifficulty(difficulty, matches.get(), count);
    }
    for (int n = 0; n < size; ++n)
    {
        const int index = matches ? *(matches.get() + n) : n;
        const auto *item = catalog->Get(index);
        if (type && item->GetEntityType() != type)
            continue;
        const auto title = QString::fromUtf8(item->GetName());
        if (!title.contains(name.trimmed(), Qt::CaseInsensitive))
            continue;
        char description[DESCRIBE_SIZE]{};
        item->Describe(description, DESCRIBE_SIZE);
        rows.append(QVariantMap{{"record", index},
                                {"name", title},
                                {"kind", int(item->GetEntityType())},
                                {"details", QString::fromUtf8(description)},
                                {"fields", Encode(*item).split('|')}});
    }
    return rows;
}

QString CatalogEditor::Apply(int index, const QStringList &fields)
{
    auto *old = catalog->Get(index);
    if (index != -1 && (!old || fields.value(0) != old->KindTag()))
        return "invalid";
    std::unique_ptr<ComputerGame> item(Decode(fields));
    if (!item)
        return "invalid";
    if (item->GetEntityType() == ENTITY_LEVEL)
        for (int i = 0; i < catalog->GetCount(); ++i)
        {
            const auto *other = catalog->Get(i);
            if (i != index && other->GetEntityType() == ENTITY_LEVEL &&
                Encode(*other).section('|', 4, 4) == fields.at(4))
                return "duplicate";
        }
    if (index < 0)
        catalog->Add(item.release());
    else if (catalog->Replace(index, item.get()))
        item.release();
    else
        return "invalid";
    dirty = true;
    emit changed();
    return {};
}

bool CatalogEditor::Remove(int index)
{
    if (!catalog->Remove(index))
        return false;
    dirty = true;
    emit changed();
    return true;
}

bool CatalogEditor::Save()
{
    QSaveFile file(CatalogPath);
    if (!file.open(QIODevice::WriteOnly))
        return false;
    for (int i = 0; i < catalog->GetCount(); ++i)
    {
        const auto row = Encode(*catalog->Get(i)).toUtf8() + '\n';
        if (file.write(row) != row.size())
            return false;
    }
    if (!file.commit())
        return false;
    dirty = false;
    emit changed();
    return true;
}

bool CatalogEditor::Load()
{
    QFile file(QFile::exists(CatalogPath) ? CatalogPath : InitialPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;
    auto next = std::make_unique<GameCatalog>();
    while (!file.atEnd())
    {
        const auto line = file.readLine(LINE_SIZE + 1);
        if (line.isEmpty() || line.size() >= LINE_SIZE)
            return false;
        if (line.startsWith('#') || line.trimmed().isEmpty())
            continue;
        auto fields = QString::fromUtf8(line).trimmed().split('|');
        auto *item = Decode(fields);
        if (!item)
            return false;
        next->Add(item);
    }
    if (file.error() != QFileDevice::NoError)
        return false;
    catalog = std::move(next);
    dirty = false;
    emit changed();
    return true;
}
