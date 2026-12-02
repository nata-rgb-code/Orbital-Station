#include "Mesh.h"
#include <QtMath>
#include <QVector3D>
#include <cmath>
Mesh::~Mesh(){}
void Mesh::upload(QOpenGLFunctions_3_3_Core* gl,const std::vector<Vertex>& data){
    vertexCount=int(data.size());vao.create();vao.bind();vbo.create();vbo.bind();
    vbo.allocate(data.data(),vertexCount*int(sizeof(Vertex)));
    gl->glEnableVertexAttribArray(0);gl->glVertexAttribPointer(0,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(0));
    gl->glEnableVertexAttribArray(1);gl->glVertexAttribPointer(1,3,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(3*sizeof(float)));
    gl->glEnableVertexAttribArray(2);gl->glVertexAttribPointer(2,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(6*sizeof(float)));
    vbo.release();vao.release();
}
void Mesh::render(QOpenGLFunctions_3_3_Core* gl) const {vao.bind();gl->glDrawArrays(GL_TRIANGLES,0,vertexCount);vao.release();}
std::vector<Vertex> Mesh::cube(){
    std::vector<Vertex> out;
    auto quad=[&](float nx,float ny,float nz,const QVector3D& a,const QVector3D& b,const QVector3D& c,const QVector3D& d){
      QVector3D p[6]={a,b,c,a,c,d};float uv[6][2]={{0,0},{1,0},{1,1},{0,0},{1,1},{0,1}};
      for(int i=0;i<6;i++)out.push_back({p[i].x(),p[i].y(),p[i].z(),nx,ny,nz,uv[i][0],uv[i][1]});};
    float s=.5f;
    quad(0,0,1,{-s,-s,s},{s,-s,s},{s,s,s},{-s,s,s});
    quad(0,0,-1,{s,-s,-s},{-s,-s,-s},{-s,s,-s},{s,s,-s});
    quad(1,0,0,{s,-s,s},{s,-s,-s},{s,s,-s},{s,s,s});
    quad(-1,0,0,{-s,-s,-s},{-s,-s,s},{-s,s,s},{-s,s,-s});
    quad(0,1,0,{-s,s,s},{s,s,s},{s,s,-s},{-s,s,-s});
    quad(0,-1,0,{-s,-s,-s},{s,-s,-s},{s,-s,s},{-s,-s,s});
    return out;
}
std::vector<Vertex> Mesh::sphere(int slices,int stacks){
    std::vector<Vertex> v;
    auto point=[&](int i,int j){
       float a=float(M_PI)*i/stacks,b=2*float(M_PI)*j/slices;
       float x=std::sin(a)*std::cos(b),y=std::cos(a),z=std::sin(a)*std::sin(b);
       return Vertex{x*.5f,y*.5f,z*.5f,x,y,z,float(j)/slices,float(i)/stacks};};
    for(int i=0;i<stacks;i++)for(int j=0;j<slices;j++){
      auto a=point(i,j),b=point(i+1,j),c=point(i+1,j+1),d=point(i,j+1);
      v.insert(v.end(),{a,b,c,a,c,d});}
    return v;
}
std::vector<Vertex> Mesh::cylinder(int slices){
    std::vector<Vertex> v;
    for(int j=0;j<slices;j++){
      float a=2*float(M_PI)*j/slices,b=2*float(M_PI)*(j+1)/slices;
      auto side=[](float ang,float y,float u){return Vertex{.5f*std::cos(ang),y,.5f*std::sin(ang),std::cos(ang),0,std::sin(ang),u,y+.5f};};
      Vertex a0=side(a,-.5f,float(j)/slices),a1=side(a,.5f,float(j)/slices);
      Vertex b0=side(b,-.5f,float(j+1)/slices),b1=side(b,.5f,float(j+1)/slices);
      v.insert(v.end(),{a0,b0,b1,a0,b1,a1});
      for(int k=0;k<2;k++){
        float y=k? .5f:-.5f,n=k?1.f:-1.f;
        Vertex center{0,y,0,0,n,0,.5f,.5f};
        Vertex va{.5f*std::cos(a),y,.5f*std::sin(a),0,n,0,.5f+.5f*std::cos(a),.5f+.5f*std::sin(a)};
        Vertex vb{.5f*std::cos(b),y,.5f*std::sin(b),0,n,0,.5f+.5f*std::cos(b),.5f+.5f*std::sin(b)};
        if(k)v.insert(v.end(),{center,vb,va});else v.insert(v.end(),{center,va,vb});
      }
    }
    return v;
}
