#include "mainwindow.h"
#include <QWebEngineSettings>
#include <QKeyEvent>
#include <QTextEdit> // Dodaj ten nagłówek
#include <QDialog> // Dodaj ten nagłówek

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    view = new QWebEngineView(this);
    setCentralWidget(view);

    // Utworzenie paska narzędzi
    toolBar = new QToolBar("Nawigacja");
    addToolBar(toolBar);

    // Dodanie przycisków
    backAction = toolBar->addAction("Wstecz");
    connect(backAction, &QAction::triggered, view, &QWebEngineView::back);

    forwardAction = toolBar->addAction("Dalej");
    connect(forwardAction, &QAction::triggered, view, &QWebEngineView::forward);

    reloadAction = toolBar->addAction("Odśwież");
    connect(reloadAction, &QAction::triggered, view, &QWebEngineView::reload);
// Dodaj nowy przycisk do paska narzędzi
    showSourceAction = toolBar->addAction("Pokaż źródło");
    connect(showSourceAction, &QAction::triggered, this, &MainWindow::showSource);

    // Pole na adres URL
    urlLineEdit = new QLineEdit();
    toolBar->addWidget(urlLineEdit);
    connect(urlLineEdit, &QLineEdit::returnPressed, this, [=]() {
        QString url = urlLineEdit->text();
        if (!url.startsWith("http")) {
            url = "http://" + url;
        }
        view->load(QUrl(url));
    });

    // Zsynchronizowanie adresu URL
    connect(view, &QWebEngineView::urlChanged, this, [=](const QUrl &url) {
        urlLineEdit->setText(url.toString());
    });

    // Ustawienie początkowej strony
    view->load(QUrl("http://www.google.com"));
}

MainWindow::~MainWindow()
{
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        if (view->history()->canGoBack()) {
            view->back();
        } else {
            close();
        }
    }
}
// Nowa funkcja do wyświetlania źródła strony
void MainWindow::showSource()
{
    // Pobierz kod źródłowy strony asynchronicznie
    view->page()->toHtml([=](const QString &html) {
        QDialog dialog(this);
        dialog.setWindowTitle("Źródło strony");
        dialog.setMinimumSize(800, 600);
        
        QTextEdit *textEdit = new QTextEdit(&dialog);
        textEdit->setPlainText(html);
        textEdit->setReadOnly(true);

        QVBoxLayout *layout = new QVBoxLayout(&dialog);
        layout->addWidget(textEdit);
        dialog.setLayout(layout);

        dialog.exec();
    });
}