// GPL 3.0 License
// Copyright (c)2026 Gilles Maire <gilles@gillesmaire.com>
// Project : %PROJECTNAME%
// Filename : dialoggrooveselection.cpp
// Creation date : 10/12/2026
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// THIS FILE IS AUTO GENERATED DO NOT CHANGE MANUALLY.
//
// Source: %GITLOCATION%
//

#include "dialoggrooveselection.h"
#include "ui_dialoggrooveselection.h"
#include <QSettings>
#include <QStringListModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include "grooveratingdelegate.h"


DialogGrooveSelection::DialogGrooveSelection(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogGrooveSelection)
{
    ui->setupUi(this);
    QStringListModel *model = new QStringListModel(this);
    model->setStringList(GetGrooveCategories());
    ui->listViewGroovesTypes->setModel(model);
    ui->listViewGroovesTypes->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->listViewGroovesTypes->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->listViewGroovesTypes->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->listViewGrooveInType->setItemDelegate(
    new GrooveRatingDelegate(ui->listViewGrooveInType));
    connect (ui->listViewGroovesTypes,SIGNAL(clicked(QModelIndex)),this,SLOT(DisplayGrooves(QModelIndex)));
    connect (ui->CheckBoxPreferredType,SIGNAL(clicked()),this,SLOT(SavePreferedType()) );
    connect (ui->buttonBox,SIGNAL(accepted()),this,SLOT(Accepted()));
    connect (ui->buttonBox,SIGNAL(rejected()),this,SLOT(Rejected()));
    
    QSettings s;
    int value=s.value("preferedType").toInt();
    
    QModelIndex index = ui->listViewGroovesTypes->model()->index(value, 0);
    ui->listViewGroovesTypes->setCurrentIndex(index);
    ui->listViewGroovesTypes->scrollTo(index);
    ui->CheckBoxPreferredType->setChecked(true);
    DisplayGrooves(index);
    
}  
void DialogGrooveSelection::SetGroove(const QString &groove,
                                      const QString &grooveType)
{
    Q_UNUSED(grooveType);

    QString target = groove.trimmed();

    if (target.startsWith('{'))
        target.remove(0, 1);

    if (target.endsWith('}'))
        target.chop(1);

    target = target.trimmed();

    if (target.startsWith("style:", Qt::CaseInsensitive))
        target.remove(0, 6);

    QStringList targetParts =
        target.split(QRegularExpression("[/:]"), Qt::SkipEmptyParts);

    if (targetParts.size() != 2)
        return;

    const QString targetFamily = targetParts[0].trimmed();
    const QString targetName = targetParts[1].trimmed();

    QAbstractItemModel *typeModel =
        ui->listViewGroovesTypes->model();

    for (int row = 0; row < typeModel->rowCount(); ++row)
    {
        QModelIndex typeIndex = typeModel->index(row, 0);

        ui->listViewGroovesTypes->setCurrentIndex(typeIndex);
        DisplayGrooves(typeIndex);

        QAbstractItemModel *grooveModel =
            ui->listViewGrooveInType->model();

        for (int grooveRow = 0;
             grooveRow < grooveModel->rowCount();
             ++grooveRow)
        {
            QModelIndex grooveIndex =
                grooveModel->index(grooveRow, 0);

            QString candidate =
                grooveIndex.data().toString().trimmed();

            QStringList candidateParts =
                candidate.split(
                    QRegularExpression("[/:]"),
                    Qt::SkipEmptyParts);

            if (candidateParts.size() != 2)
                continue;

            if (candidateParts[0].trimmed().compare(
                    targetFamily, Qt::CaseInsensitive) == 0
                && candidateParts[1].trimmed().compare(
                    targetName, Qt::CaseInsensitive) == 0)
            {
                ui->listViewGroovesTypes->scrollTo(typeIndex);
                ui->listViewGrooveInType->setCurrentIndex(grooveIndex);
                ui->listViewGrooveInType->scrollTo(grooveIndex);
                return;
            }
        }
    }
}

void DialogGrooveSelection::Accepted()
{
 emit GrooveName(ui->listViewGrooveInType->currentIndex().data().toString());
}

