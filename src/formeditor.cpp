#include "formeditor.h"
#include "ui_formeditor.h"
#include "mainwindow.h"
#include "dialogbar.h"
#include "dialogeditmma.h"
#include "language.h"
#include "chord.h"
#include "dialoggrooveselection.h"
#include "dialoginputdialog.h"

#include <QInputDialog>
#include <QDebug>
#include <QHeaderView>
#include <QTextCursor>
#include <QScrollBar>
#include <dialoginputdialog.h>
#include <QSqlQuery>
#include <QSqlError>
#include <QMenu>
#include <QSettings>
#include <QDir>

FormEditor::FormEditor(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FormEditor)
{
    ui->setupUi(this);

    Init();
    connect(ui->textEdit,SIGNAL(modify(QString,QString)),this,SLOT(Modify(QString,QString)));
    connect(ui->toolButtonCB,SIGNAL(clicked(bool)),this,SLOT(InsertCB()));
    connect(ui->toolButtonCol,SIGNAL(clicked(bool)),this,SLOT(InsertCol()));
    connect(ui->toolButtonTempo,SIGNAL(clicked(bool)),this,SLOT(InsertTempo()));
    connect(ui->toolButtonTime,SIGNAL(clicked(bool)),this,SLOT(InsertTime()));
    connect(ui->toolButtonCS,SIGNAL(clicked(bool)),this,SLOT(InsertCS()));
    connect(ui->toolButtonCT,SIGNAL(clicked(bool)),this,SLOT(InsertCT()));
    connect(ui->toolButtonSOS,SIGNAL(clicked(bool)),this,SLOT(InsertSOS()));
    connect(ui->toolButtonEOS,SIGNAL(clicked(bool)),this,SLOT(InsertEOS()));
    connect(ui->toolButtonSOC,SIGNAL(clicked(bool)),this,SLOT(InsertSOC()));
    connect(ui->toolButtonEOC,SIGNAL(clicked(bool)),this,SLOT(InsertEOC()));
    connect(ui->toolButtonSOV,SIGNAL(clicked(bool)),this,SLOT(InsertSOV()));
    connect(ui->toolButtonEOV,SIGNAL(clicked(bool)),this,SLOT(InsertEOV()));
    connect(ui->toolButtonSOG,SIGNAL(clicked(bool)),this,SLOT(InsertSOG()));
    connect(ui->toolButtonEOG,SIGNAL(clicked(bool)),this,SLOT(InsertEOG()));
    connect(ui->toolButtonAlbum,SIGNAL(clicked(bool)),this,SLOT(InsertAlbum()));
    connect(ui->toolButtonComposer,SIGNAL(clicked(bool)),this,SLOT(InsertComposer()));
    connect(ui->toolButtonArtist,SIGNAL(clicked(bool)),this,SLOT(InsertArtist()));
    connect(ui->toolButtonCopyright,SIGNAL(clicked(bool)),this,SLOT(InsertCopyright()));
    connect(ui->toolButtonYear,SIGNAL(clicked(bool)),this,SLOT(InsertYear()));
    connect(ui->toolButtonKey,SIGNAL(clicked(bool)),this,SLOT(InsertKey()));
    connect(ui->toolButtonDuration,SIGNAL(clicked(bool)),this,SLOT(InsertDuration()));
    connect(ui->toolButtonLyricist,SIGNAL(clicked(bool)),this,SLOT(InsertLyricist()));
    connect(ui->toolButtonArranger,SIGNAL(clicked(bool)),this,SLOT(InsertArranger()));
    connect(ui->toolButtonST,SIGNAL(clicked(bool)),this,SLOT(InsertST()));
    connect(ui->toolButtonT,SIGNAL(clicked(bool)),this,SLOT(InsertT()));
    connect(ui->toolButtonVERSION,SIGNAL(clicked(bool)),this,SLOT(InsertVersion()));
    connect(ui->toolButtonPageBreak,SIGNAL(clicked(bool)),this,SLOT(InsertPageBreak()));
    connect(ui->toolButtonComment,SIGNAL(clicked(bool)),this,SLOT(InsertComment()));
    connect(ui->toolButtonStyle,SIGNAL(clicked(bool)),this,SLOT(InsertStyle()));
    connect(ui->toolButtonCommentItalic,SIGNAL(clicked(bool)),this,SLOT(InsertCommentItalic()));
    connect(ui->toolButtonCommentBox,SIGNAL(clicked(bool)),this,SLOT(InsertCommentBox()));
    connect(ui->toolButtonInsertNewSong,SIGNAL(clicked(bool)),this,SLOT(InsertNewSong()));
    connect(ui->checkBoxLongShort,SIGNAL(clicked(bool)),this,SLOT(ToogleLongShort()));
    
    connect(ui->textEdit,SIGNAL(textChanged()),this,SLOT(TocUpdate()));
    connect(ui->tableWidgetToc,SIGNAL(clicked(QModelIndex)),this,SLOT(TocToText(QModelIndex)));
    connect (m_dialognewsong,SIGNAL(InsertSong(QString,QString,bool,int,double,int,int,QString, DialogNewSong::Insertion)),
             this,SLOT(InsertSong(QString,QString,bool,int,double,int,int,QString,DialogNewSong::Insertion)));
    connect (this,SIGNAL(Copy()),ui->textEdit,SLOT(copy()));
    connect (this,SIGNAL(Cut()),ui->textEdit,SLOT(cut()));
    connect (this,SIGNAL(Paste()),ui->textEdit,SLOT(paste()));
    ui->tableWidgetToc->setContextMenuPolicy(Qt::CustomContextMenu);

    connect(ui->tableWidgetToc,SIGNAL(customContextMenuRequested(QPoint)),this,SLOT(ActionOnSong(QPoint)));


}


