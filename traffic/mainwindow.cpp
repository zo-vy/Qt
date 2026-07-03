#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>
#include <QFileInfo>
#include <QDir>
#include <QInputDialog>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>
#include <QAction>
#include <QRandomGenerator>
#include <algorithm>
#include <QScrollBar>

ImageScene::ImageScene(QUndoStack *uStack, QObject *parent)
    : QGraphicsScene(parent), tempRect(nullptr), isDrawing(false), undoStack(uStack) {}

void ImageScene::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        QGraphicsItem *clickedItem = itemAt(event->scenePos(), QTransform());
        if (dynamic_cast<BBoxItem*>(clickedItem) == nullptr) {
            isDrawing = true;
            startPoint = event->scenePos();
            tempRect = new QGraphicsRectItem(QRectF(startPoint, startPoint));
            tempRect->setPen(QPen(Qt::gray, 2, Qt::DashLine));
            addItem(tempRect);
        }
    }
    QGraphicsScene::mousePressEvent(event);
}

void ImageScene::mouseMoveEvent(QGraphicsSceneMouseEvent *event) {
    if (isDrawing && tempRect) tempRect->setRect(QRectF(startPoint, event->scenePos()).normalized());
    QGraphicsScene::mouseMoveEvent(event);
}

void ImageScene::mouseReleaseEvent(QGraphicsSceneMouseEvent *event) {
    if (event->button() == Qt::LeftButton && isDrawing) {
        isDrawing = false;
        if (tempRect) {
            if (tempRect->rect().width() > 10 && tempRect->rect().height() > 10) {
                BBoxItem *finalBox = new BBoxItem(tempRect->rect(), currentClassId, currentClassName);
                undoStack->push(new AddBoxCommand(this, finalBox));
            }
            removeItem(tempRect); delete tempRect; tempRect = nullptr;
        }
    }
    QGraphicsScene::mouseReleaseEvent(event);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), pixmapItem(nullptr), currentImageIndex(-1), historyModel(nullptr), trainHistoryModel(nullptr)
{
    ui->setupUi(this);
    setupToolBarAndMenu();

    undoStack = new QUndoStack(this);
    connect(ui->btnUndo, &QPushButton::clicked, undoStack, &QUndoStack::undo);
    connect(ui->btnRedo, &QPushButton::clicked, undoStack, &QUndoStack::redo);

    scene = new ImageScene(undoStack, this);
    ui->graphicsView->setScene(scene);

    QStringList classNames = {"0", "1", "10", "11", "2", "3", "4", "5", "6", "7", "8", "9", "object"};
    ui->comboClass->addItems(classNames);
    ui->comboQuantType->addItems({"FP16 (高精度导出)", "INT8 (量化压缩)"});

    scene->currentClassId = ui->comboClass->currentIndex();
    scene->currentClassName = ui->comboClass->currentText();

    pythonProcess = new QProcess(this);
    connect(pythonProcess, &QProcess::readyReadStandardOutput, this, &MainWindow::readProcessOutput);
    connect(pythonProcess, &QProcess::readyReadStandardError, this, &MainWindow::readProcessOutput);
    connect(pythonProcess, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this, &MainWindow::processFinished);

    predictProcess = new QProcess(this);
    connect(predictProcess, &QProcess::readyReadStandardOutput, this, &MainWindow::readPredictOutput);

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("D:/traffic/traffic_db.db");
    if (db.open()) {
        QSqlQuery query;
        query.exec("CREATE TABLE IF NOT EXISTS detect_history (id INTEGER PRIMARY KEY AUTOINCREMENT, image_name TEXT, detect_time TEXT, class_name TEXT, confidence REAL)");
        query.exec("CREATE TABLE IF NOT EXISTS train_history (id INTEGER PRIMARY KEY AUTOINCREMENT, epochs INTEGER, map50 REAL, train_time TEXT)");

        historyModel = new QSqlTableModel(this);
        historyModel->setTable("detect_history"); historyModel->select();
        ui->tableViewHistory->setModel(historyModel);

        trainHistoryModel = new QSqlTableModel(this);
        trainHistoryModel->setTable("train_history"); trainHistoryModel->select();
        ui->tableViewTrainHistory->setModel(trainHistoryModel);
    }
}

MainWindow::~MainWindow() {
    if (pythonProcess && pythonProcess->state() == QProcess::Running) { pythonProcess->kill(); pythonProcess->waitForFinished(2000); }
    if (predictProcess && predictProcess->state() == QProcess::Running) { predictProcess->kill(); predictProcess->waitForFinished(2000); }
    delete ui;
}

