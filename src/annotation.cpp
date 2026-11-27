#include "annotation.hpp"

void AnnotationModel::addAnnotation(const Annotation &item)
{
    if (item.type == ToolType::None) {
        return;
    }
    m_items.append(item);
}

void AnnotationModel::undo()
{
    if (!m_items.isEmpty()) {
        m_items.removeLast();
    }
}

void AnnotationModel::clear()
{
    m_items.clear();
}

bool AnnotationModel::isEmpty() const
{
    return m_items.isEmpty();
}

int AnnotationModel::count() const
{
    return m_items.size();
}

const QVector<Annotation> &AnnotationModel::items() const
{
    return m_items;
}