/*
	{time:4/120}
	{tempo:4} // pb sur arret
	{columns:2}
	{comment:1}
	{comment_Italic:1}
    {comment_box:1
*/
void FormEditor::setChordLanguage(QString language, QString minor)
{
    m_chordlanguage=language;
    m_minor=minor;
    ui->textEdit->setChordLanguage(language,minor);
}


void FormEditor::Init()
{
    ui->splitterHorizontal->setStretchFactor(0,3);
    ui->splitterHorizontal->setStretchFactor(1,1);
    ui->tableWidgetToc->setColumnCount(1);
    QStringList list;
    list<<tr("Songs list");
    ui->tableWidgetToc->setHorizontalHeaderLabels(list);
    ui->tableWidgetToc->horizontalHeader()->setStretchLastSection(true);
    m_dialognewsong= new DialogNewSong(this);
}


void FormEditor::clear()
{
    ui->textEdit->clear();
}

void FormEditor::append(QString value)
{
    ui->textEdit->append(value );
}

QTextCursor FormEditor::textCursor()
{
    return ui->textEdit->textCursor();
}

void FormEditor::setTextCursor (QTextCursor textcursor)
{
    ui->textEdit->setTextCursor(textcursor);
}

void FormEditor::setText(QString text)

{
    ui->textEdit->setText(text);
    ui->checkBoxLongShort->setChecked(ui->textEdit->document()->toPlainText().contains("{title:",Qt::CaseInsensitive));
}

QTextDocument *FormEditor::document()
{
    return ui->textEdit->document();
}

void FormEditor::SuppressChordInSelection()
{
    ui->textEdit->SuppressChordInSelectedText();
}

void FormEditor::copy()
{
    ui->textEdit->copy();
}


void FormEditor::insertPlainText(QString text, bool addcarriagereturn)
{
    ui->textEdit->insertPlainText(text,addcarriagereturn);
}

void FormEditor::retranslate()
{
    ui->retranslateUi(this);
}

void FormEditor::zoomIn()
{
    ui->textEdit->zoomIn();
}

void FormEditor::zoomOut()
{
    ui->textEdit->zoomOut();
}

bool FormEditor::find(QString text, QTextDocument::FindFlags flag)
{
    return ui->textEdit->find( text,flag);
}

void FormEditor::SortSongByName()
{
   QStringList head;
   QMap< QString,QStringList > doc;
   QString key="___" ;
   for ( auto line : ui->textEdit->document()->toPlainText().split("\n") )
   {
       QRegularExpression reg;
       if ( ui->checkBoxLongShort->isChecked() )
           reg=QRegularExpression("^\\{ *title: *([^}]+)\\}$");
       else
           reg=QRegularExpression("^\\{ *t: *([^}]+)\\}$");
      if (line.contains(reg)) key=line;
      else doc[key]<<line;
   }
   ui->textEdit->clear();
   ui->textEdit->append(doc["___"].join("\n"));
   doc.remove("___");
   QStringList sortedList =doc.keys();
   sortedList.sort(Qt::CaseInsensitive);
   for ( auto key : sortedList)
   {
      // if ( doc[key].at(0)!="{new_Song}")  ui->textEdit->append("{new_Song}\n");
       ui->textEdit->append(key);
       ui->textEdit->append(doc[key].join("\n"));
   }
   if ( ui->textEdit->document()->toPlainText().split("\n").last()== "{new_song}\n" )
   {
               QTextCursor cursor = ui->textEdit->textCursor();
               cursor.movePosition(QTextCursor::End);
               cursor.select(QTextCursor::LineUnderCursor);
               cursor.removeSelectedText();
               cursor.deletePreviousChar(); // Added to trim the newline char when removing last line
     }
}
void FormEditor::SortSontByAuthorAndName()
{
    QStringList head;
    QMap< QString,QStringList > doc;
    QString key="___" ;
    for ( auto line : ui->textEdit->document()->toPlainText().split("\n") )
    {
        QRegularExpression reg1,reg2;
        if ( ui->checkBoxLongShort->isChecked() )
            reg1=QRegularExpression("^\\{ *title: *([^}]+)\\}$");
        else
            reg1=QRegularExpression("^\\{ *st: *([^}]+)\\}$");
        if ( ui->checkBoxLongShort->isChecked() )
            reg2=QRegularExpression("^\\{ *subtitle: *([^}]+)\\}$");
        else
            reg2=QRegularExpression("^\\{ *t: *([^}]+)\\}$");
       if (line.contains(reg1)) key=line;
       else if ( line.contains(reg2) ) key=line+"_"+key;
       else doc[key]<<line;
    }
    ui->textEdit->clear();
    ui->textEdit->append(doc["___"].join("\n"));
    doc.remove("___");
    QStringList sortedList =doc.keys();
    sortedList.sort(Qt::CaseInsensitive);
    for ( auto key : sortedList)
    {

       /// if ( doc[key].at(0)!="{new_Song}")  ui->textEdit->append("{new_Song}\n");
       QString k=key;
       QStringList l=k.split("_");
        if ( l.length()>1) ui->textEdit->append(l.at(1));
        if ( l.length()>0)ui->textEdit->append(l.at(0));
        ui->textEdit->append(doc[key].join("\n"));
    }

}

