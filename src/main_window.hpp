#pragma once
#include <QColor>
#include <QMainWindow>
#include "canvas_widget.hpp"
#include "database.hpp"
#include "save_thread.hpp"

class QComboBox;
class QPushButton;
class QSpinBox;
class QListWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
private slots:
    void onTakeScreenshot();
    void captureScreenNow();
    void onOpenImage();
    void onSaveImage();
    void onCopyToClipboard();
    void onPickColor();
    void onThicknessChanged(int value);
    void onToolChanged(int index);
    void onUndoClicked();
    void onClearClicked();
private:
    void setupUi();
    void updateColorButton();
    CanvasWidget *m_canvas = nullptr;
    QComboBox *m_toolCombo = nullptr;
    QSpinBox *m_thicknessSpin = nullptr;
    QPushButton *m_colorBtn = nullptr;
    QColor m_selectedColor = Qt::red;
    DatabaseManager m_db;
};
