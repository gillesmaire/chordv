// GPL 3.0 License
// Copyright (c)2026 Gilles Maire <gilles@gillesmaire.com>
// Project : %PROJECTNAME%
// Filename : dialoggrooveselection.h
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

#ifndef DIALOGGROOVESELECTION_H
#define DIALOGGROOVESELECTION_H

#include <QDialog>
#include <QModelIndex>

namespace Ui {
class DialogGrooveSelection;
}

class DialogGrooveSelection : public QDialog
{
    Q_OBJECT

public:
    explicit DialogGrooveSelection(QWidget *parent = nullptr);
    ~DialogGrooveSelection();
    QString getGrooveName();

    void SetGroove(const QString &groove, const QString &grooveType);
    static void PopulateGrooveCategoryMap();
private slots:
    void DisplayGrooves(QModelIndex index);
    void SavePreferedType();

    void Accepted();
        void Rejected();

private:
    Ui::DialogGrooveSelection *ui;
    QStringList GetGrooveCategories();
    QStringList GetCategoryGrooves(const QString &category);
    static QStringList GetAvailableMMAStyles();


signals:
    void GrooveName(QString name );
};

#endif // DIALOGGROOVESELECTION_H