FormEditor::~FormEditor()
{
    delete ui;
}

void FormEditor::GenericInsertToDelete(QToolButton*w,QString token,QString label1, QString label2 , QString table)
{
    QString selected=ui->textEdit->textCursor().selectedText();
    if (! selected.isEmpty())
    {
        ui->textEdit->textCursor().removeSelectedText();
        ui->textEdit->insertPlainText(QString(token).arg(selected));
    }
    else
    {
        QString val;
        DialogInputDialog d(w);
        d.setValue(label1,label2,table);
        if ( d.exec() == QDialog::Accepted)
        {
            val=d.value();
            if ( !val.isEmpty() )
            {
               ui->textEdit->insertPlainText(QString(token).arg(val));

            }
        }
    }

}
void FormEditor::InsertVersion()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonT,ui->checkBoxLongShort->isChecked()?QString("{version:%1}\n"):QString("{v:%1}\n"),QObject::tr("Enter version"),QObject::tr("Version"),"","");
}

void FormEditor::InsertVersion(QString value)
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonT,ui->checkBoxLongShort->isChecked()?QString("{version:%1}\n"):QString("{v:%1}\n"),QObject::tr("Enter version"),QObject::tr("Version"),value,"");
}

void FormEditor::InsertT()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonT,ui->checkBoxLongShort->isChecked()?QString("{title:%1}\n"):QString("{t:%1}\n"),QObject::tr("Enter title"),QObject::tr("Title"),"","");
}
void FormEditor::InsertT(QString value)
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonT,ui->checkBoxLongShort->isChecked()?QString("{title:%1}\n"):QString("{t:%1}\n"),QObject::tr("Enter title"),QObject::tr("Title"),value,"");
}

void FormEditor::InsertST()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonST,ui->checkBoxLongShort->isChecked()?QString("{subtitle:%1}\n"):QString("{st:%1}\n"),QObject::tr("Enter sub title"),QObject::tr("Sub Title"),"","");
}

void FormEditor::InsertST(QString value)
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonST,ui->checkBoxLongShort->isChecked()?QString("{subtitle:%1}\n"):QString("{st:%1}\n"),QObject::tr("Enter sub title"),QObject::tr("Sub Title"),value,"");
}

void FormEditor::InsertAlbum()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonAlbum,QString("{album:%1}\n"),QObject::tr("Enter album"),QObject::tr("Album"),"","");
}
void FormEditor::InsertAlbum(QString value)
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonAlbum,QString("{album:%1}\n"),QObject::tr("Enter album"),QObject::tr("Album"),value,"");
}

void FormEditor::InsertArtist()
{
   DialogInputDialog:: GenericInsert(ui->textEdit,ui->toolButtonArtist,QString("{artist:%1}\n"),QObject::tr("Enter artist"),QObject::tr("Artist"),"","");
}

void FormEditor::InsertArtist(QString value)
{
   DialogInputDialog:: GenericInsert(ui->textEdit,ui->toolButtonArtist,QString("{artist:%1}\n"),QObject::tr("Enter artist"),QObject::tr("Artist"),value,"");
}

void FormEditor::InsertComposer()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonComposer,QString("{composer:%1}\n"),QObject::tr("Enter composer"),QObject::tr("Composer"),"","");
}
void FormEditor::InsertComposer(QString value)
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonComposer,QString("{composer:%1}\n"),QObject::tr("Enter composer"),QObject::tr("Composer"),value,"");
}
void FormEditor::InsertLyricist()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonLyricist,QString("{lyricist:%1}\n"),QObject::tr("Enter lyricist"),QObject::tr("Lyricist"),"","");
}
void FormEditor::InsertLyricist(QString value)
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonLyricist,QString("{lyricist:%1}\n"),QObject::tr("Enter lyricist"),QObject::tr("Lyricist"),value,"");
}

void FormEditor::InsertArranger()
{
    DialogInputDialog:: GenericInsert(ui->textEdit,ui->toolButtonArranger,QString("{arranger:%1}\n"),QObject::tr("Enter arranger"),QObject::tr("Arranger"),"","");
}
void FormEditor::InsertArranger(QString value)
{
    DialogInputDialog:: GenericInsert(ui->textEdit,ui->toolButtonArranger,QString("{arranger:%1}\n"),QObject::tr("Enter arranger"),QObject::tr("Arranger"),value,"");
}

void FormEditor::InsertCopyright()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonCopyright,QString("{copyright:%1}\n"),QObject::tr("Enter copyright"),QObject::tr("Copyright"),"","");
}
void FormEditor::InsertCopyright(QString value)
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonCopyright,QString("{copyright:%1}\n"),QObject::tr("Enter copyright"),QObject::tr("Copyright"),value,"");
}

void FormEditor::InsertYear()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonYear,QString("{year:%1}\n"),QObject::tr("Enter year"),QObject::tr("Year"),"","");
}