void MainWindow::setupToolBarAndMenu() {
    QMenu *fileMenu = ui->menubar->addMenu("文件");
    fileMenu->addAction("打开文件夹", this, &MainWindow::on_btnOpenFolder_clicked);
    ui->toolBar->addAction("🔍 放大", this, &MainWindow::zoomIn);
    ui->toolBar->addAction("🔍 缩小", this, &MainWindow::zoomOut);
    ui->toolBar->addAction("🔄 旋转", this, &MainWindow::rotateImage);
    ui->toolBar->addSeparator();
    ui->toolBar->addAction("✋ 拖拽/框选切换", this, &MainWindow::toggleDragMode);
}

void MainWindow::zoomIn() { ui->graphicsView->scale(1.2, 1.2); }
void MainWindow::zoomOut() { ui->graphicsView->scale(1/1.2, 1/1.2); }
void MainWindow::rotateImage() { ui->graphicsView->rotate(90); }
void MainWindow::toggleDragMode() {
    if (ui->graphicsView->dragMode() == QGraphicsView::ScrollHandDrag) ui->graphicsView->setDragMode(QGraphicsView::RubberBandDrag);
    else ui->graphicsView->setDragMode(QGraphicsView::ScrollHandDrag);
}

// ================== 分类1：标注与管理 ==================
void MainWindow::on_btnOpenFolder_clicked() {
    currentFolderPath = QFileDialog::getExistingDirectory(this, "选择图像文件夹", "D:/traffic");
    if (currentFolderPath.isEmpty()) return;
    QDir dir(currentFolderPath);
    imageList = dir.entryList({"*.jpg", "*.png", "*.jpeg"}, QDir::Files);
    updateListLabels();
    if (!imageList.isEmpty()) ui->listImages->setCurrentRow(0);
}

void MainWindow::updateListLabels() {
    ui->listImages->clear();
    for (const QString &img : imageList) {
        QString txtPath = currentFolderPath + "/" + QFileInfo(img).baseName() + ".txt";
        if (QFile::exists(txtPath)) ui->listImages->addItem("[已标注] " + img);
        else ui->listImages->addItem(img);
    }
}

void MainWindow::on_listImages_currentRowChanged(int currentRow) {
    if (currentRow < 0 || currentRow >= imageList.size()) return;
    currentImageIndex = currentRow;
    loadImage();
}

void MainWindow::loadImage() {
    QString imgPath = currentFolderPath + "/" + imageList[currentImageIndex];
    QPixmap pix(imgPath);
    scene->clear(); undoStack->clear();
    pixmapItem = scene->addPixmap(pix);
    ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
    ui->labelProgress->setText(QString(" %1 / %2 ").arg(currentImageIndex + 1).arg(imageList.size()));
}

void MainWindow::on_btnSaveLabel_clicked() {
    if (currentImageIndex < 0) return;
    QString txtPath = currentFolderPath + "/" + QFileInfo(imageList[currentImageIndex]).baseName() + ".txt";
    QFile file(txtPath);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream out(&file);
        for (QGraphicsItem* item : scene->items()) {
            BBoxItem* box = dynamic_cast<BBoxItem*>(item);
            if (box) {
                QRectF r = box->rect();
                qreal x_center = (box->x() + r.x() + r.width()/2.0) / pixmapItem->pixmap().width();
                qreal y_center = (box->y() + r.y() + r.height()/2.0) / pixmapItem->pixmap().height();
                qreal w = r.width() / pixmapItem->pixmap().width();
                qreal h = r.height() / pixmapItem->pixmap().height();
                out << box->classId << " " << x_center << " " << y_center << " " << w << " " << h << "\n";
            }
        }
        file.close();
        int curRow = ui->listImages->currentRow();
        ui->listImages->item(curRow)->setText("[已标注] " + imageList[curRow]);
        on_btnNext_clicked();
    }
}

void MainWindow::on_btnPrev_clicked() { if (currentImageIndex > 0) ui->listImages->setCurrentRow(currentImageIndex - 1); }
void MainWindow::on_btnNext_clicked() { if (currentImageIndex < imageList.size() - 1) ui->listImages->setCurrentRow(currentImageIndex + 1); }

void MainWindow::on_btnAddClass_clicked() {
    bool ok; QString text = QInputDialog::getText(this, "新增", "新类别名称:", QLineEdit::Normal, "", &ok);
    if (ok && !text.isEmpty()) { ui->comboClass->addItem(text); ui->comboClass->setCurrentText(text); }
}
void MainWindow::on_btnDelClass_clicked() { if (ui->comboClass->count() > 0) ui->comboClass->removeItem(ui->comboClass->currentIndex()); }
void MainWindow::on_comboClass_currentIndexChanged(int index) {
    if (index < 0) return;
    scene->currentClassId = index; scene->currentClassName = ui->comboClass->itemText(index);
    for (QGraphicsItem* item : scene->selectedItems()) {
        if (BBoxItem* box = dynamic_cast<BBoxItem*>(item)) {
            box->classId = index; box->className = ui->comboClass->itemText(index); box->update();
        }
    }
}

