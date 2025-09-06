#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWebEngineView>
#include <QLineEdit>
#include <QToolBar>
#include <QAction>
#include <QWebEngineHistory>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <QtWidgets/QDialog>
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void showSource(); // Dodaj ten nowy slot

private:
    QWebEngineView *view;
    QLineEdit *urlLineEdit;
    QToolBar *toolBar;
    QAction *backAction;
    QAction *forwardAction;
    QAction *reloadAction;
    QAction *showSourceAction; // Dodaj nowy przycisk
};

#endif // MAINWINDOW_H
