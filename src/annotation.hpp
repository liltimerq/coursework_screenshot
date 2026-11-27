#pragma once

#include <QColor>
#include <QPoint>
#include <QString>
#include <QVector>

// Доступные инструменты рисования
enum class ToolType {
    None,
    Rectangle,
    Ellipse,
    Arrow,
    Pencil,
    Text
};

// Одна фигура или надпись на картинке
struct Annotation {
    ToolType type = ToolType::None;
    QColor color = Qt::red;
    int thickness = 3;

    QPoint startPos;
    QPoint endPos;
    QVector<QPoint> points; // точки для линии кистью
    QString text;           // текст для инструмента Text
};

// Хранилище аннотаций и отмена действий
class AnnotationModel {
public:
    void addAnnotation(const Annotation &item);
    void undo();
    void clear();
    bool isEmpty() const;
    int count() const;
    const QVector<Annotation> &items() const;

private:
    QVector<Annotation> m_items;
};
