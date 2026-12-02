#include "OpenGLWidget.h"
#include <QPainter>
#include <QTimer>
#include <QKeyEvent>
#include <QMouseEvent>
#include <algorithm>
OpenGLWidget::OpenGLWidget(QWidget* parent):QOpenGLWidget(parent){
 setFocusPolicy(Qt::StrongFocus);setMouseTracking(true);
 auto* timer=new QTimer(this);connect(timer,&QTimer::timeout,this,QOverload<>::of(&QWidget::update));timer->start(16);
 clock.start();
}
void OpenGLWidget::initializeGL(){ready=renderer.initialize();}
void OpenGLWidget::resizeGL(int w,int h){if(ready)renderer.resize(w,h);}
void OpenGLWidget::paintGL(){
 float dt=std::min(.05f,float(clock.restart())/1000.f);
 scene.update(dt,held);
 if(ready)renderer.render(scene);
 QPainter painter(this);painter.setRenderHint(QPainter::Antialiasing);
 painter.setPen(QColor(202,226,250));
 painter.setFont(QFont("Consolas",11,QFont::Bold));
 painter.drawText(22,33,"ORBITAL STATION  /  FLIGHT SIMULATOR");
 painter.setFont(QFont("Consolas",10));
 painter.drawText(22,57,QString("СКОРОСТЬ: %1 u/s     ДИСТАНЦИЯ: %2 u").arg(scene.flight.speed(),0,'f',1).arg(scene.docking.distance(scene.flight),0,'f',1));
 painter.drawText(22,79,scene.docking.status(scene.flight));
 painter.setPen(QColor(154,182,210));
 painter.drawText(22,height()-56,"WASD/SPACE/CTRL  движение   |   Q/E  крен   |   мышь+ЛКМ  поворот");
 painter.drawText(22,height()-34,"SHIFT  ускорение  |  X  тормоз  |  F  стыковка  |  C  камера  |  P  пауза  |  R  рестарт");
 if(scene.messageTime>0){painter.setPen(QColor(118,225,185));painter.drawText(rect().adjusted(0,110,0,0),Qt::AlignHCenter|Qt::AlignTop,scene.message);}
 if(!ready){painter.setPen(Qt::red);painter.drawText(rect(),Qt::AlignCenter,"Не удалось создать шейдеры. Проверьте OpenGL 3.3.");}
}
void OpenGLWidget::keyPressEvent(QKeyEvent* e){
 if(e->isAutoRepeat())return;
 if(e->key()==Qt::Key_C)scene.cameraMode=(scene.cameraMode+1)%3;
 else if(e->key()==Qt::Key_F)scene.dock();
 else if(e->key()==Qt::Key_P)scene.paused=!scene.paused;
 else if(e->key()==Qt::Key_R)scene.reset();
 else held.insert(e->key());
 e->accept();
}
void OpenGLWidget::keyReleaseEvent(QKeyEvent* e){if(!e->isAutoRepeat())held.remove(e->key());e->accept();}
void OpenGLWidget::mousePressEvent(QMouseEvent* e){if(e->button()==Qt::LeftButton){dragging=true;previous=e->pos();}setFocus();}
void OpenGLWidget::mouseReleaseEvent(QMouseEvent* e){if(e->button()==Qt::LeftButton)dragging=false;}
void OpenGLWidget::mouseMoveEvent(QMouseEvent* e){
 if(dragging&&scene.cameraMode!=2){QPoint d=e->pos()-previous;scene.flight.look(d.x(),d.y());}
 previous=e->pos();
}
