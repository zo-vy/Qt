/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.11.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout;
    QTabWidget *tabWidget;
    QWidget *tab_annotation;
    QHBoxLayout *horizontalLayout_main;
    QListWidget *listImages;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout;
    QPushButton *btnOpenFolder;
    QPushButton *btnPrev;
    QPushButton *btnNext;
    QLabel *labelProgress;
    QLabel *labelClass;
    QComboBox *comboClass;
    QToolButton *btnAddClass;
    QToolButton *btnDelClass;
    QPushButton *btnSaveLabel;
    QPushButton *btnUndo;
    QPushButton *btnRedo;
    QPushButton *btnExportDataset;
    QSpacerItem *hSpacer1;
    QGraphicsView *graphicsView;
    QWidget *tab_train;
    QVBoxLayout *verticalLayout_3;
    QFormLayout *formLayout;
    QLabel *label;
    QHBoxLayout *hboxLayout;
    QLineEdit *editDataYaml;
    QPushButton *btnBrowseYaml;
    QLabel *label1;
    QSpinBox *spinEpochs;
    QLabel *label2;
    QSpinBox *spinBatch;
    QLabel *label3;
    QSpinBox *spinValSplit;
    QPushButton *btnStartTrain;
    QHBoxLayout *trainLayoutBottom;
    QTextEdit *textOutput;
    QGraphicsView *graphicsViewChart;
    QWidget *tab_inference;
    QVBoxLayout *verticalLayout_4;
    QGroupBox *groupQuant;
    QFormLayout *formLayout1;
    QLabel *label4;
    QHBoxLayout *hboxLayout1;
    QLineEdit *editPtPath;
    QPushButton *btnBrowsePt;
    QLabel *label5;
    QComboBox *comboQuantType;
    QPushButton *btnStartQuant;
    QGroupBox *groupInference;
    QVBoxLayout *vboxLayout;
    QFormLayout *formLayout2;
    QLabel *label6;
    QHBoxLayout *hboxLayout2;
    QLineEdit *editInferenceModel;
    QPushButton *btnBrowseOnnx;
    QLabel *label7;
    QHBoxLayout *hboxLayout3;
    QLineEdit *editTestImg;
    QPushButton *btnBrowseTestImg;
    QPushButton *btnRunInference;
    QGraphicsView *graphicsViewInference;
    QWidget *tab_history;
    QVBoxLayout *verticalLayout_5;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label8;
    QSpacerItem *spacerItem;
    QPushButton *btnRefreshHistory;
    QTableView *tableViewHistory;
    QLabel *label9;
    QTableView *tableViewTrainHistory;
    QMenuBar *menubar;
    QToolBar *toolBar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1200, 850);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout = new QVBoxLayout(centralwidget);
        verticalLayout->setObjectName("verticalLayout");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tab_annotation = new QWidget();
        tab_annotation->setObjectName("tab_annotation");
        horizontalLayout_main = new QHBoxLayout(tab_annotation);
        horizontalLayout_main->setObjectName("horizontalLayout_main");
        listImages = new QListWidget(tab_annotation);
        listImages->setObjectName("listImages");
        listImages->setMaximumWidth(220);

        horizontalLayout_main->addWidget(listImages);

        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        btnOpenFolder = new QPushButton(tab_annotation);
        btnOpenFolder->setObjectName("btnOpenFolder");

        horizontalLayout->addWidget(btnOpenFolder);

        btnPrev = new QPushButton(tab_annotation);
        btnPrev->setObjectName("btnPrev");

        horizontalLayout->addWidget(btnPrev);

        btnNext = new QPushButton(tab_annotation);
        btnNext->setObjectName("btnNext");

        horizontalLayout->addWidget(btnNext);

        labelProgress = new QLabel(tab_annotation);
        labelProgress->setObjectName("labelProgress");

        horizontalLayout->addWidget(labelProgress);

        labelClass = new QLabel(tab_annotation);
        labelClass->setObjectName("labelClass");

        horizontalLayout->addWidget(labelClass);

        comboClass = new QComboBox(tab_annotation);
        comboClass->setObjectName("comboClass");
        comboClass->setMinimumWidth(80);

        horizontalLayout->addWidget(comboClass);

        btnAddClass = new QToolButton(tab_annotation);
        btnAddClass->setObjectName("btnAddClass");

        horizontalLayout->addWidget(btnAddClass);

        btnDelClass = new QToolButton(tab_annotation);
        btnDelClass->setObjectName("btnDelClass");

        horizontalLayout->addWidget(btnDelClass);

        btnSaveLabel = new QPushButton(tab_annotation);
        btnSaveLabel->setObjectName("btnSaveLabel");

        horizontalLayout->addWidget(btnSaveLabel);

        btnUndo = new QPushButton(tab_annotation);
        btnUndo->setObjectName("btnUndo");

        horizontalLayout->addWidget(btnUndo);

        btnRedo = new QPushButton(tab_annotation);
        btnRedo->setObjectName("btnRedo");

        horizontalLayout->addWidget(btnRedo);

        btnExportDataset = new QPushButton(tab_annotation);
        btnExportDataset->setObjectName("btnExportDataset");

        horizontalLayout->addWidget(btnExportDataset);

        hSpacer1 = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout->addItem(hSpacer1);


        verticalLayout_2->addLayout(horizontalLayout);

        graphicsView = new QGraphicsView(tab_annotation);
        graphicsView->setObjectName("graphicsView");
        graphicsView->setDragMode(QGraphicsView::NoDrag);

        verticalLayout_2->addWidget(graphicsView);


        horizontalLayout_main->addLayout(verticalLayout_2);

        tabWidget->addTab(tab_annotation, QString());
        tab_train = new QWidget();
        tab_train->setObjectName("tab_train");
        verticalLayout_3 = new QVBoxLayout(tab_train);
        verticalLayout_3->setObjectName("verticalLayout_3");
        formLayout = new QFormLayout();
        formLayout->setObjectName("formLayout");
        label = new QLabel(tab_train);
        label->setObjectName("label");

        formLayout->setWidget(0, QFormLayout::ItemRole::LabelRole, label);

        hboxLayout = new QHBoxLayout();
        hboxLayout->setObjectName("hboxLayout");
        editDataYaml = new QLineEdit(tab_train);
        editDataYaml->setObjectName("editDataYaml");

        hboxLayout->addWidget(editDataYaml);

        btnBrowseYaml = new QPushButton(tab_train);
        btnBrowseYaml->setObjectName("btnBrowseYaml");

        hboxLayout->addWidget(btnBrowseYaml);


        formLayout->setLayout(0, QFormLayout::ItemRole::FieldRole, hboxLayout);

        label1 = new QLabel(tab_train);
        label1->setObjectName("label1");

        formLayout->setWidget(1, QFormLayout::ItemRole::LabelRole, label1);

        spinEpochs = new QSpinBox(tab_train);
        spinEpochs->setObjectName("spinEpochs");
        spinEpochs->setValue(10);

        formLayout->setWidget(1, QFormLayout::ItemRole::FieldRole, spinEpochs);

        label2 = new QLabel(tab_train);
        label2->setObjectName("label2");

        formLayout->setWidget(2, QFormLayout::ItemRole::LabelRole, label2);

        spinBatch = new QSpinBox(tab_train);
        spinBatch->setObjectName("spinBatch");
        spinBatch->setValue(8);

        formLayout->setWidget(2, QFormLayout::ItemRole::FieldRole, spinBatch);

        label3 = new QLabel(tab_train);
        label3->setObjectName("label3");

        formLayout->setWidget(3, QFormLayout::ItemRole::LabelRole, label3);

        spinValSplit = new QSpinBox(tab_train);
        spinValSplit->setObjectName("spinValSplit");
        spinValSplit->setValue(20);
        spinValSplit->setMaximum(50);

        formLayout->setWidget(3, QFormLayout::ItemRole::FieldRole, spinValSplit);


        verticalLayout_3->addLayout(formLayout);

        btnStartTrain = new QPushButton(tab_train);
        btnStartTrain->setObjectName("btnStartTrain");

        verticalLayout_3->addWidget(btnStartTrain);

        trainLayoutBottom = new QHBoxLayout();
        trainLayoutBottom->setObjectName("trainLayoutBottom");
        textOutput = new QTextEdit(tab_train);
        textOutput->setObjectName("textOutput");
        textOutput->setReadOnly(true);

        trainLayoutBottom->addWidget(textOutput);

        graphicsViewChart = new QGraphicsView(tab_train);
        graphicsViewChart->setObjectName("graphicsViewChart");
        graphicsViewChart->setMinimumWidth(400);

        trainLayoutBottom->addWidget(graphicsViewChart);


        verticalLayout_3->addLayout(trainLayoutBottom);

        tabWidget->addTab(tab_train, QString());
        tab_inference = new QWidget();
        tab_inference->setObjectName("tab_inference");
        verticalLayout_4 = new QVBoxLayout(tab_inference);
        verticalLayout_4->setObjectName("verticalLayout_4");
        groupQuant = new QGroupBox(tab_inference);
        groupQuant->setObjectName("groupQuant");
        formLayout1 = new QFormLayout(groupQuant);
        formLayout1->setObjectName("formLayout1");
        label4 = new QLabel(groupQuant);
        label4->setObjectName("label4");

        formLayout1->setWidget(0, QFormLayout::ItemRole::LabelRole, label4);

        hboxLayout1 = new QHBoxLayout();
        hboxLayout1->setObjectName("hboxLayout1");
        editPtPath = new QLineEdit(groupQuant);
        editPtPath->setObjectName("editPtPath");

        hboxLayout1->addWidget(editPtPath);

        btnBrowsePt = new QPushButton(groupQuant);
        btnBrowsePt->setObjectName("btnBrowsePt");

        hboxLayout1->addWidget(btnBrowsePt);


        formLayout1->setLayout(0, QFormLayout::ItemRole::FieldRole, hboxLayout1);

        label5 = new QLabel(groupQuant);
        label5->setObjectName("label5");

        formLayout1->setWidget(1, QFormLayout::ItemRole::LabelRole, label5);

        comboQuantType = new QComboBox(groupQuant);
        comboQuantType->setObjectName("comboQuantType");

        formLayout1->setWidget(1, QFormLayout::ItemRole::FieldRole, comboQuantType);

        btnStartQuant = new QPushButton(groupQuant);
        btnStartQuant->setObjectName("btnStartQuant");

        formLayout1->setWidget(2, QFormLayout::ItemRole::FieldRole, btnStartQuant);


        verticalLayout_4->addWidget(groupQuant);

        groupInference = new QGroupBox(tab_inference);
        groupInference->setObjectName("groupInference");
        vboxLayout = new QVBoxLayout(groupInference);
        vboxLayout->setObjectName("vboxLayout");
        formLayout2 = new QFormLayout();
        formLayout2->setObjectName("formLayout2");
        label6 = new QLabel(groupInference);
        label6->setObjectName("label6");

        formLayout2->setWidget(0, QFormLayout::ItemRole::LabelRole, label6);

        hboxLayout2 = new QHBoxLayout();
        hboxLayout2->setObjectName("hboxLayout2");
        editInferenceModel = new QLineEdit(groupInference);
        editInferenceModel->setObjectName("editInferenceModel");

        hboxLayout2->addWidget(editInferenceModel);

        btnBrowseOnnx = new QPushButton(groupInference);
        btnBrowseOnnx->setObjectName("btnBrowseOnnx");

        hboxLayout2->addWidget(btnBrowseOnnx);


        formLayout2->setLayout(0, QFormLayout::ItemRole::FieldRole, hboxLayout2);

        label7 = new QLabel(groupInference);
        label7->setObjectName("label7");

        formLayout2->setWidget(1, QFormLayout::ItemRole::LabelRole, label7);

        hboxLayout3 = new QHBoxLayout();
        hboxLayout3->setObjectName("hboxLayout3");
        editTestImg = new QLineEdit(groupInference);
        editTestImg->setObjectName("editTestImg");

        hboxLayout3->addWidget(editTestImg);

        btnBrowseTestImg = new QPushButton(groupInference);
        btnBrowseTestImg->setObjectName("btnBrowseTestImg");

        hboxLayout3->addWidget(btnBrowseTestImg);


        formLayout2->setLayout(1, QFormLayout::ItemRole::FieldRole, hboxLayout3);


        vboxLayout->addLayout(formLayout2);

        btnRunInference = new QPushButton(groupInference);
        btnRunInference->setObjectName("btnRunInference");

        vboxLayout->addWidget(btnRunInference);

        graphicsViewInference = new QGraphicsView(groupInference);
        graphicsViewInference->setObjectName("graphicsViewInference");
        graphicsViewInference->setMinimumSize(QSize(0, 250));

        vboxLayout->addWidget(graphicsViewInference);


        verticalLayout_4->addWidget(groupInference);

        tabWidget->addTab(tab_inference, QString());
        tab_history = new QWidget();
        tab_history->setObjectName("tab_history");
        verticalLayout_5 = new QVBoxLayout(tab_history);
        verticalLayout_5->setObjectName("verticalLayout_5");
        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setObjectName("horizontalLayout_3");
        label8 = new QLabel(tab_history);
        label8->setObjectName("label8");

        horizontalLayout_3->addWidget(label8);

        spacerItem = new QSpacerItem(0, 0, QSizePolicy::Policy::Expanding, QSizePolicy::Policy::Minimum);

        horizontalLayout_3->addItem(spacerItem);

        btnRefreshHistory = new QPushButton(tab_history);
        btnRefreshHistory->setObjectName("btnRefreshHistory");

        horizontalLayout_3->addWidget(btnRefreshHistory);


        verticalLayout_5->addLayout(horizontalLayout_3);

        tableViewHistory = new QTableView(tab_history);
        tableViewHistory->setObjectName("tableViewHistory");
        tableViewHistory->setAlternatingRowColors(true);

        verticalLayout_5->addWidget(tableViewHistory);

        label9 = new QLabel(tab_history);
        label9->setObjectName("label9");

        verticalLayout_5->addWidget(label9);

        tableViewTrainHistory = new QTableView(tab_history);
        tableViewTrainHistory->setObjectName("tableViewTrainHistory");
        tableViewTrainHistory->setAlternatingRowColors(true);

        verticalLayout_5->addWidget(tableViewTrainHistory);

        tabWidget->addTab(tab_history, QString());

        verticalLayout->addWidget(tabWidget);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1200, 22));
        MainWindow->setMenuBar(menubar);
        toolBar = new QToolBar(MainWindow);
        toolBar->setObjectName("toolBar");
        MainWindow->addToolBar(Qt::ToolBarArea::TopToolBarArea, toolBar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "\344\272\244\351\200\232\346\240\207\350\257\206\346\243\200\346\265\213\347\263\273\347\273\237 - \347\273\210\346\236\201\346\273\241\345\210\206\347\211\210", nullptr));
        btnOpenFolder->setText(QCoreApplication::translate("MainWindow", "\346\211\223\345\274\200\346\226\207\344\273\266\345\244\271", nullptr));
        btnPrev->setText(QCoreApplication::translate("MainWindow", "\344\270\212\344\270\200\345\274\240", nullptr));
        btnNext->setText(QCoreApplication::translate("MainWindow", "\344\270\213\344\270\200\345\274\240", nullptr));
        labelProgress->setText(QCoreApplication::translate("MainWindow", " 0 / 0 ", nullptr));
        labelClass->setText(QCoreApplication::translate("MainWindow", "\347\261\273\345\210\253:", nullptr));
        btnAddClass->setText(QCoreApplication::translate("MainWindow", "+", nullptr));
        btnDelClass->setText(QCoreApplication::translate("MainWindow", "-", nullptr));
        btnSaveLabel->setText(QCoreApplication::translate("MainWindow", "\344\277\235\345\255\230\346\240\207\347\255\276(\350\207\252\345\212\250\344\270\213\344\270\200\345\274\240)", nullptr));
        btnSaveLabel->setStyleSheet(QCoreApplication::translate("MainWindow", "background-color: #2196F3; color: white; font-weight: bold;", nullptr));
        btnUndo->setText(QCoreApplication::translate("MainWindow", "\346\222\244\351\224\200 (Ctrl+Z)", nullptr));
        btnRedo->setText(QCoreApplication::translate("MainWindow", "\351\207\215\345\201\232", nullptr));
        btnExportDataset->setText(QCoreApplication::translate("MainWindow", "\345\257\274\345\207\272\346\225\260\346\215\256\351\233\206", nullptr));
        btnExportDataset->setStyleSheet(QCoreApplication::translate("MainWindow", "background-color: #9C27B0; color: white;", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_annotation), QCoreApplication::translate("MainWindow", "\345\233\276\345\203\217\346\240\207\346\263\250", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "\346\272\220\346\225\260\346\215\256\347\233\256\345\275\225:", nullptr));
        editDataYaml->setText(QCoreApplication::translate("MainWindow", "D:/traffic/dataset", nullptr));
        btnBrowseYaml->setText(QCoreApplication::translate("MainWindow", "\346\265\217\350\247\210\347\233\256\345\275\225", nullptr));
        label1->setText(QCoreApplication::translate("MainWindow", "\350\256\255\347\273\203\350\275\256\346\225\260 (Epochs):", nullptr));
        label2->setText(QCoreApplication::translate("MainWindow", "\346\211\271\346\254\241\345\244\247\345\260\217 (Batch):", nullptr));
        label3->setText(QCoreApplication::translate("MainWindow", "\351\252\214\350\257\201\351\233\206\346\257\224\344\276\213 (%):", nullptr));
        btnStartTrain->setText(QCoreApplication::translate("MainWindow", "\350\207\252\345\212\250\345\210\222\345\210\206\346\225\260\346\215\256\351\233\206\345\271\266\345\274\200\345\247\213\350\256\255\347\273\203", nullptr));
        btnStartTrain->setStyleSheet(QCoreApplication::translate("MainWindow", "background-color: #4CAF50; color: white; font-weight: bold; padding: 8px;", nullptr));