void FormEditor::InsertYear(QString value)
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonYear,QString("{year:%1}\n"),QObject::tr("Enter year"),QObject::tr("Year"),value,"");
}

void FormEditor::InsertCol(QString value) {}
void FormEditor::InsertKey()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonKey,QString("{key:%1}\n"),QObject::tr("Enter key"),QObject::tr("Key"),"","");
}
void FormEditor::InsertKey(QString val)
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonKey,QString("{key:%1}\n"),QObject::tr("Enter key"),QObject::tr("Key"),val,"");
}
void FormEditor::InsertDuration()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonDuration,QString("{duration:%1}\n"),QObject::tr("Enter duration"),QObject::tr("Duration"),"","");
}
void FormEditor::InsertDuration(QString val)
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonDuration,QString("{duration:%1}\n"),QObject::tr("Enter duration"),QObject::tr("Duration"),val,"");
}



void FormEditor::InsertTime()
{
     DialogBar t(this);
     t.setValue("4/4");
     if (t.exec() == QDialog::Accepted)
      {
        QTextCursor cursor = ui->textEdit->textCursor();
        cursor.select(QTextCursor::LineUnderCursor);
        cursor.removeSelectedText();
        ui->textEdit->insertPlainText(QString("{time:%1/%2}\n").arg(t.getNumerator()).arg(t.getDenominator()));
      }
}

void FormEditor::InsertTime(QString time)
{
     DialogBar t(this);
     t.setValue(time);
     if (t.exec() == QDialog::Accepted)
      {
        QTextCursor cursor = ui->textEdit->textCursor();
        cursor.select(QTextCursor::LineUnderCursor);
        cursor.removeSelectedText();
        ui->textEdit->insertPlainText(QString("{time:%1/%2}\n").arg(t.getNumerator()).arg(t.getDenominator()));
      }
}
    

void FormEditor::InsertTempo()
    {
      double i=QInputDialog::getDouble(ui->toolButtonTempo,tr("Enter tempo"),tr("Beats per minute"),120,20,250);
      QTextCursor cursor = ui->textEdit->textCursor();
      cursor.select(QTextCursor::LineUnderCursor);
      cursor.removeSelectedText();
      ui->textEdit->insertPlainText(QString("{tempo:%1}\n").arg(i));
       
    }

void FormEditor::InsertTempo(QString tempo)
    {
      double i=QInputDialog::getDouble(ui->toolButtonTempo,tr("Enter tempo"),tr("Beats per minute"),tempo.toInt(),20,250);
      QTextCursor cursor = ui->textEdit->textCursor();
      cursor.select(QTextCursor::LineUnderCursor);
      cursor.removeSelectedText();
      ui->textEdit->insertPlainText(QString("{tempo:%1}\n").arg(i));
      
    }
void FormEditor::InsertComment()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonComment,ui->checkBoxLongShort->isChecked()?QString("{comment:%1}\n"):QString("{c:%1}"),QObject::tr("Enter comment"),QObject::tr("Comment"),"","");
}

QString FormEditor::FindGrooveCategory(const QString &groove)
{
    QSqlQuery query;

    query.prepare(
        "SELECT Library "
        "FROM MMAGrooves "
        "WHERE Groove = :groove "
        "LIMIT 1");

    query.bindValue(":groove", groove);

    if (!query.exec())
    {
        qWarning() << "FindGrooveCategory:"
                   << query.lastError().text();
        return QString();
    }

    if (query.next())
        return query.value(0).toString();

    return QString();
}

void FormEditor::InsertStyle(QString style)
{
    InsertStyle();
}

void FormEditor::InsertStyle()
{
    QString style;
    QTextCursor cursor = ui->textEdit->textCursor();
    cursor.movePosition(QTextCursor::StartOfBlock);
    cursor.movePosition(QTextCursor::EndOfBlock, QTextCursor::KeepAnchor);
    cursor.select(QTextCursor::LineUnderCursor);
    QString line=cursor.selectedText();
    QRegularExpression re("^\\{style:(.*)\\}$");
    QRegularExpressionMatch match = re.match(line.trimmed());
    if (match.hasMatch())  style = match.captured(1);
    QString category=FindGrooveCategory(style);
    ui->textEdit->setTextCursor(cursor);
    DialogGrooveSelection mDialogGrooveSelection(this);
    mDialogGrooveSelection.SetGroove(style,category);
    connect (&mDialogGrooveSelection,SIGNAL(GrooveName(QString)),this ,SLOT(setGroove(QString)));
    mDialogGrooveSelection.exec();
}


void FormEditor::setGroove(QString value)
{
    if (! value.isEmpty())
    {
        ui->textEdit->textCursor().removeSelectedText();
        ui->textEdit->insertPlainText("{style:"+value+"}\n");
    }}

void FormEditor::InsertCommentItalic()
{
   DialogInputDialog:: GenericInsert(ui->textEdit,ui->toolButtonCommentItalic,ui->checkBoxLongShort->isChecked()?QString("{comment_Italic:%1}\n"):QString("{ci:%1}\n"),QObject::tr("Enter comment"),QObject::tr("Comment italic"),"","");
}