void DialogGrooveSelection::Rejected() 
{

}

DialogGrooveSelection::~DialogGrooveSelection()
{
    delete ui;
}

QString DialogGrooveSelection::getGrooveName() {
    return(ui->listViewGrooveInType->currentIndex().data().toString());
}

void DialogGrooveSelection::SavePreferedType()
{
   QSettings s;
   s.setValue("preferedType", ui->listViewGroovesTypes->selectionModel()->currentIndex().row());
}

void DialogGrooveSelection::DisplayGrooves( QModelIndex index)
{
    QStringList grooves = GetGrooveCategories();
    QString category=grooves.at(index.row());
    QStringList groovesList =GetCategoryGrooves(category);
    auto *model = new QStringListModel(groovesList, this);
    ui->listViewGrooveInType->setModel(model);
}


QStringList DialogGrooveSelection::GetGrooveCategories()
{
    QStringList categories;

    QSqlQuery query;
    query.prepare(
        "SELECT Name "
        "FROM GrooveCategories "
        "ORDER BY SortOrder, Name"
    );

    if (!query.exec())
    {
        qWarning() << "GetGrooveCategories:" << query.lastError().text();
        return categories;
    }

    while (query.next())
        categories << query.value(0).toString();

    return categories;
}


QStringList DialogGrooveSelection::GetCategoryGrooves(const QString &category)
{
    QStringList grooves;

    QSqlQuery query;
    query.prepare(
        "SELECT M.GrooveName "
        "FROM GrooveCategoryMap M "
        "JOIN GrooveCategories C ON C.ID = M.CategoryID "
        "WHERE C.Name = :category "
        "ORDER BY M.GrooveName COLLATE NOCASE"
    );

    query.bindValue(":category", category);

    if (!query.exec())
    {
        qWarning() << "GetCategoryGrooves:"
                   << query.lastError().text();
        return grooves;
    }

    while (query.next())
        grooves << query.value(0).toString();

    return grooves;
}


// QStringList DialogGrooveSelection::GetAvailableMMAStyles()
// {
//   QStringList styles;

//     const QString libPath = "/usr/share/mma/lib";

//     QDirIterator it(
//         libPath,
//         QStringList() << "*.mma",
//         QDir::Files,
//         QDirIterator::Subdirectories
//     );

//     static const QRegularExpression defGrooveRx(
//         R"(^\s*DefGroove\s+([^\s/]+))",
//         QRegularExpression::CaseInsensitiveOption
//     );

//     static const QRegularExpression variantRx(
//         R"((?:End(?:ing)?|Intro|Fill|Plus|Sus)(?:[A-Z0-9]*)$)",
//         QRegularExpression::CaseInsensitiveOption
//     );

//     while (it.hasNext())
//     {
//         const QString fileName = it.next();
//         QFile file(fileName);

//         if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
//             continue;

//         QString relativePath =
//             QDir(libPath).relativeFilePath(fileName);

//         relativePath.chop(4);
//         relativePath.replace(QDir::separator(), '/');

//         const QString library = relativePath.section('/', 0, 0);

//         QTextStream in(&file);

//         while (!in.atEnd())
//         {
//             const QString line = in.readLine();
//             const auto match = defGrooveRx.match(line);

//             if (!match.hasMatch())
//                 continue;

//             const QString grooveName = match.captured(1);

//             if (variantRx.match(grooveName).hasMatch())
//                 continue;

//             const QString style = library + "/" + grooveName;

//             if (!styles.contains(style))
//                 styles << style;
//         }
//     }

//     styles.sort(Qt::CaseInsensitive);

//     return styles;
// }

