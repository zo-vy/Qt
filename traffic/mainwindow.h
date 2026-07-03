#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsRectItem>
#include <QProcess>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QStringList>
#include <QSqlTableModel>
#include <QGraphicsSceneMouseEvent>
#include <QUndoStack>
#include <QUndoCommand>
#include <QPainter>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class BBoxItem : public QGraphicsRectItem {
public:
    int classId;
    QString className;
    BBoxItem(QRectF rect, int cId, QString cName, QGraphicsItem *parent = nullptr)
        : QGraphicsRectItem(rect, parent), classId(cId), className(cName), resizing(false) {
        setFlags(QGraphicsItem::ItemIsSelectable | QGraphicsItem::ItemIsMovable | QGraphicsItem::ItemIsFocusable);
        setAcceptHoverEvents(true);
        setPen(QPen(Qt::red, 2));
    }
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override {
        QGraphicsRectItem::paint(painter, option, widget);
        painter->setPen(Qt::white);
        painter->fillRect(rect().x(), rect().y() - 18, 50, 18, Qt::red);
        painter->drawText(rect().x() + 2, rect().y() - 4, className);
        if (isSelected()) {
            painter->setPen(QPen(Qt::blue, 2, Qt::DashLine));
            painter->drawRect(rect());
            painter->fillRect(QRectF(rect().bottomRight() - QPointF(8, 8), QSizeF(8, 8)), Qt::blue);
        }
    }
    QRectF boundingRect() const override {
        QRectF r = QGraphicsRectItem::boundingRect();
        return r.united(QRectF(rect().x(), rect().y() - 18, 50, 18));
    }
protected:
    void hoverMoveEvent(QGraphicsSceneHoverEvent *event) override {
        QPointF p = event->pos();
        if (isSelected() && QRectF(rect().bottomRight() - QPointF(10, 10), QSizeF(10, 10)).contains(p)) setCursor(Qt::SizeFDiagCursor);
        else setCursor(Qt::ArrowCursor);
        QGraphicsRectItem::hoverMoveEvent(event);
    }
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override {
        if (event->button() == Qt::LeftButton && cursor().shape() == Qt::SizeFDiagCursor) resizing = true;
        else QGraphicsRectItem::mousePressEvent(event);
    }
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override {
        if (resizing) { QRectF r = rect(); r.setBottomRight(event->pos()); setRect(r); }
        else QGraphicsRectItem::mouseMoveEvent(event);
    }
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override {
        resizing = false; QGraphicsRectItem::mouseReleaseEvent(event);
    }
private:
    bool resizing;
};

// 撤销/重做命令类
class AddBoxCommand : public QUndoCommand {
public:
    AddBoxCommand(QGraphicsScene *s, BBoxItem *b) : scene(s), box(b) { setText("添加标注框"); }
    void undo() override { scene->removeItem(box); }
    void redo() override { scene->addItem(box); }
private:
    QGraphicsScene *scene;
    BBoxItem *box;
};

class ImageScene : public QGraphicsScene {
    Q_OBJECT
public:
    explicit ImageScene(QUndoStack *uStack, QObject *parent = nullptr);
    int currentClassId = 0;
    QString currentClassName = "0";
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
private:
    QPointF startPoint;
    QGraphicsRectItem *tempRect;
    bool isDrawing;
    QUndoStack *undoStack;
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnOpenFolder_clicked();
    void on_btnPrev_clicked();
    void on_btnNext_clicked();
    void on_btnSaveLabel_clicked();
    void on_btnExportDataset_clicked();

    void on_listImages_currentRowChanged(int currentRow);
    void on_btnAddClass_clicked();
    void on_btnDelClass_clicked();
    void on_comboClass_currentIndexChanged(int index);

    void zoomIn();
    void zoomOut();
    void rotateImage();
    void toggleDragMode();

    void on_btnBrowseYaml_clicked();
    void on_btnStartTrain_clicked();
    void on_btnStartQuant_clicked();
    void on_btnRunInference_clicked();
    void on_btnBrowsePt_clicked();
    void on_btnBrowseOnnx_clicked();
    void on_btnBrowseTestImg_clicked();
    void on_btnRefreshHistory_clicked();

    void readProcessOutput();
    void readPredictOutput();
    void processFinished(int exitCode, QProcess::ExitStatus exitStatus);

private:
    Ui::MainWindow *ui;
    ImageScene *scene;
    QGraphicsPixmapItem *pixmapItem;
    QUndoStack *undoStack;

    QString currentFolderPath;
    QStringList imageList;
    int currentImageIndex;
    QString currentRunDir;

    void loadImage();
    void updateListLabels();
    void setupToolBarAndMenu();

    QProcess *pythonProcess;
    QProcess *predictProcess;
    QSqlTableModel *historyModel;
    QSqlTableModel *trainHistoryModel;
};
#endif // MAINWINDOW_H