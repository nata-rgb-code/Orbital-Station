#include "MainWindow.h"
#include "OpenGLWidget.h"
#include <QMenuBar>
#include <QMessageBox>
MainWindow::MainWindow(QWidget* parent):QMainWindow(parent){
 setWindowTitle("Орбитальная космическая станция — C++ / Qt / OpenGL");
 resize(1280,800);
 auto* view=new OpenGLWidget(this);setCentralWidget(view);
 auto* help=menuBar()->addMenu("Справка");
 auto* action=help->addAction("Управление");
 connect(action,&QAction::triggered,this,[this](){
   QMessageBox::information(this,"Управление","WASD — движение; Space/Ctrl — вверх/вниз; ЛКМ + мышь — ориентация; Q/E — крен; Shift — ускорение; X — торможение; F — стыковка; C — камера; R — сброс; P — пауза.\n\nДля стыковки приблизьтесь к порту на расстояние менее 2 единиц, снизьте скорость ниже 1.6 и направьте нос корабля к станции.");
 });
}
