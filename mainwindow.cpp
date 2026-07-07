#include "mainwindow.h"
#include <QPlainTextEdit>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    editor = new QPlainTextEdit(this);

    setCentralWidget(editor);

    setWindowTitle("MiniNotes");
    resize(800, 600);
}

MainWindow::~MainWindow()
{

}
