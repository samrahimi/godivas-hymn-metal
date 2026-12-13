#pragma once
#include <CoreGraphics/CoreGraphics.h>
#include "markpaths.h"
namespace MarkPaths{
template<size_t N> void paint(CGContextRef ctx,const Op (&a)[N],float radius=0,bool evenOdd=true){
 CGContextBeginPath(ctx);CGContextSetLineJoin(ctx,kCGLineJoinRound);
 for(auto &cmd:a){
  auto &v=cmd.v;
  switch(cmd.verb){
   case 0:CGContextMoveToPoint(ctx,v[0],v[1]);break;
   case 1:CGContextAddLineToPoint(ctx,v[0],v[1]);break;
   case 2:CGContextAddCurveToPoint(ctx,v[0],v[1],v[2],v[3],v[4],v[5]);break;
   case 3:CGContextAddQuadCurveToPoint(ctx,v[0],v[1],v[2],v[3]);break;
   case 4:CGContextClosePath(ctx);break;
  }
 }
 CGContextSetLineWidth(ctx,radius*2);
 CGContextDrawPath(ctx,radius?(evenOdd?kCGPathEOFillStroke:kCGPathFillStroke):(evenOdd?kCGPathEOFill:kCGPathFill));
}
inline void cuts(CGContextRef ctx,int H,int cell){
 CGContextSetGrayFillColor(ctx,1,1);CGContextSetGrayStrokeColor(ctx,1,1);
 for(int i=0;i<3;i++){
  CGContextSaveGState(ctx);
  CGContextTranslateCTM(ctx,(3.5*i+.0875)*cell,H-28.09*cell);
  CGContextScaleCTM(ctx,cell*3.325/93.,-cell*3.82/109.);
  if(i==0){paint(ctx,varsity1,1.76,false);paint(ctx,varsity2,1.52,false);}
  if(i==1)paint(ctx,varsity1);
  if(i==2)paint(ctx,varsity2);
  CGContextRestoreGState(ctx);
 }
 for(int i=0;i<2;i++){
  CGContextSaveGState(ctx);
  CGContextTranslateCTM(ctx,(i==0?10.5:17.)*cell,H-28*cell);
  CGContextScaleCTM(ctx,cell*6.5/600.,-cell*2.6/240.);
  if(i==0){paint(ctx,skule0);paint(ctx,skule1);paint(ctx,skule2);paint(ctx,skule3);paint(ctx,skule4,.88);}
  else paint(ctx,skule5);
  CGContextRestoreGState(ctx);
 }
}
}