void FormEditor::InsertCommentBox()
{
    DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonCommentBox,ui->checkBoxLongShort->isChecked()?QString("{comment_box:%1}\n"):QString("{ci:%1}\n"),QObject::tr("Enter comment"),QObject::tr("Comment box"),"","");
}


void FormEditor::InsertCol()
{
    QString token=ui->checkBoxLongShort->isChecked()?QString("{columns:%1}\n"):QString("{col:%1}\n");
    int i=QInputDialog::getInt(ui->toolButtonTempo,tr("Enter columns number"),tr("Column number"),1,1,3);
    ui->textEdit->insertPlainText(QString(token).arg(QString("%1").arg(i)));
}



void FormEditor::ReplaceLongShort(  QString a, QString b)
{
    if ( ui->checkBoxLongShort->isChecked())
                 m_buffreplace.replace(a,b,Qt::CaseInsensitive);
             else
                 m_buffreplace.replace(b,a,Qt::CaseInsensitive);
}

void FormEditor::resizeEvent(QResizeEvent *)
{
  ui->tableWidgetToc->setColumnWidth(0,ui->tableWidgetToc->width());
}


void FormEditor::InsertCompress()
    {
        ui->textEdit->insertPlainText("{compress}");

    }

    void FormEditor::InsertCT()
    {
        DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonCT,ui->checkBoxLongShort->isChecked()?QString("{cover_title:%1}\n"):QString("{ct:%1}\n"),QObject::tr("Enter cover title"),QObject::tr("Cover title"),"","");
    }

    void FormEditor::InsertCT(QString value)
    {
        DialogInputDialog::GenericInsert(ui->textEdit,ui->toolButtonCT,ui->checkBoxLongShort->isChecked()?QString("{cover_title:%1}\n"):QString("{ct:%1}\n"),QObject::tr("Enter cover title"),QObject::tr("Cover title"),value,"");
    }



    void FormEditor::InsertCS(QString value)
    {
         DialogInputDialog::GenericInsert(ui->textEdit ,ui->toolButtonCS,ui->checkBoxLongShort->isChecked()?QString("{cover_subtitle:%1}\n"):QString("{cs:%1\n}"),QObject::tr("Enter  cover subtitle"),QObject::tr("Cover Subtitle"),value,"");
    }

    

    void FormEditor::InsertCS()
    {
         DialogInputDialog::GenericInsert(ui->textEdit ,ui->toolButtonCS,ui->checkBoxLongShort->isChecked()?QString("{cover_subtitle:%1}\n"):QString("{cs:%1\n}"),QObject::tr("Enter  cover subtitle"),QObject::tr("Cover Subtitle"),"","");
    }
    

    void FormEditor::InsertEOS()
    {
        ui->textEdit->insertPlainText(ui->checkBoxLongShort->isChecked()?QString("{end_of_solo}\n"):QString("{eos}\n"));
    }


    void FormEditor::InsertSOS()
    {
        ui->textEdit->insertPlainText(ui->checkBoxLongShort->isChecked()?QString("{start_of_solo}\n"):QString("{sos}\n"));
    }

    void FormEditor::InsertPageBreak()
    {
        ui->textEdit->insertPlainText(ui->checkBoxLongShort->isChecked()?QString("{new_page}\n"):QString("{np}\n"));
    }


    void FormEditor::InsertSOC()
    {
        ui->textEdit->insertPlainText(ui->checkBoxLongShort->isChecked()?QString("{start_of_chorus}\n"):QString("{sor}\n"));
    }

    void FormEditor::InsertEOC()
    {
        ui->textEdit->insertPlainText(ui->checkBoxLongShort->isChecked()?QString("{end_of_chorus}\n"):QString("{eor}\n"));
    }

    void FormEditor::InsertSOV()
    {
        ui->textEdit->insertPlainText(ui->checkBoxLongShort->isChecked()?QString("{start_of_verse}\n"):QString("{sov}\n"));
    }


    void FormEditor::InsertEOV()
    {
        ui->textEdit->insertPlainText(ui->checkBoxLongShort->isChecked()?QString("{end_of_verse}\n"):QString("{eov}\n"));
    }

    void FormEditor::InsertSOG()
    {
        ui->textEdit->insertPlainText(QString("{start_of_grid}\n"));
    }


    void FormEditor::InsertEOG()
    {
        ui->textEdit->insertPlainText(QString("{end_of_grid}\n"));
    }

    void FormEditor::InsertCB()
    {
       ui->textEdit->insertPlainText(ui->checkBoxLongShort->isChecked()?QString("{column_break}\n"):QString("{colb}\n"));
    }

 

    void FormEditor::ToogleLongShort()
    {
        m_buffreplace=ui->textEdit->toPlainText();
        ReplaceLongShort("{t:","{title:");
        ReplaceLongShort("{st:","{subtitle:" );
        ReplaceLongShort("{ct:","{cover_title:");
        ReplaceLongShort("{cs:","{cover_subtitle:");
        ReplaceLongShort("{col:","{columns:");
        ReplaceLongShort("{colb}","{column_break}");
        ReplaceLongShort("{ns}","{new_song}");
        ReplaceLongShort("{sos}","{start_of_solo}");
        ReplaceLongShort("{eos}","{end_of_solo}");
        ReplaceLongShort("{soc}","{start_of_chorus}");
        ReplaceLongShort("{eoc}","{end_of_chorus}");
        ReplaceLongShort("{sov}","{start_of_verse}");
        ReplaceLongShort("{eov}","{end_of_verse}");
        ReplaceLongShort("{sog}","{start_of_grid}");
        ReplaceLongShort("{eog}","{end_of_grid}");
        ReplaceLongShort("{np}","{new_page}");
        ReplaceLongShort("{c:","{comment:");
        ReplaceLongShort("{ci:","{comment_italic:");
        ReplaceLongShort("{ci:","{comment_italic:");
        ReplaceLongShort("{cb:","{comment_box:");
        ReplaceLongShort("{v:","{version:");
        ReplaceLongShort("{s:","{style:");
        
        
        
        ui->textEdit->setText(m_buffreplace);
    }

   

    void FormEditor::TocUpdate()
    {
        ui->tableWidgetToc->clear();
        ui->tableWidgetToc->setRowCount(0);
        QStringList text=ui->textEdit->toPlainText().split('\n');
        QRegularExpression Title("^\\{(title|t):([^}]+)\\}$",QRegularExpression::CaseInsensitiveOption);
        QRegularExpressionMatch titlematch;
        QStringList toc;
        for ( auto t : text)
        {
            if ( t.contains(Title,&titlematch))
            {
                ui->tableWidgetToc->setRowCount(ui->tableWidgetToc->rowCount()+1);
                ui->tableWidgetToc->setItem(ui->tableWidgetToc->rowCount()-1,0,
                                                  new QTableWidgetItem(titlematch.captured(2).trimmed()));
                toc<<titlematch.captured(2);
            }
        }
        emit Toc(toc);
    }

    void FormEditor::TocToText(QModelIndex index)
    {
        QString text1=index.data().toString();
        text1.remove(QRegularExpression("^ "));
        text1.remove(QRegularExpression(" $"));
        QRegularExpression text;
        if ( ui->checkBoxLongShort->isChecked() )
            text=QRegularExpression(QString("\\{title: *%1\\}").arg(text1));
        else
            text=QRegularExpression(QString("\\{t: *%1\\}").arg(text1));
        ui->textEdit->moveCursor(QTextCursor::End);
        ui->textEdit->find(text,QTextDocument::FindBackward);
        MemorizeTextSelectedSong();
        emit SongSelected(text1);
    }

    void FormEditor::MemorizeTextSelectedSong()
    {
        TextSontMemorized.clear();
        int from =textCursor().position()-textCursor().selectedText().length();
        QRegularExpression nextTitle;
        int correction;
        if ( ui->checkBoxLongShort->isChecked() )
        {
                       nextTitle=QRegularExpression(QString("^ *\\{title:"));
                       correction=7;
        }
        else
        {
                       nextTitle=QRegularExpression(QString("^ *\\{t:"));
                       correction=3;
        }

        int to=(ui->textEdit->find(nextTitle))? textCursor().position(): ui->textEdit->toPlainText().size();
        QString buffer=TextSontMemorized=ui->textEdit->toPlainText();
        TextSontMemorized=buffer.mid(from,to-from-correction);
        ui->textEdit->find(nextTitle,QTextDocument::FindBackward);


    }

    void FormEditor::AskChord( QString chord, QString title)
    {
        QRegularExpression text;
        title.remove(QRegularExpression("^ "));
        title.remove(QRegularExpression(" $"));
        if ( ui->checkBoxLongShort->isChecked() )
            text=QRegularExpression(QString("\\{title: *%1\\}").arg(title));
        else
            text=QRegularExpression(QString("\\{t: *%1\\}").arg(title));
        ui->textEdit->moveCursor(QTextCursor::End);
        ui->textEdit->find(text,QTextDocument::FindBackward);
        Chord ch(chord);
        QString s=QString("[%1").arg(ch.ToLocale(chord));
        ui->textEdit->find(s);
        emit SongSelected(title);
    }



    void FormEditor::InsertNewSong()
    {
        m_dialognewsong->show();
    }


    void FormEditor::InsertSong(QString title,QString subtitle,bool compressed,int column, double tempo,
                                int time1, int time2, QString style,DialogNewSong::Insertion insertmode)
    {
        QRegularExpression text;
        QRegularExpressionMatch textmatch;
        if ( ui->checkBoxLongShort->isChecked() )
            text=QRegularExpression("^\\{ *title: *([^}]+)\\}$");
        else
            text=QRegularExpression("^\\{ *t: *([^}]+)\\}$");

        QString t;
        if (insertmode != DialogNewSong::UnderCursor)
        {
        ui->textEdit->moveCursor(QTextCursor::Start);
        int line=0;
        bool found=false;


        for ( QString t : ui->textEdit->toPlainText().split("\n"))
        {
           if ( t.contains(text) )
           {
               QString tt=textmatch.captured(1).toLower();
               tt.remove(QRegularExpression("^ +"));
               tt.replace("à","a");tt.replace("ä","a");tt.replace("â","a");
               tt.replace("é","e");tt.replace("è","e");tt.replace("ë","e");tt.replace("ê","e");
               tt.replace("ï","i"); tt.replace("î","i");
               tt.replace("ô","o");tt.replace("ö","o");
               tt.replace("û","u");tt.replace("ü","u");tt.replace("ù","u");
               tt.replace("ç","c");
               if ( tt > title.toLower())
                 {
                   found =true ;
                   break;
                 }
           }
           line++;
        }
        QTextCursor cursor;
        if ( found )
         {
          cursor= QTextCursor(ui->textEdit->document()->findBlockByLineNumber(line-1));
          ui->textEdit->setTextCursor(cursor);
         }
        else
           ui->textEdit->moveCursor(QTextCursor::End);




        cursor.movePosition(QTextCursor::StartOfLine);
        cursor.movePosition(QTextCursor::Up,QTextCursor::MoveAnchor,2);
        }
        if ( ui->checkBoxLongShort->isChecked() )
            t=QString("{title:%1}").arg(title);
        else
            t=QString("{t:%2}").arg(title);
        if ( ui->checkBoxLongShort->isChecked() )
            ui->textEdit->textCursor().insertText("{new_song}\n");
        else
            ui->textEdit->textCursor().insertText("{ns}\n");
        ui->textEdit->textCursor().insertText(t+"\n");
        if ( !subtitle.isEmpty())
        {

            if ( ui->checkBoxLongShort->isChecked() )
                t=QString("{subtitle:%1}\n").arg(subtitle);
            else
                t=QString("{st:%2}\n").arg(subtitle);
            ui->textEdit->insertPlainText(t);
        }
        if ( compressed)
        {
            t="{compress}\n";
            ui->textEdit->textCursor().insertText(t);
        }
        if ( column > 1)
        {
            t=QString("{columns:%1}\n").arg(column);
            ui->textEdit->insertPlainText(t);
        }
        t =QString("{time:%1/%2}\n").arg(time1).arg(time2);
        ui->textEdit->insertPlainText(t);
        t =QString("{tempo:%1}\n").arg(tempo);
        ui->textEdit->insertPlainText(t);
        ui->textEdit->insertPlainText(style);
        ui->textEdit->insertPlainText("\n");
    }


