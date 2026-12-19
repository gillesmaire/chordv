#ifndef DIALOGINPUTDIALOG_H
#define DIALOGINPUTDIALOG_H

#include <QDialog>
#include <QCompleter>
#include <QToolButton>
#include "textedit.h"

namespace Ui {
class DialogInputDialog;
}

class DialogInputDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DialogInputDialog(QWidget *parent = nullptr);
    QString value() ;
    void setValue(QString label1, QString label2, QString Name, QString defaultvalue=QString());
    ~DialogInputDialog();
    static void GenericInsert(TextEdit *textedit,QToolButton*w,QString token,QString label1, QString label2 ,QString defaultvalue, QString table);
private:
    Ui::DialogInputDialog *ui;
    QCompleter *mCompleter;
};

#endif // DIALOGINPUTDIALOG_H
