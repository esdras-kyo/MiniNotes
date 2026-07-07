#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QPlainTextEdit;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    QPlainTextEdit *editor;

    QString currentFilePath;

    void createMenus();

    void newFile();
    void openFile();
    void saveFile();
    void saveFileAs();

};
#endif // MAINWINDOW_H
