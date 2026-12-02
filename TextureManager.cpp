#include "TextureManager.h"
#include <QImage>
#include <QColor>
#include <QtMath>
#include <cmath>
void TextureManager::initialize(){
    for(int id=1;id<=4;id++){
      QImage img(512,256,QImage::Format_RGBA8888);
      for(int y=0;y<img.height();y++)for(int x=0;x<img.width();x++){
        float u=float(x)/512.f,v=float(y)/256.f;
        QColor c;
        if(id==1){
          // Procedural stylization of Earth: ocean + continental noise + polar ice
          float h=std::sin(u*22+std::sin(v*17)*2)*std::sin(v*15-u*12)
                 +.5f*std::sin(u*51+v*37)+.24f*std::cos(v*67-u*39);
          bool land=h>0.42f;
          c=land?QColor(55,109+int(24*h),66):QColor(16,58+int(23*std::sin(v*3.14)),128);
          if(v<.10f||v>.90f)c=QColor(205,224,238);
        } else if(id==2){
          bool wire=(x%48<=2||y%40<=2);
          c=wire?QColor(126,174,200):QColor(17+int(10*u),47+int(28*v),107);
        } else if(id==3){
          bool seam=(x%128<2||y%64<2);c=seam?QColor(90,104,126):QColor(200+int(12*u),209,216);
        } else {
          float n=std::sin(u*43+std::sin(v*19))*std::cos(v*41-u*29);
          int opacity=n>.16f?110:0;
          c=QColor(238,246,255,opacity);
        }
        img.setPixelColor(x,y,c);
      }
      textures[id]=std::make_unique<QOpenGLTexture>(img.mirrored());
      textures[id]->setMinificationFilter(QOpenGLTexture::LinearMipMapLinear);
      textures[id]->setMagnificationFilter(QOpenGLTexture::Linear);
      textures[id]->setWrapMode(QOpenGLTexture::Repeat);
    }
}
void TextureManager::bind(int id){
    if(id>=1&&id<=4&&textures[id])textures[id]->bind(0);
}
