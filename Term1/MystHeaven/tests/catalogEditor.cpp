#include "../CatalogEditor.h"
#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QTemporaryDir>
#include <iostream>

using namespace std;

#define CHECK(test) do { if (!(test)) { std::cerr << #test << " failed\n"; return 1; } } while (false)

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    QTemporaryDir temporary;
    const auto original = QDir::currentPath();
    CHECK(temporary.isValid() && QDir::setCurrent(temporary.path()));
    CHECK(QDir().mkdir("data"));
    CHECK(QFile::copy(original + "/data/mystheaven.txt", "data/mystheaven.txt"));
    CatalogEditor editor;
    CHECK(editor.Load());
    CHECK(editor.Query(0, 0, "").size() == 18);
    CHECK(editor.Query(3, 4, "").isEmpty());
    CHECK(editor.Query(3, 3, "ліс").size() == 1);
    for (int type = 1; type <= 3; ++type)
    {
        const auto row = editor.Query(type, 0, "").first().toMap();
        auto fields = row.value("fields").toStringList();
        CHECK(fields.at(2) == "Кравченко Кіріл");
        if (type == 3)
        {
            CHECK(editor.Apply(-1, fields) == "duplicate");
            fields.replace(4, "5");
            fields.replace(6, "4");
        }
        const int name = type == 3 ? 5 : 4;
        fields.replace(name, "Зразок");
        CHECK(editor.Apply(-1, fields).isEmpty());
        CHECK(editor.IsDirty());
        fields.replace(name, "Тест|Х");
        CHECK(editor.Apply(18, fields) == "invalid");
        CHECK(editor.Query(type, 0, "зразок").size() == 1);
        fields.replace(name, "Оновлено");
        CHECK(editor.Apply(18, fields).isEmpty());
        CHECK(editor.Save() && !editor.IsDirty() && editor.Load());
        CHECK(editor.Query(type, type == 3 ? 4 : 0, "ОНОВЛЕНО").size() == 1);
        CHECK(editor.Remove(18) && !editor.Remove(18));
    }
    CHECK(editor.Save());
    QFile bad("data/encyclopedia.txt");
    CHECK(bad.open(QIODevice::WriteOnly));
    bad.write("Unknown|bad\n");
    bad.close();
    CHECK(!editor.Load() && editor.Query(0, 0, "").size() == 18);
    CHECK(!QFile::exists("data/savegame.txt"));
    CHECK(QDir::setCurrent(original));
    std::cout << "CatalogEditor PASS\n";
}
