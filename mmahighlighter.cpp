// GPL 3.0 License
// Copyright (c)2026 Gilles Maire <gilles@gillesmaire.com>
// Project : %PROJECTNAME%
// Filename : mmahighlighter.cpp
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

#include "mmahighlighter.h"



MMAHighlighter::MMAHighlighter(QTextDocument *parent)
    : QSyntaxHighlighter(parent)
{
    commandFormat.setForeground(QColor("#61AFEF"));
    commandFormat.setFontWeight(QFont::Bold);

    blockFormat.setForeground(QColor("#98C379"));
    blockFormat.setFontWeight(QFont::Bold);

    voiceFormat.setForeground(QColor("#56B6C2"));

    commentFormat.setForeground(QColor("#7F848E"));
    commentFormat.setFontItalic(true);

    numberFormat.setForeground(QColor("#C678DD"));

    chordFormat.setForeground(QColor("#D19A66"));

    const QStringList commands = {
        "Groove", "Tempo", "Time", "MidiMark",
        "MidiFile", "MidiCopyright", "MidiName",
        "Volume", "Voice", "Pan", "RVolume",
        "Accent", "Sequence", "SequenceClear",
        "Riff", "Solo", "Arpeggio"
    };

    for (const QString &command : commands) {
        rules.append({
            QRegularExpression("\\b" + command + "\\b",
                               QRegularExpression::CaseInsensitiveOption),
            commandFormat
        });
    }

    rules.append({
        QRegularExpression("\\b(Begin|End)\\b",
                           QRegularExpression::CaseInsensitiveOption),
        blockFormat
    });

    rules.append({
        QRegularExpression("\\bVoice\\b",
                           QRegularExpression::CaseInsensitiveOption),
        voiceFormat
    });

    rules.append({
        QRegularExpression("\\b\\d+(\\.\\d+)?\\b"),
        numberFormat
    });

    rules.append({
        QRegularExpression("\\b[A-G](#|b)?(m|maj|min|dim|aug|sus)?\\d*\\b"),
        chordFormat
    });
}

void MMAHighlighter::highlightBlock(const QString &text)
{
    for (const HighlightRule &rule : rules) {
        QRegularExpressionMatchIterator it =
            rule.pattern.globalMatch(text);

        while (it.hasNext()) {
            QRegularExpressionMatch match = it.next();

            setFormat(match.capturedStart(),
                      match.capturedLength(),
                      rule.format);
        }
    }

    // Commentaires : tout ce qui suit //
    int commentStart = text.indexOf("//");

    if (commentStart >= 0) {
        setFormat(commentStart,
                  text.length() - commentStart,
                  commentFormat);
    }
}
