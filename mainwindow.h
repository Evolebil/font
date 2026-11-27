#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFont>
#include <QEvent>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;

private slots:
    void on_lineEdit_returnPressed();

    void on_fontComboBox_currentFontChanged(const QFont &font);

    void on_textEdit_textChanged();

private:
    Ui::MainWindow *ui;

    // Константа размера шрифта
    static constexpr int FONT_SIZE = 24;
};

#endif