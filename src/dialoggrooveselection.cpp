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
    QAbstractItemModel *typeModel = ui->listViewGroovesTypes->model();

    QModelIndex typeIndex;

    for (int row = 0; row < typeModel->rowCount(); ++row) {
        QModelIndex index = typeModel->index(row, 0);
        if (index.data().toString() == grooveType) {
            typeIndex = index;
            break;
        }
    }

    if (!typeIndex.isValid())
        return;

    ui->listViewGroovesTypes->setCurrentIndex(typeIndex);
    DisplayGrooves(typeIndex);

    QAbstractItemModel *grooveModel = ui->listViewGrooveInType->model();

    for (int row = 0; row < grooveModel->rowCount(); ++row) {
        QModelIndex index = grooveModel->index(row, 0);
        if (index.data().toString() == groove) {
            ui->listViewGrooveInType->setCurrentIndex(index);
            ui->listViewGrooveInType->scrollTo(index);
            return;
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
    QSettings s;

    s.beginGroup("GrooveCategories");
    QStringList categories = s.childKeys();
    s.endGroup();

    categories.sort(Qt::CaseInsensitive);

    return categories;
}

QStringList DialogGrooveSelection::GetCategoryGrooves(const QString &category)
{
    QSettings s;
    s.beginGroup("GrooveCategories");
    QStringList grooves = s.value(category).toStringList();
    s.endGroup();

    return grooves;
}


