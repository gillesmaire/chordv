// GPL 3.0 License
// Copyright (c)2026 Gilles Maire <gilles@gillesmaire.com>
// Project : %PROJECTNAME%
// Filename : dialogeditmma.cpp
// Creation date : 08/12/2026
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

#include "dialogeditmma.h"
#include "ui_dialogeditmma.h"

#include <QSettings>
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include "mmahighlighter.h"

DialogEditMMA::DialogEditMMA(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogEditMMA)
{
    ui->setupUi(this);
    new MMAHighlighter(ui->plainTextEdit->document());
    connect (ui->pushButtonSave,SIGNAL(clicked(bool)),this,SLOT(Save(bool)));
    connect (ui->pushButtonClose,SIGNAL(clicked(bool)),this,SLOT(Close(bool)));
    connect (ui->pushButtonSaveAs,SIGNAL(clicked(bool)),this,SLOT(SaveAs(bool)));
    connect (ui->pushButtonSearch,SIGNAL(clicked(bool)),this,SLOT(Search(bool)));
    connect (ui->PushButtonPrevious,SIGNAL(clicked(bool)),this,SLOT(SearchBack(bool)));
    mInitialText="";
}

DialogEditMMA::~DialogEditMMA()
{ 
   delete ui;
}

void DialogEditMMA::setFileName(QString name) 
{
    QSettings s;
    name.replace(" ","");
    mFileName=QDir(s.value("DestinationDirectoryMMAFiles").toString()).filePath(name.replace(" ","")+"/"+name.replace(" ","")+".mma");
    QFile file(mFileName);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
          
         ui->plainTextEdit->setPlainText(file.readAll());
         file.close();
         mInitialText=ui->plainTextEdit->toPlainText();
    }   
    
}


void DialogEditMMA::Save( bool )
{
   QFile file(mFileName);
    if (file.open(QIODevice::WriteOnly| QIODevice::Text)) {
    file.write(ui->plainTextEdit->toPlainText().toUtf8());
    file.close();
    mInitialText=ui->plainTextEdit->toPlainText();
    }
}

void DialogEditMMA::SaveAs(bool) 
{   QString fileName = QFileDialog::getSaveFileName(this,tr("SaveAs"),
       mFileName, tr("MMA files (*.mma)") );
    if (fileName.isEmpty())
        return;
    mFileName = fileName;
    QFile file(mFileName);
    if (file.open(QIODevice::WriteOnly| QIODevice::Text)) {
    file.write(ui->plainTextEdit->toPlainText().toUtf8());
    file.close();
    mInitialText=ui->plainTextEdit->toPlainText();
    }
}


  void DialogEditMMA::Close(bool)
{

    if (ui->plainTextEdit->toPlainText() != mInitialText) {

        QMessageBox::StandardButton answer =
            QMessageBox::question(
                this,
                tr("Modified file"),
                tr("Do you to save it ?"),
                QMessageBox::Save |
                QMessageBox::Discard |
                QMessageBox::Cancel,
                QMessageBox::Save
            );

        if (answer == QMessageBox::Cancel)
            return;

        if (answer == QMessageBox::Save) {
            Save(false);

            // Si la sauvegarde a échoué, ne pas fermer
            if (ui->plainTextEdit->toPlainText() != mInitialText) 
            
                 return;
        }
    }

    QDialog::accept();
}

void DialogEditMMA::Search(bool)
{
    QString text = ui->lineEditSearch->text();
    if (text.isEmpty())
        return;

    QTextDocument::FindFlags flags;

    if (ui->checkBoxSensitive->isChecked())
        flags |= QTextDocument::FindCaseSensitively;

    if (!ui->plainTextEdit->find(text, flags)) {
        QTextCursor cursor = ui->plainTextEdit->textCursor();
        cursor.movePosition(QTextCursor::Start);
        ui->plainTextEdit->setTextCursor(cursor);

        if (!ui->plainTextEdit->find(text, flags))
            QMessageBox::information(this, tr("Recherche"),
                                     tr("Texte introuvable."));
    }
}

void DialogEditMMA::SearchBack(bool)
{
    QString text = ui->lineEditSearch->text();
    if (text.isEmpty())
        return;

    QTextDocument::FindFlags flags = QTextDocument::FindBackward;

    if (ui->checkBoxSensitive->isChecked())
        flags |= QTextDocument::FindCaseSensitively;

    if (!ui->plainTextEdit->find(text, flags)) {
        QTextCursor cursor = ui->plainTextEdit->textCursor();
        cursor.movePosition(QTextCursor::End);
        ui->plainTextEdit->setTextCursor(cursor);

        if (!ui->plainTextEdit->find(text, flags))
            QMessageBox::information(this, tr("Recherche"),
                                     tr("Texte introuvable."));
    }
}

