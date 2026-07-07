#include "mainwindow.h"
#include <QPlainTextEdit>
#include <QMenuBar>
#include <QMenu>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    editor = new QPlainTextEdit(this);

    setCentralWidget(editor);

    createMenus();

    setWindowTitle("Unitled - MiniNotes");
    resize(800, 600);
}

MainWindow::~MainWindow()
{

}

void MainWindow::createMenus(){

    QMenu *fileMenu = menuBar()->addMenu("&File");

    QAction *newAction = fileMenu->addAction("&New");
    newAction->setShortcut(QKeySequence::New);
    connect(newAction, &QAction::triggered, this, &MainWindow::newFile);

}

void MainWindow::newFile(){
    editor->clear();
    currentFilePath.clear();
    setWindowTitle("Untitled - MiniNotes");
}
