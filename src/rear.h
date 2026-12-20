struct Facet{VV points;V center;};
struct Net {
 vector<Facet> cells;
 Net(){
  VV src;
  for(int i=-6;i<=6;i++) for(int j=-6;j<=6;j++){
     int seed=(i+8)*290+(j+8)*16;
     src.push_back({430.*i+(j%2?128:0)+254*(rnd(seed)-.43),349.*j+251*(rnd(seed+1)-.54)});
  }
  for(V p:src){
    VV poly={{-3700,-3600},{3700,-3600},{3700,3600},{-3700,3600}};
    for(V q:src){
      V d=q-p; if(d.sq()<1||d.sq()>2.12e6)continue;
      VV out;
      for(int i=0;i<int(poly.size());i++){
         V a=poly[i],b=poly[(i+1)%poly.size()];
         double x=dot(a-(p+q)*.5,d),y=dot(b-(p+q)*.5,d);
         if(x<=0)out.push_back(a);
         if((x<=0)!=(y<=0))out.push_back(mix(a,b,x/(x-y)));
      }
      poly=out;
    }
    cells.push_back({poly,p});
  }
 }
 void paint(double t,V pivot)const{
   double pull=S(8.88,11.43,t);
   double angle=.21*sin(t*2.19)+.084*cos(t*3.72)-.377*pull;
   double focus=G(t,8.9,.53);
   V drift={232*sin(2.56*t-1.8)-335*pull,126*cos(2.87*t-.15)+54*sin(4.77*t)};
   auto map=[&](V p){
      double x=p.x,y=p.y;
      p.x+=58*sin(y*.0051-2.65*t)+45*cos(.0048*x+.0061*y-2.03*t);
      p.y+=52*sin(x*.0053-3.35*t)+28*cos(.003*x+.007*y-2.93*t);
      p=V{p.x*(1.02+.21*focus+1.63*pull),p.y*(.94+.24*focus-.38*pull)};
      p.x+=p.y*(.5*sin(t*2.43)-1.85*pull);
      V v=p.rot(angle)+V{800,450}+drift-pivot;
      double twist=S(8.77,10.91,t)*2.93;
      return pivot+v.rot(twist*(1.-exp(-v.len()*.00128)));
   };
   clear(0x114ec2);
   int idx=0;
   for(const auto &c:cells){
     idx+=17;
     V ctr=map(c.center);
     if(abs(ctr.x-800)>2100||abs(ctr.y-450)>1240)continue;
     double retreat=S(9.50+.153*cos(idx),10.835+.159*sin(idx),t);
     double radius=(.277+.093*sin(2.84*t+idx))*(1.-.6*pull)*(1.-retreat);
     double thickness=.94+.039*pull+.018*cos(2.17*t+2.12*idx)+.08*retreat;
     auto pen=[&](V p){return map(mix(c.center,p,thickness));};
     int n=c.points.size();
     for(int i=0;i<n;i++){
        V a=c.points[(i+n-1)%n],b=c.points[i],d=c.points[(i+1)%n];
        double r=radius*(.88+.26*sin(i*3.72+idx+t*3.64));
        V prev=mix(a,b,.5),entry=mix(b,a,r),leave=mix(b,d,r),next=mix(b,d,.5);
        if(!i)M(pen(prev));
        for(int j=1;j<=8;j++)L(pen(mix(prev,entry,j/8.)));
        for(int j=1;j<=13;j++){
          double u=j/13.;
          L(pen(entry*sq(1.-u)+b*(2*u*(1.-u))+leave*sq(u)));
        }
        for(int j=1;j<=8;j++)L(pen(mix(leave,next,j/8.)));
     }
     carve(true);fill(ink);carve(false);
   }
 }
};
void backFilm(double t,V p){
 double alpha=S(4.91,5.98,t)*(.437+.09*sin(3.2*t-1.17));
 if(t>11.04||alpha<.001)return;
 static const Net rear;
 save();layer();
 rear.paint(t,p);
 composite(alpha);pop();
}
