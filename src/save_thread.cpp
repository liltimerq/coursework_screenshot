#include "save_thread.hpp"

SaveThread::SaveThread(const QImage &image, const QString &path, QObject *parent)
    : QThread(parent), m_image(image), m_path(path) {}

void SaveThread::run() {
    if (m_image.save(m_path)) {
        emit savedSuccessfully(m_path);
    }
}
