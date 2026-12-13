#pragma once
#include "../../StageKit/Scene.h"
namespace Godiva {
using namespace StageKit;
// Decals face +Z. Heights and widths refer to the complete crest.
inline void patchFace(V p,float w,float h,M paint,float x,float y,float spanX,float spanY){
 Xform tr={cur.x*(.5f*w),cur.y*(.5f*h),cur.z,cur.pt(p)};
 tr.x.w=spanX; tr.y.w=spanY;
 put(TextShape,tr,paint,x,y);
}
inline void varsityT(V p,float h){
 float w=.874f*h;
 patchFace(p,w,h,M(0xfff9ed,.18,.35,.25),.0,28,3.5,4);
 patchFace(p+V(0,0,.004*h),w,h,M(0x00204e,.23,.295),3.5,28,3.5,4);
 patchFace(p+V(0,0,.008*h),w,h,M(0xcd1239,.2,.27,.22),7,28,3.5,4);
}
inline void skule(V p,float width){
 float h=.4f*width;
 patchFace(p,width,h,M(0xffcf26,.31,.27,.42),10.5,28,6.5,2.6);
 patchFace(p+V(0,0,.004*width),width,h,M(0xf34016,.19,.3,.34),17,28,6.5,2.6);
}

} // namespace Godiva