QString  FormEditor::getChord( TextEdit * edit)
{
    const int max=10;
    QTextCursor cursor(edit->textCursor());
    cursor.movePosition(QTextCursor::PreviousCharacter,QTextCursor::KeepAnchor,1);
    int pos=max;
    while ( pos != 0  && ! cursor.selectedText().startsWith("["))  {
      cursor.movePosition(QTextCursor::PreviousCharacter,QTextCursor::KeepAnchor,1);
      pos--;
    }
    if (pos == 0 ) return QString(); 
    cursor.movePosition(QTextCursor::NextCharacter,QTextCursor::KeepAnchor,1);
    cursor.clearSelection();
    edit->setTextCursor(cursor);
    pos=max;
    while ( pos != 0  && ! cursor.selectedText().endsWith("]")) 
    {
      cursor.movePosition(QTextCursor::NextCharacter,QTextCursor::KeepAnchor,1);
      pos--;
    }
    if (pos == 0 ) return QString();
    cursor.movePosition(QTextCursor::PreviousCharacter,QTextCursor::KeepAnchor,1);
    edit->setTextCursor(cursor);
    QString ch=cursor.selectedText();
    cursor.removeSelectedText();
    return(ch);
}


void FormEditor::TransposeChord(int numberofchroma, int range)
{
    if ( range == ChordUnderTheCurser )
         {
            QTextCursor cursor = textCursor();
            QString chord=getChord(ui->textEdit);
            if ( ! chord.isEmpty() )
            {
                QString chordalone, fret, rhythm;
                Chord::SplitChord(chord,chordalone,fret,rhythm);
                QString transposedword=Chord::transposeWithLanguage(chordalone,m_chordlanguage,m_minor,numberofchroma)
                                       +rhythm;
                cursor.insertText(transposedword);
            }
         }
    else if (range == AllChordInLine )
         {
           QTextCursor cursor = textCursor();
           cursor.select(QTextCursor::LineUnderCursor);
           QString line=cursor.selectedText();
           cursor.removeSelectedText();
           line=TransposeLineWithChord(line,numberofchroma);
           cursor.insertText(line);
         }
    else if ( range == AllChordInSong)
         {
            QTextCursor cursor = document()->find(QRegularExpression("^\\{(t|title):"),textCursor(),QTextDocument::FindBackward);
            cursor.movePosition(QTextCursor::NextBlock);
            QString line;
            do
            {
              cursor.movePosition(QTextCursor::NextBlock,QTextCursor::KeepAnchor);
              line=cursor.selectedText();
              cursor.removeSelectedText();
              line=TransposeLineWithChord(line,numberofchroma);
              cursor.insertText(line);
            }
            while ( ! cursor.atEnd() && ! line.contains(QRegularExpression("^\\{(t|title):")));
          }
    else if ( range == AllChordInFile )
         {
             QStringList lines=document()->toPlainText().split("\n");
             document()->clear();
             foreach (QString line , lines)
                {
                 line=TransposeLineWithChord(line,numberofchroma);
                 insertPlainText(line);
                }
         }
}

