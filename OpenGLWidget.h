#pragma once
#include <QOpenGLWidget>
#include <QElapsedTimer>
#include <QSet>
#include <QPoint>
#include "../core/Scene.h"
#include "../graphics/Renderer.h"
class OpenGLWidget : public QOpenGLWidget {
    Q_OBJECT
public:
    explicit OpenGLWidget(QWidget* parent=nullptr);
protected:
    void initializeGL() override;
    void resizeGL(int w,int h) override;
    void paintGL() override;
    void keyPressEvent(QKeyEvent* e) override;
    void keyReleaseEvent(QKeyEvent* e) override;
    void mousePressEvent(QMouseEvent* e) override;
    void mouseReleaseEvent(QMouseEvent* e) override;
    void mouseMoveEvent(QMouseEvent* e) override;
private:
    Renderer renderer;
    Scene scene;
    QElapsedTimer clock;
    QSet<int> held;
    QPoint previous;
    bool dragging=false;
    bool ready=false;
};
