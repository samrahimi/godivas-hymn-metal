// Blend a premultiplied Core Graphics interface over the film, in display space.
struct Quad {float4 position [[position]]; float2 uv;};
vertex Quad fullscreen(uint i [[vertex_id]]){
 float2 p=float2((i<<1)&2,i&2);
 return {float4(p*float2(2,-2)+float2(-1,1),0,1),p};
}
fragment float4 present(Quad p [[stage_in]],texture2d<float> scene [[texture(0)]],texture2d<float> overlay [[texture(1)]]){
 float2 uv=p.uv;
 float2 delta=1./float2(scene.get_width(),scene.get_height());
 float4 h=overlay.sample(lin,uv);
 float3 s=scene.sample(lin,uv).rgb;
 // A short edge-directed resolve for the fine bright contours in the rig.
 float3 a=scene.sample(lin,uv+delta*float2(-.55,-.55)).rgb;
 float3 b=scene.sample(lin,uv+delta*float2(.55,-.55)).rgb;
 float3 c=scene.sample(lin,uv+delta*float2(-.55,.55)).rgb;
 float3 d=scene.sample(lin,uv+delta*float2(.55,.55)).rgb;
 float3 l=float3(.299,.587,.114);
 float2 normal=float2(dot(a+c-b-d,l),dot(a+b-c-d,l));
 float v=length(normal);
 float2 dir=float2(-normal.y,normal.x)*delta/max(.15,v);
 float3 sides=.5*(scene.sample(lin,uv+.74*dir).rgb+scene.sample(lin,uv-.74*dir).rgb);
 float3 softened=.25*(a+b+c+d);
 s=mix(s,.52*s+.34*sides+.14*softened,smoothstep(.16,.62,v));
 return float4(h.rgb+(1.-h.a)*s,1.);
}