QString FormEditor::TransposeLineWithChord( QString line, int numberofchroma)
{
    QRegularExpression regchord("(\\[[^]]+\\])");
    QRegularExpressionMatch regchordmatch;;
    while ( line.indexOf(regchord,0,&regchordmatch)!=-1)
      {
           QString newchord=regchordmatch.captured(1).replace("[","").replace("]","");
           QString chordalone, fret, rhythm;
           Chord::SplitChord(newchord,chordalone,fret,rhythm);
           QString transposedchord=Chord::transposeWithLanguage(chordalone,m_chordlanguage,m_minor,numberofchroma)
                                    +rhythm;
           line.replace("["+newchord+"]",QString("&lt;%1&gt;").arg(transposedchord));
      }
      line.replace("&lt;","[").replace("&gt;","]");
      return line;
}


void FormEditor::ActionOnSong(QPoint  pos) 
{
    QModelIndex index = ui->tableWidgetToc->indexAt(pos);
    if (!index.isValid())
        return;
    int row = index.row();
    QMenu menu(this);
    QAction *buildAction = menu.addAction(tr("MMA build this song"));
    QAction *copyAction = menu.addAction(tr("MMA Make copy of this song"));
    QAction *editAction = menu.addAction(tr("Edit the MMA file"));
    QAction *playAction = menu.addAction(tr("Play/Stop the song"));
    QAction *convertWavAction = menu.addAction (tr("Convert in Wav"));
    menu.addAction(buildAction);
    menu.addAction(copyAction);
    menu.addAction(editAction);
    menu.addAction(playAction);
    menu.addAction(convertWavAction);
    connect(buildAction, &QAction::triggered,
            this, [this, row]()
    {
        MakeOneSong(row);
    });

    connect(copyAction, &QAction::triggered,
            this, [this, row]()
    {
        CopySong(row);
    }); 
   
    connect(editAction, &QAction::triggered,
            this, [this, row]()
    {
        EditSong(row);
    }); 
    
    connect(playAction, &QAction::triggered,
            this, [this, row]()
    {
        PlayStopSong(row);
    });

    connect(convertWavAction,&QAction::triggered,
        this,[this, row]()
    {
        ConvertMIDIWav(row);
    });

    menu.exec(ui->tableWidgetToc->viewport()->mapToGlobal(pos));
    
    
}


