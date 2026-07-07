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

protected:
    void closeEvent(QCloseEvent *event) override;

private:
    QPlainTextEdit *editor;

    QString currentFilePath;
    bool isModified;

    void createMenus();

    void newFile();
    void openFile();
    void saveFile();
    void saveFileAs();

    void onTextChanged();
    void updateWindowTitle();
    bool maybeSave();

};
#endif // MAINWINDOW_H