void MainWindow::on_btnExportDataset_clicked() {
    if (currentFolderPath.isEmpty()) return;
    QString targetDir = QFileDialog::getExistingDirectory(this, "选择导出目标文件夹");
    if (targetDir.isEmpty()) return;

    int count = 0;
    for (const QString &img : imageList) {
        QString baseName = QFileInfo(img).baseName();
        if (QFile::exists(currentFolderPath + "/" + baseName + ".txt")) {
            QFile::copy(currentFolderPath + "/" + img, targetDir + "/" + img);
            QFile::copy(currentFolderPath + "/" + baseName + ".txt", targetDir + "/" + baseName + ".txt");
            count++;
        }
    }
    QMessageBox::information(this, "导出成功", QString("成功导出 %1 组带有标注的数据！").arg(count));
}

// ================== 分类2：恢复原始纯净的训练路径 ==================
void MainWindow::on_btnBrowseYaml_clicked() {
    // 【核心修复】：将选取“文件夹”改回选取“.yaml”文件
    ui->editDataYaml->setText(QFileDialog::getOpenFileName(this, "选择 YAML", "D:/traffic", "*.yaml *.yml"));
}

void MainWindow::on_btnStartTrain_clicked() {
    QString dataPath = ui->editDataYaml->text().trimmed();

    // 🛡️ 防御机制 1：如果用户输入的是一个文件夹目录，自动帮他补全 data.yaml
    QFileInfo fileInfo(dataPath);
    if (fileInfo.isDir()) {
        dataPath = dataPath.endsWith("/") ? dataPath + "data.yaml" : dataPath + "/data.yaml";
    } else if (!dataPath.endsWith(".yaml") && !dataPath.endsWith(".yml")) {
        QMessageBox::warning(this, "路径错误", "请选择一个有效的 .yaml 文件！");
        return;
    }

    // 🛡️ 防御机制 2：在启动 Python 之前，检查这个 yaml 文件到底存不存在！
    if (!QFile::exists(dataPath)) {
        QMessageBox::critical(this, "文件不存在",
                              QString("找不到数据集配置文件:\n%1\n\n请点击【浏览】按钮，重新选择你桌面上的 data.yaml 文件！").arg(dataPath));
        return;
    }

    // 🛡️ 将修复后的绝对正确路径写回输入框，让用户明确看到
    ui->editDataYaml->setText(dataPath);

    QString script = "D:/traffic/train_yolo.py";
    QStringList args;
    args << "-u" << script << "--data" << dataPath
         << "--epochs" << QString::number(ui->spinEpochs->value())
         << "--batch" << QString::number(ui->spinBatch->value());

    ui->textOutput->append(QString("\n>>> 启动训练进程...\n>>> 正在使用的配置: %1").arg(dataPath));
    pythonProcess->start("D:\\Anaconda3\\python.exe", args);
    ui->btnStartTrain->setEnabled(false);
}

