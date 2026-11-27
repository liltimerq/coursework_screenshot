#include "canvas_widget.hpp"

#include <QInputDialog>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <QRect>
#include <cmath>

CanvasWidget::CanvasWidget(QWidget *parent)
    : QWidget(parent)
{
    // Стартовый пустой холст, пока не сделали скриншот или не открыли файл
    m_baseImage = QImage(800, 500, QImage::Format_ARGB32);
    m_baseImage.fill(QColor(240, 242, 245));
    setMinimumSize(640, 400);
}

void CanvasWidget::setImage(const QImage &image)
{
    if (image.isNull()) {
        return;
    }
    m_baseImage = image.convertToFormat(QImage::Format_ARGB32);
    resize(m_baseImage.size());
    update();
}

QImage CanvasWidget::image() const
{
    return m_baseImage;
}

void CanvasWidget::setTool(ToolType tool)
{
    m_currentTool = tool;
}

ToolType CanvasWidget::tool() const
{
    return m_currentTool;
}

void CanvasWidget::setColor(const QColor &color)
{
    m_currentColor = color;
}

QColor CanvasWidget::color() const
{
    return m_currentColor;
}

void CanvasWidget::setThickness(int thickness)
{
    if (thickness > 0) {
        m_currentThickness = thickness;
    }
}

int CanvasWidget::thickness() const
{
    return m_currentThickness;
}

void CanvasWidget::undo()
{
    m_model.undo();
    update();
}

void CanvasWidget::clearAnnotations()
{
    m_model.clear();
    update();
}

int CanvasWidget::annotationCount() const
{
    return m_model.count();
}

QImage CanvasWidget::renderAnnotatedImage() const
{
    QImage result = m_baseImage.copy();
    QPainter painter(&result);
    painter.setRenderHint(QPainter::Antialiasing, true);

    for (int i = 0; i < m_model.items().size(); ++i) {
        drawAnnotation(painter, m_model.items()[i]);
    }

    return result;
}

void CanvasWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    if (!m_baseImage.isNull()) {
        painter.drawImage(0, 0, m_baseImage);
    }

    for (int i = 0; i < m_model.items().size(); ++i) {
        drawAnnotation(painter, m_model.items()[i]);
    }

    // Показываем текущую фигуру во время перетаскивания мыши
    if (m_isDrawing && m_draft.type != ToolType::None) {
        drawAnnotation(painter, m_draft);
    }
}

void CanvasWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton || m_currentTool == ToolType::None) {
        return;
    }

    QPoint pos = event->pos();

    // Для текста сразу запрашиваем строку в диалоге
    if (m_currentTool == ToolType::Text) {
        bool ok = false;
        QString text = QInputDialog::getText(this, "Текст", "Введите текст:", QLineEdit::Normal, "", &ok);
        if (ok && !text.trimmed().isEmpty()) {
            Annotation item;
            item.type = ToolType::Text;
            item.color = m_currentColor;
            item.thickness = m_currentThickness;
            item.startPos = pos;
            item.text = text;
            m_model.addAnnotation(item);
            update();
        }
        return;
    }

    m_isDrawing = true;
    m_draft = Annotation();
    m_draft.type = m_currentTool;
    m_draft.color = m_currentColor;
    m_draft.thickness = m_currentThickness;
    m_draft.startPos = pos;
    m_draft.endPos = pos;

    if (m_currentTool == ToolType::Pencil) {
        m_draft.points.append(pos);
    }

    update();
}

void CanvasWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_isDrawing) {
        return;
    }

    QPoint pos = event->pos();
    m_draft.endPos = pos;

    if (m_draft.type == ToolType::Pencil) {
        m_draft.points.append(pos);
    }

    update();
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (!m_isDrawing || event->button() != Qt::LeftButton) {
        return;
    }

    m_draft.endPos = event->pos();
    if (m_draft.type == ToolType::Pencil) {
        m_draft.points.append(event->pos());
    }

    m_model.addAnnotation(m_draft);
    m_isDrawing = false;
    m_draft = Annotation();
    update();
}

void CanvasWidget::drawAnnotation(QPainter &painter, const Annotation &item) const
{
    QPen pen(item.color, item.thickness, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.setPen(pen);
    painter.setBrush(Qt::NoBrush);

    QRect rect(item.startPos, item.endPos);
    rect = rect.normalized();

    if (item.type == ToolType::Rectangle) {
        painter.drawRect(rect);
    } else if (item.type == ToolType::Ellipse) {
        painter.drawEllipse(rect);
    } else if (item.type == ToolType::Arrow) {
        drawArrow(painter, item.startPos, item.endPos, item.color, item.thickness);
    } else if (item.type == ToolType::Pencil) {
        if (item.points.size() > 1) {
            for (int i = 1; i < item.points.size(); ++i) {
                painter.drawLine(item.points[i - 1], item.points[i]);
            }
        } else if (item.points.size() == 1) {
            painter.drawPoint(item.points[0]);
        }
    } else if (item.type == ToolType::Text) {
        QFont font = painter.font();
        font.setPointSize(11 + item.thickness * 2);
        font.setBold(true);
        painter.setFont(font);
        painter.drawText(item.startPos, item.text);
    }
}

void CanvasWidget::drawArrow(QPainter &painter, const QPoint &start, const QPoint &end, const QColor &color, int thickness) const
{
    QPen pen(color, thickness, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    painter.setPen(pen);
    painter.drawLine(start, end);

    double dx = static_cast<double>(end.x() - start.x());
    double dy = static_cast<double>(end.y() - start.y());
    double length = std::hypot(dx, dy);
    if (length < 1.0) {
        return;
    }

    double angle = std::atan2(dy, dx);
    double headLength = 12.0 + thickness * 2.0;
    double headAngle = 0.5;

    QPointF p1(
        end.x() - headLength * std::cos(angle - headAngle),
        end.y() - headLength * std::sin(angle - headAngle)
    );
    QPointF p2(
        end.x() - headLength * std::cos(angle + headAngle),
        end.y() - headLength * std::sin(angle + headAngle)
    );

    painter.drawLine(QPointF(end), p1);
    painter.drawLine(QPointF(end), p2);
}
