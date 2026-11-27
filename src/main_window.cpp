#include "main_window.hpp"
#include <QApplication>
#include <QClipboard>
#include <QColorDialog>
#include <QComboBox>
#include <QFileDialog>
#include <QGuiApplication>
#include <QMessageBox>
#include <QPixmap>
#include <QPushButton>
#include <QScreen>
#include <QScrollArea>
#include <QSpinBox>
#include <QStatusBar>
#include <QTimer>
#include <QToolBar>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setupUi();
    m_db.init();
    setWindowTitle("Скриншоты и аннотации");
    resize(1024, 700);
}

void MainWindow::setupUi() {
    QToolBar *toolbar = addToolBar("Панель инструментов");
    toolbar->setMovable(false);

    QPushButton *shotBtn = new QPushButton("Скриншот", this);
    connect(shotBtn, &QPushButton::clicked, this, &MainWindow::onTakeScreenshot);
    toolbar->addWidget(shotBtn);

    QPushButton *openBtn = new QPushButton("Открыть", this);
    connect(openBtn, &QPushButton::clicked, this, &MainWindow::onOpenImage);
    toolbar->addWidget(openBtn);

    toolbar->addSeparator();

    m_toolCombo = new QComboBox(this);
    m_toolCombo->addItem("Прямоугольник", static_cast<int>(ToolType::Rectangle));
    m_toolCombo->addItem("Эллипс", static_cast<int>(ToolType::Ellipse));
    m_toolCombo->addItem("Стрелка", static_cast<int>(ToolType::Arrow));
    m_toolCombo->addItem("Кисть", static_cast<int>(ToolType::Pencil));
    m_toolCombo->addItem("Текст", static_cast<int>(ToolType::Text));
    connect(m_toolCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onToolChanged);
    toolbar->addWidget(m_toolCombo);

    m_colorBtn = new QPushButton("Цвет", this);
    updateColorButton();
    connect(m_colorBtn, &QPushButton::clicked, this, &MainWindow::onPickColor);
    toolbar->addWidget(m_colorBtn);

    m_thicknessSpin = new QSpinBox(this);
    m_thicknessSpin->setRange(1, 20);
    m_thicknessSpin->setValue(3);
    m_thicknessSpin->setPrefix("Толщина: ");
    connect(m_thicknessSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::onThicknessChanged);
    toolbar->addWidget(m_thicknessSpin);

    toolbar->addSeparator();

    QPushButton *undoBtn = new QPushButton("Отменить", this);
    connect(undoBtn, &QPushButton::clicked, this, &MainWindow::onUndoClicked);
    toolbar->addWidget(undoBtn);

    QPushButton *clearBtn = new QPushButton("Очистить", this);
    connect(clearBtn, &QPushButton::clicked, this, &MainWindow::onClearClicked);
    toolbar->addWidget(clearBtn);

    toolbar->addSeparator();

    QPushButton *copyBtn = new QPushButton("Копировать", this);
    connect(copyBtn, &QPushButton::clicked, this, &MainWindow::onCopyToClipboard);
    toolbar->addWidget(copyBtn);

    QPushButton *saveBtn = new QPushButton("Сохранить", this);
    connect(saveBtn, &QPushButton::clicked, this, &MainWindow::onSaveImage);
    toolbar->addWidget(saveBtn);

    QScrollArea *scrollArea = new QScrollArea(this);
    m_canvas = new CanvasWidget(scrollArea);
    scrollArea->setWidget(m_canvas);
    scrollArea->setWidgetResizable(false);
    setCentralWidget(scrollArea);

    statusBar()->showMessage("Готово");
}

void MainWindow::updateColorButton() {
    m_colorBtn->setStyleSheet(QString("background-color: %1; color: white; padding: 2px 8px;").arg(m_selectedColor.name()));
}

void MainWindow::onTakeScreenshot() {
    hide();
    statusBar()->showMessage("Снимок через 1 сек...", 1500);
    QTimer::singleShot(1000, this, &MainWindow::captureScreenNow);
}

void MainWindow::captureScreenNow() {
    QScreen *screen = QGuiApplication::primaryScreen();
    if (!screen) {
        show();
        QMessageBox::warning(this, "Ошибка", "Не удалось получить экран.");
        return;
    }
    QPixmap shot = screen->grabWindow(0);
    show();
    if (shot.isNull()) {
        QMessageBox::warning(this, "Ошибка", "Скриншот не получился.");
        return;
    }
    m_canvas->setImage(shot.toImage());
    m_canvas->clearAnnotations();
    statusBar()->showMessage("Скриншот сделан", 3000);
}

void MainWindow::onOpenImage() {
    QString path = QFileDialog::getOpenFileName(this, "Открыть картинку", "", "Изображения (*.png *.jpg *.jpeg *.bmp)");
    if (path.isEmpty()) return;
    QImage img(path);
    if (img.isNull()) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл.");
        return;
    }
    m_canvas->setImage(img);
    m_canvas->clearAnnotations();
    statusBar()->showMessage("Файл открыт", 3000);
}

void MainWindow::onSaveImage() {
    QString path = QFileDialog::getSaveFileName(this, "Сохранить картинку", "result.png", "PNG (*.png);;JPEG (*.jpg *.jpeg)");
    if (path.isEmpty()) return;

    QImage result = m_canvas->renderAnnotatedImage();
    if (result.isNull()) {
        QMessageBox::warning(this, "Ошибка", "Нечего сохранять.");
        return;
    }

    SaveThread *thread = new SaveThread(result, path, this);
    connect(thread, &SaveThread::savedSuccessfully, this, [this](const QString &savedPath) {
        m_db.addHistory(savedPath);
        statusBar()->showMessage("Сохранено в " + savedPath, 3000);
    });
    connect(thread, &QThread::finished, thread, &QObject::deleteLater);
    thread->start();
    statusBar()->showMessage("Сохранение в фоне...", 2000);
}

void MainWindow::onCopyToClipboard() {
    QImage result = m_canvas->renderAnnotatedImage();
    QGuiApplication::clipboard()->setImage(result);
    statusBar()->showMessage("Скопировано в буфер", 3000);
}

void MainWindow::onPickColor() {
    QColor chosen = QColorDialog::getColor(m_selectedColor, this, "Выбор цвета");
    if (chosen.isValid()) {
        m_selectedColor = chosen;
        m_canvas->setColor(m_selectedColor);
        updateColorButton();
    }
}

void MainWindow::onThicknessChanged(int value) {
    m_canvas->setThickness(value);
}

void MainWindow::onToolChanged(int index) {
    int toolVal = m_toolCombo->itemData(index).toInt();
    m_canvas->setTool(static_cast<ToolType>(toolVal));
}

void MainWindow::onUndoClicked() {
    m_canvas->undo();
    statusBar()->showMessage("Отменено", 2000);
}

void MainWindow::onClearClicked() {
    m_canvas->clearAnnotations();
    statusBar()->showMessage("Очищено", 2000);
}