void FormEditor::EditSong( int  )
{
    DialogEditMMA  dial(this);
    QString song=ui->tableWidgetToc->currentItem()->data(0).toString();
    song.remove(" ").remove("'");
    dial.setFileName(song);
    dial.exec();
    
}

void FormEditor::BlankLine() {
    QTextCursor cursor = ui->textEdit->textCursor();
    cursor.select(QTextCursor::LineUnderCursor);
    cursor.removeSelectedText();
}


void FormEditor::CopySong ( int row)
{
  QString song=ui->tableWidgetToc->item(row,0)->text();
  QSettings s;
  song=MainWindow::makeSongFileName(song);
  QString file=QDir(s.value("DestinationDirectoryMMAFiles").toString()).filePath(song+"/"+song+".mma");
  QString filebackup=QDir(s.value("DestinationDirectoryMMAFiles").toString()).filePath(song+"/"+song+".sav");
  if ( QFile(file).exists() ) QFile::copy(file,filebackup);
  
}


void FormEditor::MakeOneSong (int row)
{
  QSettings s;
  QString song=ui->tableWidgetToc->item(row,0)->text();
  song=MainWindow::makeSongFileName(song);
  QString fileSong=QDir(s.value("DestinationDirectoryMMAFiles").toString()).filePath(song+"/"+song+".mma");
  qDebug()<<fileSong;
  emit ConvertOneMMASong(fileSong);
}

void FormEditor::PlayStopSong( int row)
{
  QSettings s;
  QString song=ui->tableWidgetToc->item(row,0)->text();
  song=MainWindow::makeSongFileName(song);
  QString fileSong=QDir(s.value("DestinationDirectoryMMAFiles").toString()).filePath(song+"/"+song+".mma");
  emit PlaySong(fileSong,true);
  
}

void FormEditor:: ConvertMIDIWav(int row)
{
    QSettings s;
    QString song=ui->tableWidgetToc->item(row,0)->text();
    song=MainWindow::makeSongFileName(song);
    QString fileSong=QDir(s.value("DestinationDirectoryMMAFiles").toString()).filePath(song+"/"+song+".mma");
    emit ConvertMMASongWav(fileSong);
}

void FormEditor::Modify(QString value1, QString value2)
{
 if ( value1 == "title") InsertT(value2);
 else if ( value1== "subtitle") InsertST(value2);
 else if ( value1 == "time" ) InsertTime(value2);
 else if ( value1 == "cover_title") InsertCT(value2);
 else if ( value1 == "cover_subtitle") InsertCS(value2);
 else if ( value1 == "version") InsertVersion(value2);
 else if ( value1 == "tempo") InsertTempo(value2);
 else if ( value1 == "copyright") InsertCopyright(value2);
 else if ( value1 == "duration") InsertDuration(value2);
 else if ( value1 == "key") InsertKey(value2);
 else if ( value1 == "style") InsertStyle(value2);
 else if ( value1 == "composer") InsertComposer(value2);
 else if ( value1 == "lyricist") InsertLyricist(value2);
 else if ( value1 == "arranger") InsertArranger(value2);
 else if ( value1 == "artist") InsertArtist(value2);
 else if ( value1 == "year") InsertYear(value2);
 else if ( value1 == "column") InsertCol(value2);
}
