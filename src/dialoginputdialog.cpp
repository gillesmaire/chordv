#include "dialoginputdialog.h"
#include "ui_dialoginputdialog.h"
#include <QSqlQuery>
#include <QSettings>
#include <QDebug>

DialogInputDialog::DialogInputDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogInputDialog)
{
    ui->setupUi(this);
}


QString DialogInputDialog::value()
{
    return ui->lineEdit->text();
}

void DialogInputDialog::setValue(QString label1, QString label2, QString value, QString Name)
{
    setWindowTitle(label1);
    ui->label->setText(label2);
    QSettings s;
    ui->lineEdit->setText(s.value(QString("%1Name").arg(Name)).toString());
    ui->lineEdit->setText(value);
    qDebug()<<"ICI"<<value;
 }

DialogInputDialog::~DialogInputDialog()
{
    delete ui;
}




void DialogInputDialog::GenericInsert(TextEdit *textedit, QToolButton *w, QString token, QString label1, QString label2, QString value, QString table)
{
    QTextCursor cursor = textedit->textCursor();
    QString selected = cursor.selectedText();

    if (!selected.isEmpty())
    {
        cursor.removeSelectedText();
        textedit->setTextCursor(cursor);
        textedit->insertPlainText(QString(token).arg(selected));
    }
    else
    {
        DialogInputDialog d(w);
        d.setValue(label1, label2,value,table);

        if (d.exec() == QDialog::Accepted)
        {
            QString val = d.value();

            if (!val.isEmpty())
            {
                cursor.select(QTextCursor::LineUnderCursor);
                cursor.removeSelectedText();
                textedit->setTextCursor(cursor);
                textedit->insertPlainText(QString(token).arg(val));
            }
        }
    }
}
