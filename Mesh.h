#pragma once
#include <QOpenGLFunctions_3_3_Core>
#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <vector>
struct Vertex {float x,y,z,nx,ny,nz,u,v;};
class Mesh {
public:
    Mesh()=default;
    ~Mesh();
    Mesh(const Mesh&)=delete;
    Mesh& operator=(const Mesh&)=delete;
    void upload(QOpenGLFunctions_3_3_Core* gl,const std::vector<Vertex>& data);
    void render(QOpenGLFunctions_3_3_Core* gl) const;
    static std::vector<Vertex> cube();
    static std::vector<Vertex> sphere(int slices=48,int stacks=32);
    static std::vector<Vertex> cylinder(int slices=32);
private:
    QOpenGLBuffer vbo{QOpenGLBuffer::VertexBuffer};
    mutable QOpenGLVertexArrayObject vao;
    int vertexCount=0;
};
