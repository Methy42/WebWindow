#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWebEngineView>
#include <QSettings>
#include <QCloseEvent>
#include <QApplication>
#include <QStatusBar>
#include <QMessageBox>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onWebViewTitleChanged(const QString &title);
    void onWebViewUrlChanged(const QUrl &url);

private:
    void loadSettings();
    void saveSettings();
    
    QWebEngineView *webView;
    QSettings *settings;
    QString configIniPath;
};
#endif // MAINWINDOW_H
