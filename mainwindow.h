#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QGraphicsSceneMouseEvent>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class Scene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit Scene(QObject *parent = nullptr){ Q_UNUSED(parent) }

signals:
    void mousePress(QGraphicsSceneMouseEvent *mouseEvent);

protected:
    virtual void mousePressEvent(QGraphicsSceneMouseEvent *mouseEvent) override
    { emit mousePress(mouseEvent); }
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void mousePress(QGraphicsSceneMouseEvent *mouseEvent);
    void on_pushButton_clear_clicked();

private:
    Scene scene;
    QGraphicsPathItem *pib;     // 通過点のパス図形アイテム
    QGraphicsPathItem *pip;     // B-Spline制御点のパス図形アイテム
    QGraphicsPathItem *pibsp;   // B-Spline曲線のパス図形アイテム
    QList<QPointF> b;           // 通過点
    QList<QPointF> p;           // B-Spline制御点
    void calcBsp();             // 通過点からB-Spline制御点を求める
    void drawBsp();             // B-Spline制御点と曲線を描画する

private:
    Ui::MainWindow *ui;
};

#define AMOD(m,d) ((((m)%(d))+(d))%(d)) // 切り捨て除算の剰余（Pythonの%相当）

#endif // MAINWINDOW_H
