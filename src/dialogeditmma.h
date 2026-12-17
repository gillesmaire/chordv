// GPL 3.0 License
// Copyright (c)2026 Gilles Maire <gilles@gillesmaire.com>
// Project : %PROJECTNAME%
// Filename : dialogeditmma.h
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

#ifndef DIALOGEDITMMA_H
#define DIALOGEDITMMA_H

#include <QDialog>

namespace Ui {
class DialogEditMMA;
}

class DialogEditMMA : public QDialog
{
    Q_OBJECT

public:
    explicit DialogEditMMA(QWidget *parent = nullptr);
    ~DialogEditMMA();
    void setFileName(QString name);

    QStringList GetMmaInstruments();
private slots:
    void Save(bool);
    void SaveAs(bool);
    void Close(bool);
    void Search(bool);
    void SearchBack(bool);
    
protected:

bool eventFilter(QObject *obj, QEvent *event) override;

private:
    Ui::DialogEditMMA *ui;
    QString mFileName;
    bool flags;
    QString mInitialText;
    void ShowContextMenu(const QPoint &pos);
};

#endif // DIALOGEDITMMA_H
