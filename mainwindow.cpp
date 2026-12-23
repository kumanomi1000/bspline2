#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
: QMainWindow(parent)
, ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    scene.setSceneRect(0,0,ui->graphicsView->width()-2,ui->graphicsView->height()-2);
    ui->graphicsView->setScene(&scene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    pib=scene.addPath(QPainterPath(),QPen(Qt::magenta));
    pip=scene.addPath(QPainterPath(),QPen(Qt::blue));
    pibsp=scene.addPath(QPainterPath(),QPen(Qt::red));
    connect(&scene,SIGNAL(mousePress(QGraphicsSceneMouseEvent*)),this,SLOT(mousePress(QGraphicsSceneMouseEvent*)));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::mousePress(QGraphicsSceneMouseEvent *mouseEvent)
{
    if(mouseEvent->buttons() & Qt::LeftButton){
        QPointF pos=mouseEvent->scenePos();
        QPainterPath pp(pib->path());
        pp.addEllipse(pos.x()-2.5,pos.y()-2.5,5,5);
        pp.addText(pos+QPointF(5,4),QFont(),QString("B%1").arg(b.size()));
        pib->setPath(pp);
        b << pos;
        if(b.size()>=4){
            calcBsp();
            drawBsp();
        }
    }
}

void MainWindow::on_pushButton_clear_clicked()
{
    b.clear();
    pib->setPath(QPainterPath());
    pip->setPath(QPainterPath());
    pibsp->setPath(QPainterPath());
}

#define MAPPROX 16      // mがこれ以上だと近似計算 大きくする場合は桁あふれに注意
#define BLIMIT  15      // 近似計算の場合、計算対象の通過点数上限

// 通過点からB-Spline制御点を求める
void MainWindow::calcBsp()
{
    p.clear();
    int m=b.size();
    if(m<MAPPROX){
        // 厳密計算
        int64_t a[(MAPPROX-1)/2+1];
        int n;
        switch(m%4){
        case 0:
            a[0]=1;
            a[1]=-2;
            n=m/2+1;
            break;
        case 1:
            a[0]=1;
            a[1]=-5;
            n=(m+1)/2;
            break;
        case 2:
            a[0]=-1;
            a[1]=2;
            n=m/2+1;
            break;
        default:
            a[0]=-1;
            a[1]=5;
            n=(m+1)/2;
            break;
        }
        for(int i=2;i<n;i++)
            a[i]=-4*a[i-1]-a[i-2];
        int64_t aa=(a[n-2]+2*a[n-1])/3;
        for(int i=0;i<m;i++){
            QPointF bp(b[i]*a[n-1]/aa);
            for(int j=1;j<n-1;j++)
                bp+=(b[AMOD(i-j,m)]+b[AMOD(i+j,m)])*a[n-1-j]/aa;
            if(m%2==0)
                bp+=(b[AMOD(i+n-1,m)])*a[0]/aa;
            else
                bp+=(b[AMOD(i+n-1,m)]+b[AMOD(i+n,m)])*a[0]/aa;
            p<<bp;
        }
    }else{
        // 近似計算
        int n=(m%2==0)?m/2+1:(m+1)/2;
        for(int i=0;i<m;i++){
            double da=sqrt(3);
            QPointF bp(b[i]*da);
            if(n<=BLIMIT){
                // 打ち切りなし
                for(int j=1;j<n-1;j++){
                    da/=-2-sqrt(3);
                    bp+=(b[AMOD(i-j,m)]+b[AMOD(i+j,m)])*da;
                }
                da/=-2-sqrt(3);
                if(m%2==0)
                    bp+=(b[AMOD(i+n-1,m)])*da;
                else
                    bp+=(b[AMOD(i+n-1,m)]+b[AMOD(i+n,m)])*da;
            }else{
                // 打ち切りあり
                for(int j=1;j<BLIMIT;j++){
                    da/=-2-sqrt(3);
                    bp+=(b[AMOD(i-j,m)]+b[AMOD(i+j,m)])*da;
                }
            }
            p<<bp;
        }
    }
}

// B-Spline制御点と曲線を描画する
void MainWindow::drawBsp()
{
    QPainterPath pp;
    for(int i=0;i<p.size();i++){
        pp.addEllipse(p[i].x()-2.5,p[i].y()-2.5,5,5);
        pp.addText(p[i]+QPointF(5,4),QFont(),QString("P%1").arg(i));
    }
    pip->setPath(pp);

    QPainterPath bpp;
    int m=p.size();
    for(int i=0;i<m;i++){
        QPointF bp1=p[AMOD(i,m)];
        QPointF bp2=p[AMOD(i+1,m)];
        QPointF bp3=p[AMOD(i+2,m)];
        QPointF bzp1=(2*bp1+bp2)/3;
        QPointF bzp2=(bp1+2*bp2)/3;
        QPointF bzp3=(bp1+4*bp2+bp3)/6;
        if(i==0){
            QPointF bp0=p[AMOD(i-1,m)];
            QPointF bzp0=(bp0+4*bp1+bp2)/6;
            bpp.moveTo(bzp0);
        }
        bpp.cubicTo(bzp1,bzp2,bzp3);
    }
    pibsp->setPath(bpp);
}
