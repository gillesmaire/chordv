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
#include <QMenu>
#include <QMessageBox>
#include <QWidgetAction>
#include <QComboBox>

#include "mmahighlighter.h"

DialogEditMMA::DialogEditMMA(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DialogEditMMA)
{
    ui->setupUi(this);
    ui->plainTextEdit->viewport()->installEventFilter(this);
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
QStringList DialogEditMMA::GetMmaInstruments()
{
    return {
        "Piano1", "Piano2", "Piano3", "Honky-TonkPiano",
        "RhodesPiano", "EPiano", "HarpsiChord", "Clavinet",
        "Celesta", "Glockenspiel", "MusicBox", "Vibraphone",
        "Marimba", "Xylophone", "TubularBells", "Santur",
        "Organ1", "Organ2", "Organ3", "ChurchOrgan",
        "ReedOrgan", "Accordion", "Harmonica", "Bandoneon",
        "NylonGuitar", "SteelGuitar", "JazzGuitar", "CleanGuitar",
        "MutedGuitar", "OverDriveGuitar", "DistortionGuitar",
        "GuitarHarmonics", "AcousticBass", "FingeredBass",
        "PickedBass", "FretlessBass", "SlapBass1", "SlapBass2",
        "SynthBass1", "SynthBass2", "Violin", "Viola",
        "ContraBass", "TremoloStrings", "PizzicatoStrings",
        "OrchestralHarp", "Timpani", "Strings", "SlowStrings",
        "SynthStrings1", "SynthStrings2", "ChoirAahs", "VoiceOohs",
        "SynthVox", "OrchestraHit", "Trumpet", "Trombone", "Tuba",
        "MutedTrumpet", "FrenchHorn", "BrassSection", "SynthBrass1",
        "SynthBrass2", "SopranoSax", "AltoSax", "TenorSax",
        "BaritoneSax", "Oboe", "EnglishHorn", "Bassoon", "Clarinet",
        "Piccolo", "Flute", "Recorder", "PanFlute", "BottleBlow",
        "Shakuhachi", "Whistle", "Ocarina", "SquareWave", "SawWave",
        "SynCalliope", "ChifferLead", "Charang", "SoloVoice",
        "5thSawWave", "Bass&Lead", "Fantasia", "WwarmPad",
        "PolySynth", "SpaceVoice", "BowedGlass", "MetalPad",
        "HaloPad", "SweepPad", "IceRain", "SoundTrack", "Crystal",
        "Atmosphere", "Brightness", "Goblins", "EchoDrops",
        "StarTheme", "Sitar", "Banjo", "Shamisen", "Koto", "Kalimba",
        "BagPipe", "Fiddle", "Shanai", "TinkleBell", "AgogoBells",
        "SteelDrums", "WoodBlock", "TaikoDrum", "MelodicTom1",
        "SynthDrum", "ReverseCymbal", "GuitarFretNoise",
        "BreathNoise", "SeaShore", "BirdTweet", "TelephoneRing",
        "HelicopterBlade", "AApplause/Noise", "GunShot"
    };
}

void DialogEditMMA::ShowContextMenu(const QPoint &pos)
{
    QTextCursor cursor = ui->plainTextEdit->cursorForPosition(pos);
    QString line = cursor.block().text();

    QRegularExpression re(R"(\bVoice\s+(\S+))");
    QRegularExpressionMatch match = re.match(line);

    int offset = cursor.position() - cursor.block().position();

    if (match.hasMatch()) {
        int start = match.capturedStart(1);
        int end = match.capturedEnd(1);

        if (offset >= start && offset <= end) {
            cursor.setPosition(cursor.block().position() + start);
            cursor.setPosition(cursor.block().position() + end,
                               QTextCursor::KeepAnchor);

            QMenu menu(this);

            QWidgetAction *widgetAction = new QWidgetAction(&menu);
            QComboBox *combo = new QComboBox(&menu);

            combo->addItems(GetMmaInstruments());
            combo->setMaxVisibleItems(12);
            combo->setFixedWidth(220);
            combo->setEditable(true);
            combo->lineEdit()->setReadOnly(true);
            combo->setCurrentIndex(-1);
            combo->setPlaceholderText("Choisir un instrument...");

            widgetAction->setDefaultWidget(combo);
            menu.addAction(widgetAction);

            connect(combo, &QComboBox::activated,
                    &menu, &QMenu::close);

            menu.exec(ui->plainTextEdit->viewport()->mapToGlobal(pos));

            if (combo->currentIndex() >= 0) {
                cursor.insertText(combo->currentText());
                ui->plainTextEdit->setTextCursor(cursor);
            }

            return;
        }
    }

    QMenu *menu = ui->plainTextEdit->createStandardContextMenu();
    menu->exec(ui->plainTextEdit->viewport()->mapToGlobal(pos));
    delete menu;
}


bool DialogEditMMA::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->plainTextEdit->viewport() &&
        event->type() == QEvent::ContextMenu) {

        QContextMenuEvent *contextEvent =
            static_cast<QContextMenuEvent *>(event);

        ShowContextMenu(contextEvent->pos());
        return true;
    }

    return QDialog::eventFilter(obj, event);
}
