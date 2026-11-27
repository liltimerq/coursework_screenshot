#pragma once
#include <QThread>
#include <QImage>
#include <QString>

class SaveThread : public QThread {
    Q_OBJECT
public:
    SaveThread(const QImage &image, const QString &path, QObject *parent = nullptr);
protected:
    void run() override;
signals:
    void savedSuccessfully(const QString &path);
private:
    QImage m_image;
    QString m_path;
};
