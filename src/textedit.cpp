#include "textedit.h"

#include "ui_mainwindow.h"
#include "chord.h"
#include "dialogchorddefinition.h"


#include <QDebug>
#include <QShortcut>
#include <QKeySequence>
#include <QClipboard>
#include <QMimeData>


TextEdit::TextEdit(QWidget *parent ): QTextEdit(parent)
{
    new QShortcut(QKeySequence(Qt::Key_F4),this,SLOT(ShowChordInclusionDial()));
    m_editorhightlighter = new EditorHighlighter(document());
}

void TextEdit::insertPlainText(const QString &text, bool carriagereturn)
{
    textCursor().insertText(text);
    //if (  carriagereturn )    textCursor().insertBlock();
}

void TextEdit::setChordLanguage(QString language, QString minor)
{
    m_chordlang=language;
    m_chordminor=minor;
}

void TextEdit::SuppressChordInSelectedText()
{
    cut();
    QClipboard *clipboard = QApplication::clipboard();
    QString originalText = clipboard->text();
    originalText.replace(QRegularExpression("\\[[^]]+\\]"),"");
    insertPlainText(originalText);
}

void TextEdit::wheelEvent(QWheelEvent *e)
{
    if(e->modifiers().testFlag(Qt::ControlModifier))
     {
      if (e->angleDelta().y()>0 ) this->zoomOut();
      else this->zoomIn();
     }
    if ( e->modifiers().testFlag(Qt::ShiftModifier))
     {
        UpDownChord(e);
     }
    else QTextEdit::wheelEvent(e);
}


bool TextEdit::ChordUnderCursor()
{
    QString chord;
    QTextCursor tc=textCursor();
    int column=tc.columnNumber();
    tc.select(QTextCursor::LineUnderCursor);
    QString string =tc.selectedText();
    int i= column ;
    while (--i>0)
    {
        if ( string.at(i)=='[' || string.at(i)==']') break;
    }
    int j=column;
    while ( j < string.length() )
    {
       if ( string.at(j)==']' || string.at(j)=='[')  break;
       j++;
    }
    if (  i >=0 && j < string.length() && string.at(i) == '[' && string.at(j) == ']')
       chord=string.mid(i,j-i+1);
    return !chord.isEmpty();
}

void TextEdit::DeleteOldChordInsertNew(QString newchord)
{
    QString chord;
    QTextCursor tc=textCursor();
    QTextCursor tc1=tc;
    int column=tc.columnNumber();
    tc.select(QTextCursor::LineUnderCursor);
    QString string =tc.selectedText();
    int i= column ;
    while (--i>0)
    {
        if ( string.at(i)=='[' || string.at(i)==']') break;
    }
    int j=column;
    while ( j < string.length() )
    {
       if ( string.at(j)==']' || string.at(j)=='[')  break;
       j++;
    }
    if (  i >=0 && j < string.length() && string.at(i) == '[' && string.at(j) == ']')
       chord=string.mid(i,j-i+1);
    if ( !chord.isEmpty() )
    {
        tc.clearSelection();
        tc=tc1;
        int cr=j-tc.columnNumber();
        int cl=tc.columnNumber()-i;
        for ( int m= 0;m<=cr;m++)tc.deleteChar();
        for ( int m= 0;m<cl;m++)tc.deletePreviousChar();
        tc.insertText(newchord);
        tc.movePosition(QTextCursor::WordLeft,QTextCursor::MoveAnchor,2);
        setTextCursor(tc);
    }

}

void TextEdit::UpDownChord(QWheelEvent *e)
{
    QString chord;
    QTextCursor tc=textCursor();
    QTextCursor tc1=tc;
    int column=tc.columnNumber();
    tc.select(QTextCursor::LineUnderCursor);
    QString string =tc.selectedText();
    int i= column ;
    while (--i>0)
    {
        if ( string.at(i)=='[' || string.at(i)==']') break;
    }
    int j=column;
    while ( j < string.length() )
    {
       if ( string.at(j)==']' || string.at(j)=='[')  break;
       j++;
    }
    if (  i >=0 && j < string.length() && string.at(i) == '[' && string.at(j) == ']')
       chord=string.mid(i,j-i+1);
    if ( !chord.isEmpty() )
    {
        chord=ChordBeatUpDown(chord,e->angleDelta().y()>0);
        tc.clearSelection();
        tc=tc1;
        int cr=j-tc.columnNumber();
        int cl=tc.columnNumber()-i;
        for ( int m= 0;m<=cr;m++)tc.deleteChar();
        for ( int m= 0;m<cl;m++)tc.deletePreviousChar();
        tc.insertText(chord);
        tc.movePosition(QTextCursor::WordLeft,QTextCursor::MoveAnchor,2);
        setTextCursor(tc);
    }
}

