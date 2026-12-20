#include "dialogbar.h"
#include "ui_dialogbar.h"

DialogBar::DialogBar(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DialogBar)
{
    ui->setupUi(this);
    m_cancel=true;
    connect (ui->pushButtonCancel,SIGNAL(clicked(bool)),this,SLOT(close()));
    connect (ui->pushButtonOk,SIGNAL(clicked(bool)),this,SLOT(Save()));
}

DialogBar::~DialogBar()
{
    delete ui;
}


void DialogBar::Save()
{
    mNumerator = ui->spinBox1->value();
    mDenominator = ui->spinBox2->value();
    m_cancel=false;
    accept();
}

bool DialogBar::canceled()
{
    return m_cancel;
}

void DialogBar::setValue(QString value)
{
    mNumerator = value.split("/").value(0).toInt();
    mDenominator = value.split("/").value(1).toInt();
    ui->spinBox1->setValue(mNumerator);
    ui->spinBox2->setValue(mDenominator);
}

void DialogBar::setValue(int val1, int val2) {
    mNumerator=val1;
    mDenominator=val2;
    ui->spinBox1->setValue(val1);
    ui->spinBox2->setValue(val2);
}
