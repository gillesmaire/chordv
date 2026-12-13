// GPL 3.0 License
// Copyright (c)2026 Gilles Maire <gilles@gillesmaire.com>
// Project : %PROJECTNAME%
// Filename : grooveratingdelegate.cpp
// Creation date : 11/12/2026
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


#include "grooveratingdelegate.h"

#include <QPainter>
#include <QMouseEvent>
#include <QApplication>

GrooveRatingDelegate::GrooveRatingDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

int GrooveRatingDelegate::GetRating(const QString &groove) const
{
    QSettings s;
    return s.value("GrooveRatings/" + groove, 0).toInt();
}

void GrooveRatingDelegate::SetRating(const QString &groove, int rating)
{
    QSettings s;
    s.setValue("GrooveRatings/" + groove, rating);
}

QRect GrooveRatingDelegate::StarRect(const QRect &rect, int star) const
{
    const int size = 18;
    const int spacing = 3;
    const int totalWidth = 5 * size + 4 * spacing;

    int x = rect.right() - totalWidth + 1
            + star * (size + spacing);

    int y = rect.center().y() - size / 2;

    return QRect(x, y, size, size);
}


void GrooveRatingDelegate::paint(QPainter *painter,
                                 const QStyleOptionViewItem &option,
                                 const QModelIndex &index) const
{
    painter->save();

    QStyleOptionViewItem opt(option);
    initStyleOption(&opt, index);

    // Reserve space for the stars
    opt.rect.adjust(0, 0, -125, 0);

    QStyle *style = opt.widget
                    ? opt.widget->style()
                    : QApplication::style();

    style->drawControl(QStyle::CE_ItemViewItem,
                       &opt, painter, opt.widget);

    QString groove = index.data(Qt::DisplayRole).toString();
    int rating = GetRating(groove);

    QFont font = painter->font();
    font.setPointSize(16);
    painter->setFont(font);

    for (int i = 0; i < 5; ++i)
    {
        QRect r = StarRect(option.rect, i);

        painter->setPen(i < rating
                        ? QColor(255, 180, 0)
                        : QColor(160, 160, 160));

        painter->drawText(r, Qt::AlignCenter,
                          i < rating ? QStringLiteral("★")
                                     : QStringLiteral("☆"));
    }

    painter->restore();
}



bool GrooveRatingDelegate::editorEvent(QEvent *event,
                                       QAbstractItemModel *model,
                                       const QStyleOptionViewItem &option,
                                       const QModelIndex &index)
{
    Q_UNUSED(model);

    if (event->type() != QEvent::MouseButtonRelease)
        return false;

    auto *mouseEvent = static_cast<QMouseEvent *>(event);

    if (mouseEvent->button() != Qt::LeftButton)
        return false;

    QString groove = index.data(Qt::DisplayRole).toString();

    for (int i = 0; i < 5; ++i)
    {
        if (StarRect(option.rect, i).contains(mouseEvent->position().toPoint()))
        {
            int rating = GetRating(groove);

            // Cliquer sur la note actuelle remet la note à zéro.
            int newRating = (rating == i + 1) ? 0 : i + 1;

            SetRating(groove, newRating);

            emit const_cast<GrooveRatingDelegate *>(this)
                ->sizeHintChanged(index);

            return true;
        }
    }

    return false;
}