QStringList DialogGrooveSelection::GetAvailableMMAStyles()
{
    QStringList styles;

    const QString libPath = "/usr/share/mma/lib";

    QDirIterator it(
        libPath,
        QStringList() << "*.mma",
        QDir::Files,
        QDirIterator::Subdirectories
    );

    static const QRegularExpression defGrooveRx(
        R"(^\s*DefGroove\s+([^\s/]+))",
        QRegularExpression::CaseInsensitiveOption
    );

    static const QRegularExpression variantRx(
        R"((?:End(?:ing)?|Intro|Fill|Plus|Sus)(?:[A-Z0-9]*)$|[0-9]+$)",
        QRegularExpression::CaseInsensitiveOption
    );

    while (it.hasNext())
    {
        const QString fileName = it.next();
        QFile file(fileName);

        if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
            continue;

        QString relativePath =
            QDir(libPath).relativeFilePath(fileName);

        relativePath.chop(4);
        relativePath.replace(QDir::separator(), '/');

        const QString library = relativePath.section('/', 0, 0);

        QTextStream in(&file);

        while (!in.atEnd())
        {
            const QString line = in.readLine();
            const auto match = defGrooveRx.match(line);

            if (!match.hasMatch())
                continue;

            const QString grooveName = match.captured(1);

            if (variantRx.match(grooveName).hasMatch())
                continue;

            const QString style = library + "/" + grooveName;

            if (!styles.contains(style))
                styles << style;
        }
    }

    styles.sort(Qt::CaseInsensitive);

    return styles;
}

void DialogGrooveSelection::PopulateGrooveCategoryMap()
{
    QMap<QString, int> categoryIds;

    QSqlQuery categoryQuery;
    categoryQuery.exec(
        "SELECT ID, Name FROM GrooveCategories"
    );

    while (categoryQuery.next())
        categoryIds[categoryQuery.value(1).toString()] =
            categoryQuery.value(0).toInt();

    QMap<QString, QStringList> rules;

    rules["French Chanson"] = {
        "chanson", "musette", "guinguette", "java",
        "frenchwaltz", "balmusette"
    };

    rules["Jazz"] = {
        "jazz", "swing", "bebop", "bigband", "dixie",
        "ragtime", "foxtrot", "charleston"
    };

    rules["Blues"] = {
        "blues", "boogie", "hillcountry"
    };

    rules["Rock"] = {
        "rock", "metal", "punk", "hardrock", "grunge"
    };

    rules["Pop"] = {
        "pop", "ballad", "rb", "r&b", "soul",
        "motown", "bubble"
    };

    rules["Folk / Country"] = {
        "folk", "country", "bluegrass", "western",
        "americana", "celtic"
    };

    rules["Latin"] = {
        "latin", "bossa", "samba", "salsa", "mambo",
        "rumba", "rhumba", "cha", "bolero",
        "merengue", "calypso", "coladeira", "morna",
        "cuban", "son"
    };

    rules["World Music"] = {
        "afro", "reggae", "ska", "zydeco", "desert",
        "world", "oriental", "middleeast"
    };

    rules["Dance"] = {
        "dance", "disco", "techno", "trance", "house",
        "rave", "twist", "jive", "quickstep"
    };

    rules["Classical"] = {
        "classical", "serenade", "hymn", "waltz",
        "march"
    };

    rules["Ambient"] = {
        "ambient", "atmosphere", "soundscape"
    };

    const QStringList styles = GetAvailableMMAStyles();

    QSqlQuery insertQuery;
    insertQuery.prepare(
        "INSERT OR IGNORE INTO GrooveCategoryMap "
        "(CategoryID, GrooveName) "
        "VALUES (:categoryId, :grooveName)"
    );

    for (const QString &style : styles)
    {
        const QString library =
            style.section('/', 0, 0).toLower();

        const QString grooveName =
            style.section('/', 1);

        const QString dbGrooveName =
            library + ":" + grooveName;

        const QString searchText =
            grooveName.toLower();

        QStringList categories;

        if (library == "perso" || library == "personal")
            categories << "Personal";

        for (auto it = rules.cbegin(); it != rules.cend(); ++it)
        {
            for (const QString &keyword : it.value())
            {
                if (searchText.contains(keyword))
                {
                    categories << it.key();
                    break;
                }
            }
        }

        for (const QString &category : categories)
        {
            if (!categoryIds.contains(category))
                continue;

            insertQuery.bindValue(
                ":categoryId", categoryIds[category]);

            insertQuery.bindValue(
                ":grooveName", dbGrooveName);

            if (!insertQuery.exec())
                qWarning() << "PopulateGrooveCategoryMap:"
                           << insertQuery.lastError().text();
        }
    }
}
