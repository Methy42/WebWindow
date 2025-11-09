#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 设置窗口基本属性
    setWindowTitle("网页浏览器");
    resize(1200, 800);
    
    // 初始化配置路径 - 使用当前目录下的config.ini
    configIniPath = QApplication::applicationDirPath() + "/config.ini";
    settings = new QSettings(configIniPath, QSettings::IniFormat);
    
    // 创建网页视图
    webView = new QWebEngineView(this);
    setCentralWidget(webView);
    
    // 连接信号槽
    connect(webView, &QWebEngineView::titleChanged, 
            this, &MainWindow::onWebViewTitleChanged);
    connect(webView, &QWebEngineView::urlChanged, 
            this, &MainWindow::onWebViewUrlChanged);
    
    // 加载设置并打开网页
    loadSettings();
}

MainWindow::~MainWindow()
{
    delete settings;
}

void MainWindow::loadSettings()
{
    // 从INI文件加载网页地址，如果不存在则使用默认值
    QString defaultUrl = "https://www.baidu.com";
    QString webUrl = settings->value("Web/url", defaultUrl).toString();
    
    // 加载网页
    webView->load(QUrl(webUrl));
    
    // 加载窗口几何信息
    if (settings->contains("Window/geometry")) {
        restoreGeometry(settings->value("Window/geometry").toByteArray());
    }
}

void MainWindow::saveSettings()
{
    // 保存当前网页地址
    settings->setValue("Web/url", webView->url().toString());
    
    // 保存窗口大小和位置
    settings->setValue("Window/geometry", saveGeometry());
    
    settings->sync();
}

void MainWindow::onWebViewTitleChanged(const QString &title)
{
    // 将网页标题设置为窗口标题
    setWindowTitle(title);
}

void MainWindow::onWebViewUrlChanged(const QUrl &url)
{
    // 在状态栏显示当前URL（可选）
    statusBar()->showMessage(url.toString());
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    saveSettings();
    event->accept();
}
