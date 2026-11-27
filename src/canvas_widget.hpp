#pragma once

#include <QColor>
#include <QImage>
#include <QPoint>
#include <QWidget>
#include "annotation.hpp"

// Холст для просмотра скриншота и рисования поверх него
class CanvasWidget : public QWidget {
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget *parent = nullptr);

    void setImage(const QImage &image);
    QImage image() const;

    void setTool(ToolType tool);
    ToolType tool() const;

    void setColor(const QColor &color);
    QColor color() const;

    void setThickness(int thickness);
    int thickness() const;

    void undo();
    void clearAnnotations();
    int annotationCount() const;

    // Возвращает исходную картинку с нарисованными аннотациями
    QImage renderAnnotatedImage() const;

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    void drawAnnotation(QPainter &painter, const Annotation &item) const;
    void drawArrow(QPainter &painter, const QPoint &start, const QPoint &end, const QColor &color, int thickness) const;

    QImage m_baseImage;
    AnnotationModel m_model;

    ToolType m_currentTool = ToolType::Rectangle;
    QColor m_currentColor = Qt::red;
    int m_currentThickness = 3;

    bool m_isDrawing = false;
    Annotation m_draft;
};