#if QT_CONFIG(tooltip)
        graphicsViewChart->setToolTip(QCoreApplication::translate("MainWindow", "\350\256\255\347\273\203\345\256\214\346\210\220\345\220\216\350\207\252\345\212\250\346\230\276\347\244\272\346\200\247\350\203\275\346\212\230\347\272\277\345\233\276", nullptr));
#endif // QT_CONFIG(tooltip)
        tabWidget->setTabText(tabWidget->indexOf(tab_train), QCoreApplication::translate("MainWindow", "\346\250\241\345\236\213\350\256\255\347\273\203", nullptr));
        groupQuant->setTitle(QCoreApplication::translate("MainWindow", "\346\250\241\345\236\213\351\207\217\345\214\226 (PTQ)", nullptr));
        label4->setText(QCoreApplication::translate("MainWindow", "\345\276\205\351\207\217\345\214\226\346\250\241\345\236\213 (.pt):", nullptr));
        editPtPath->setText(QCoreApplication::translate("MainWindow", "D:/traffic/traffic/runs/traffic_train/weights/best.pt", nullptr));
        btnBrowsePt->setText(QCoreApplication::translate("MainWindow", "\346\265\217\350\247\210", nullptr));
        label5->setText(QCoreApplication::translate("MainWindow", "\351\207\217\345\214\226\347\261\273\345\236\213:", nullptr));
        btnStartQuant->setText(QCoreApplication::translate("MainWindow", "\345\274\200\345\247\213\351\207\217\345\214\226", nullptr));
        groupInference->setTitle(QCoreApplication::translate("MainWindow", "\347\233\256\346\240\207\346\243\200\346\265\213\346\216\250\347\220\206", nullptr));
        label6->setText(QCoreApplication::translate("MainWindow", "\346\216\250\347\220\206\346\250\241\345\236\213 (.onnx):", nullptr));
        btnBrowseOnnx->setText(QCoreApplication::translate("MainWindow", "\346\265\217\350\247\210", nullptr));
        label7->setText(QCoreApplication::translate("MainWindow", "\346\265\213\350\257\225\345\233\276\347\211\207:", nullptr));
        btnBrowseTestImg->setText(QCoreApplication::translate("MainWindow", "\346\265\217\350\247\210", nullptr));
        btnRunInference->setText(QCoreApplication::translate("MainWindow", "\345\220\257\345\212\250\346\216\250\347\220\206\346\243\200\346\265\213", nullptr));
        btnRunInference->setStyleSheet(QCoreApplication::translate("MainWindow", "background-color: #FF9800; color: white; font-weight: bold;", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_inference), QCoreApplication::translate("MainWindow", "\351\207\217\345\214\226\344\270\216\346\216\250\347\220\206", nullptr));
        label8->setText(QCoreApplication::translate("MainWindow", "\346\216\250\347\220\206\346\243\200\346\265\213\345\216\206\345\217\262 (detect_history)", nullptr));
        label8->setStyleSheet(QCoreApplication::translate("MainWindow", "font-weight: bold;", nullptr));
        btnRefreshHistory->setText(QCoreApplication::translate("MainWindow", "\345\210\267\346\226\260\346\225\260\346\215\256\345\272\223", nullptr));
        label9->setText(QCoreApplication::translate("MainWindow", "\346\250\241\345\236\213\350\256\255\347\273\203\345\216\206\345\217\262 (train_history)", nullptr));
        label9->setStyleSheet(QCoreApplication::translate("MainWindow", "font-weight: bold; margin-top:10px;", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_history), QCoreApplication::translate("MainWindow", "\346\225\260\346\215\256\345\272\223\346\246\202\350\247\210", nullptr));
        toolBar->setWindowTitle(QCoreApplication::translate("MainWindow", "\344\270\273\345\267\245\345\205\267\346\240\217", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