QString TextEdit::ChordUnderTheCursor()
{
    QTextCursor tc=textCursor();
    int col=tc.columnNumber();
    tc.select(QTextCursor::LineUnderCursor);
    QString line=tc.selectedText();
    QString lineafter=line.mid(col);

#if QT_VERSION >= 0x060000
    QString linebefore=line.mid(0,col);

#else
    QString linebefore=QStringRef(&line,0,col).toString();
#endif
    qDebug()<<linebefore<<QT_VERSION_STR;
    QStringList afterlist=lineafter.split("]");
    QStringList beforelist=linebefore.split("[");
    if ( beforelist.count()==1 || afterlist.count()==1) return QString();
    QString after=afterlist.first();
    QString before=beforelist.last();
    QString chord=before+after;
    chord.replace(QRegularExpression("[x:][0-9]+"),"");
    return chord;
}
void TextEdit::mouseDoubleClickEvent(QMouseEvent *)
{
  QString line = textCursor().block().text().trimmed();

    QRegularExpression rx("^\\{([^:]+):([^}]*)\\}$");
    QRegularExpressionMatch match = rx.match(line);
    if ( line.startsWith('{'))
    {
        if (match.hasMatch())
         {
             QString mot = match.captured(1).trimmed();
             QString valeur = match.captured(2).trimmed();
             if (mot=="title" || mot =="t" ) emit modify("title") ;
             else if (mot=="cover_title" ||mot =="ct") ;
             else if (mot=="cover_subtitle" || mot == "v") ;
             else if (mot=="subtitle" || mot == "st") ;
             else if (mot=="time") ;
             else if (mot=="tempo") ;
             else if (mot=="style" || mot =="s" ) ;
             else if (mot=="column"|| mot =="c" ) ;  
             else if (mot=="newpage"|| mot =="np" ) ;
             else if (mot=="column_break"|| mot =="cb" ) ;
             else if (mot=="start_of_solo"|| mot =="sos" ) ;
             else if (mot=="end_of_solo"|| mot =="eos" ) ;
             else if (mot=="start_of_chorus"|| mot =="soc" ) ;
             else if (mot=="end_of_chorus"|| mot =="eoc" ) ;
             else if (mot=="start_of_verse"|| mot =="sov" ) ;
             else if (mot=="end_of_verse"|| mot =="eov" ) ;
             else if (mot=="start_of_grid"|| mot =="sog" ) ;
             else if (mot=="end_of_grid"|| mot =="eog" ) ;
             else if (mot=="column_break"|| mot =="cb" ) ;
             else if (mot=="composer") ;
             else if (mot=="lyricist") ;
             else if (mot=="arranger") ;
             else if (mot=="artist") ;
             else if (mot=="album") ;
             else if (mot=="copywright" ) ;
             else if (mot=="year" ) ;
             else if (mot=="duration" ) ;
             else if (mot=="key"|| mot =="" ) ;
             else if (mot=="comment_italic"|| mot =="ci" ) ;
             else if (mot=="comment"|| mot =="c" ) ;
             else if (mot=="version"|| mot =="v" ) ;
        return;
         }
    }
    else ShowChordInclusionDial(ChordUnderTheCursor());

   
}

void TextEdit::insertFromMimeData(const QMimeData *source) {
    if (source->hasText())
        insertPlainText(source->text());
}

void TextEdit::ShowChordInclusionDial( QString chord)
{
    DialogChordDefinition *dial= new DialogChordDefinition(this);
    dial->ActiveInsertButton();
    dial->SetChordLanguage(m_chordlang,m_chordminor);
    connect (dial,SIGNAL(ChordToInsert(QString)),this, SLOT(ChordToInsert(QString)));
    dial->ShowChord(chord);
    dial->exec();
}

void TextEdit::TransPoseChord(int degre, bool par, int range)
{
  Q_UNUSED(degre)
    qWarning()<<"transpose";
  Q_UNUSED(par)
  Q_UNUSED(range)
}

void TextEdit::ChordToInsert(QString chord)
{
    QTextCursor tc=textCursor();
    if ( ! ChordUnderCursor() )
        tc.insertText(chord);
    else
        DeleteOldChordInsertNew(chord);

}

QString TextEdit::ChordBeatUpDown(QString chord, bool up)
{
    chord.replace("[","");
    chord.replace("]","");
    Chord ch(chord,"fr");
    if ( up )
        return QString("[%1]").arg(ch.up());
    else
        return QString("[%1]").arg(ch.down());
}