void MainWindow::processFinished(int exitCode, QProcess::ExitStatus exitStatus) {
    ui->btnStartTrain->setEnabled(true);
    ui->btnStartQuant->setEnabled(true);
    ui->textOutput->append(">>> 训练进程结束。");

    // 🌟 核心修复：动态获取 D:/traffic/runs 目录下【最新生成】的文件夹
    QDir runsDir("D:/traffic/runs");
    runsDir.setFilter(QDir::Dirs | QDir::NoDotAndDotDot);
    runsDir.setSorting(QDir::Time); // 按修改时间排序，最新的排在最前面
    QFileInfoList list = runsDir.entryInfoList();

    if (list.isEmpty()) {
        ui->textOutput->append(">>> [警告] 未找到任何训练结果文件夹！");
        return;
    }

    // 提取最新文件夹的绝对路径 (比如 D:/traffic/runs/traffic_train18)
    QString latestRunDir = list.first().absoluteFilePath();
    QString resultsCsvPath = latestRunDir + "/results.csv";
    QString chartPixPath = latestRunDir + "/results.png";

    // 解析结果存库
    QFile file(resultsCsvPath);
    if (file.open(QIODevice::ReadOnly)) {
        QString lastLine;
        while (!file.atEnd()) {
            QString line = file.readLine().trimmed();
            if (!line.isEmpty()) lastLine = line;
        }
        file.close();

        QStringList parts = lastLine.split(",");
        if (parts.size() > 7) {
            float map50 = parts[6].toFloat();
            QSqlQuery query;
            query.prepare("INSERT INTO train_history (epochs, map50, train_time) VALUES (:ep, :map, :time)");
            query.bindValue(":ep", ui->spinEpochs->value());
            query.bindValue(":map", map50);
            query.bindValue(":time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
            if (query.exec() && trainHistoryModel) trainHistoryModel->select();
        }
    }

    // 加载最新的折线图
    QPixmap chartPix(chartPixPath);
    if (!chartPix.isNull()) {
        QGraphicsScene *chartScene = new QGraphicsScene(this);
        chartScene->addPixmap(chartPix);
        ui->graphicsViewChart->setScene(chartScene);
        ui->graphicsViewChart->fitInView(chartScene->sceneRect(), Qt::KeepAspectRatio);
        ui->textOutput->append(">>> 性能折线图已加载！读取路径：" + chartPixPath);
    } else {
        ui->textOutput->append(">>> [提示] 未找到性能折线图，可能未生成：" + chartPixPath);
    }
}

// ================== 分类3、4、6 保留不变 ==================
void MainWindow::on_btnStartQuant_clicked() {
    ui->textOutput->append("\n>>> 启动量化进程...");
    QStringList args; args << "-u" << "D:/traffic/quantize_yolo.py" << "--model" << ui->editPtPath->text() << "--format" << "onnx";
    if (ui->comboQuantType->currentIndex() == 1) args << "--int8";
    pythonProcess->start("D:\\Anaconda3\\python.exe", args);
    ui->btnStartQuant->setEnabled(false);
}

void MainWindow::on_btnRunInference_clicked() {
    QStringList args; args << "-u" << "D:/traffic/predict_yolo.py" << "--model" << ui->editInferenceModel->text() << "--source" << ui->editTestImg->text();
    predictProcess->start("D:\\Anaconda3\\python.exe", args);
}

void MainWindow::readPredictOutput() {
    QByteArray data = predictProcess->readAllStandardOutput();
    QString msg = QString::fromLocal8Bit(data);
    ui->textOutput->append(msg);

    if (msg.contains("RESULT_IMAGE:")) {
        // 🌟 核心修改：解析 Python 传回来的拼接字符串: 路径|类别|置信度
        QString info = msg.split("RESULT_IMAGE:").last().trimmed();
        QStringList parts = info.split("|");

        QString resPath = parts[0];
        QString clsName = (parts.size() > 1) ? parts[1] : "Unknown";
        float conf = (parts.size() > 2) ? parts[2].toFloat() : 0.0f;

        // 刷新图片展示
        QGraphicsScene *resScene = new QGraphicsScene(this);
        resScene->addPixmap(QPixmap(resPath));
        ui->graphicsViewInference->setScene(resScene);
        ui->graphicsViewInference->fitInView(resScene->sceneRect(), Qt::KeepAspectRatio);

        // 存入数据库
        QSqlQuery query;
        query.prepare("INSERT INTO detect_history (image_name, detect_time, class_name, confidence) VALUES (:img, :time, :cls, :conf)");
        query.bindValue(":img", QFileInfo(ui->editTestImg->text()).fileName());
        query.bindValue(":time", QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"));
        query.bindValue(":cls", clsName);
        query.bindValue(":conf", conf);
        if (query.exec() && historyModel) historyModel->select();
    }
}
void MainWindow::readProcessOutput() {
    QByteArray out = pythonProcess->readAllStandardOutput();
    QByteArray err = pythonProcess->readAllStandardError();
    if (!out.isEmpty()) ui->textOutput->append(QString::fromLocal8Bit(out).trimmed());
    if (!err.isEmpty()) ui->textOutput->append("【Python报错】: " + QString::fromLocal8Bit(err).trimmed());
    ui->textOutput->verticalScrollBar()->setValue(ui->textOutput->verticalScrollBar()->maximum());
}

void MainWindow::on_btnRefreshHistory_clicked() {
    if (historyModel) historyModel->select();
    if (trainHistoryModel) trainHistoryModel->select();
}

void MainWindow::on_btnBrowsePt_clicked() { ui->editPtPath->setText(QFileDialog::getOpenFileName(this, "选择权重", "D:/traffic", "*.pt")); }
void MainWindow::on_btnBrowseOnnx_clicked() { ui->editInferenceModel->setText(QFileDialog::getOpenFileName(this, "选择模型", "D:/traffic", "*.onnx")); }
void MainWindow::on_btnBrowseTestImg_clicked() { ui->editTestImg->setText(QFileDialog::getOpenFileName(this, "选择图片", "D:/traffic", "*.jpg *.png")); }