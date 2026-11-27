#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QTextCursor>
#include <QTextCharFormat>
#include <QTextDocument>
#include <QKeyEvent>
#include <QLineEdit>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Настройка SpinBox
    ui->spinBox->setRange(0, 9999);
    ui->spinBox->setKeyboardTracking(false);

    // Отслеживание нажатий клавиш
    ui->spinBox->installEventFilter(this);

    QLineEdit *spinEdit = ui->spinBox->findChild<QLineEdit*>();

    if (spinEdit != nullptr)
    {
        spinEdit->installEventFilter(this);
    }

    // Установка начального шрифта
    ui->fontComboBox->setCurrentFont(QFont("Times New Roman"));

    ui->textEdit->document()->setDefaultFont(
        QFont("Times New Roman", FONT_SIZE));

    // Установка красного цвета
    ui->textEdit->setStyleSheet("color: red;");

    on_textEdit_textChanged();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Добавление текста в начало
void MainWindow::on_lineEdit_returnPressed()
{
    QString text = ui->lineEdit->text();

    QTextCursor cursor = ui->textEdit->textCursor();

    cursor.movePosition(QTextCursor::Start);

    QTextCharFormat format;

    format.setFont(QFont("Times New Roman", FONT_SIZE));
    format.setForeground(Qt::red);

    cursor.insertText(text, format);

    ui->lineEdit->clear();
}

// Добавление числа в конец только после Enter
bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->spinBox ||
        obj == ui->spinBox->findChild<QLineEdit*>())
    {
        if (event->type() == QEvent::KeyPress)
        {
            QKeyEvent *key = static_cast<QKeyEvent*>(event);

            if (key->key() == Qt::Key_Return ||
                key->key() == Qt::Key_Enter)
            {
                if (!key->isAutoRepeat())
                {
                    ui->spinBox->interpretText();

                    int value = ui->spinBox->value();

                    QTextCursor cursor = ui->textEdit->textCursor();

                    cursor.movePosition(QTextCursor::End);

                    QTextCharFormat format;

                    format.setFont(QFont(
                        ui->fontComboBox->currentFont().family(),
                        FONT_SIZE));

                    format.setForeground(Qt::red);

                    cursor.insertText(QString::number(value), format);
                }

                return true;
            }
        }
    }

    return QMainWindow::eventFilter(obj, event);
}

// Изменение шрифта
void MainWindow::on_fontComboBox_currentFontChanged(const QFont &font)
{
    ui->textEdit->document()->setDefaultFont(
        QFont(font.family(), FONT_SIZE));

    ui->textEdit->selectAll();

    ui->textEdit->setFontFamily(font.family());

    ui->textEdit->moveCursor(QTextCursor::End);
}

// Восстановление формата после удаления текста
void MainWindow::on_textEdit_textChanged()
{
    if (ui->textEdit->toPlainText().isEmpty())
    {
        ui->textEdit->setCurrentFont(
            QFont(ui->fontComboBox->currentFont().family(),
                  FONT_SIZE));

        ui->textEdit->setTextColor(Qt::red);
    }
}