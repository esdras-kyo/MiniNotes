#include "mainwindow.h"
#include <QPlainTextEdit>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QFile>
#include <QMessageBox>
#include <QFileInfo>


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

    QAction *openAction = fileMenu->addAction("&Open");
    openAction->setShortcut(QKeySequence::Open);
    connect(openAction, &QAction::triggered, this, &MainWindow::openFile);

    QAction *saveAction = fileMenu->addAction("&Save");
    saveAction->setShortcut(QKeySequence::Save);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveFile);

    QAction *saveAsAction = fileMenu->addAction("Save &As");
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::saveFileAs);

    fileMenu->addSeparator();

    QAction *exitAction = fileMenu->addAction("E&xit");
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

}

void MainWindow::newFile(){
    editor->clear();
    currentFilePath.clear();
    setWindowTitle("Untitled - MiniNotes");
}

void MainWindow::openFile(){
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Open File",
        QString(),
        "Text Files (*.txt);;All Files (*)"
        );

    if(filePath.isEmpty()){
        return;
    }

    QFile file(filePath);

    if(!file.open(QIODevice::ReadOnly | QIODevice::Text)){
        QMessageBox::warning(this, "Error", "Could not open file.");
        return;
    }

    QTextStream in(&file);
    editor->setPlainText(in.readAll());

    currentFilePath = filePath;
    setWindowTitle(QFileInfo(filePath).fileName() + " - MiniNotes");
}

void MainWindow::saveFile(){
    if(currentFilePath.isEmpty()){
        saveFileAs();
        return;
    }

    QFile file(currentFilePath);

    if(!file.open(QIODevice::WriteOnly | QIODevice::Text)){
         QMessageBox::warning(this, "Error", "Could not save file.");
    }

    QTextStream out(&file);
    out << editor->toPlainText();

    setWindowTitle(QFileInfo(currentFilePath).fileName() + " - MiniNotes");
}

void MainWindow::saveFileAs(){
    QString filePath = QFileDialog::getSaveFileName(
        this,
        "Save File As",
        QString(),
        "Text Files (*.txt);; All Files (*)"
        );

    if(filePath.isEmpty()) return;

    currentFilePath = filePath;
    saveFile();
}
