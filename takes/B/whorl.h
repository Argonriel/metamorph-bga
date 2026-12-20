// Thin whorls grow through the second sheet and fold down into a single crest.
// Each folds along its own spiral. Open panes accelerate toward the hub.
V whirlCentre(double t){
 static const Mark<V> locus[]={
   {9.0,{902,461}},{9.81,{831,498}},{10.09,{776,466}},{10.57,{659,416}},
   {11.14,{938,398}},{11.45,{1033,509}},{11.96,{727,555}},{12.36,{568,448}},
   {12.64,{676,331}},{12.946,{841,419}},{13.156,{810,485}},{13.462,{1066,359}},{13.86,{1249,320}}};
 return track(t,locus);
}
struct Whorl {
 double t,wheel,curl,glide,bloom,close,active,beat;
 V pivot;
 Whorl(double T):t(T){
   beat=impact(t,.192,.075);
   glide=S(9.32,11.4,t);
   bloom=S(9.0,10.87,t);
   close=S(13.,13.885,t);
   active=S(8.91,10.41,t)*S(14.44,13.196,t);
   wheel=-1.84*(t-10.92)-.59*S(10.013,10.58,t)-.68*S(11.327,11.95,t)-.41*S(12.10,12.65,t)-.69*S(12.85,13.6,t)+.56*close;
   curl=.97+2.3*glide+1.11*G(t,11.89,.52)-1.11*close;
   pivot=whirlCentre(t);
 }
 V place(double a,double r) const {
    double x=r*.001;
    double p=a+wheel+curl*log(1.+x*2.52)+.13*sin(2.06*a+3.*x-2.88*t)+.109*cos(.89*a+6.23*x+3.11*t);
    V d=unit(p);
    double w=r*(1.+.129*sin(2*p+3*t)+.038*cos(4*p-4.7*t)+.04*beat);
    V position=V{d.x*(1.161+.146*sin(4.45*t)),d.y*(.88+.06*cos(2.6*t))}*w;
    position.x+=.35*position.y*cos(2.25*t);
    return position.rot(.239*sin(3.2*t)) + pivot-V{320*close*x,0};
 }
 void finger(int j)const {
    int k=j*89+342;
    // Unequal spacing and stroke weights emphasize two main arcs.
    double angles[]={-.28,.26,1.35,1.68,2.05,2.98,4.41,4.79,5.13};
    double widths[]={.178,.396,.086,.135,.229,.423,.122,.232,.106};
    double a=angles[j];
    double h=widths[j]*(.90+.19*cos(3.64*t+1.95*j))*(1.-.49*close);
    double launch=S(13.035+.035*sin(j*3.1),14.22+.13*sin(j*8.1),t);
    double low=28+27*rnd(k+4)+58*(1-bloom)+34*sin(3.44*t+j)+100*rnd(k)*(.9+.44*cos(2*t+j))+68*launch;
    double high=(891+853*rnd(k+7)+174*cos(t*3.27+2.18*j))*(1.-.79*launch);
    double angle=a+.27*sin(2.41*t+1.22*j)+.098*cos(3.72*t+j);
    bool hero=(j==1||j==5||j==4);
    double startTime=8.97+rnd(k)*1.17;
    double amp=S(startTime,startTime+.74,t)*S(14.29+.132*cos(3.21*j),13.18+.18*sin(j),t);
    if(amp<.002)return;
    auto rib=[&](double u,double v){
      double f=u;
      double w=taper(pow(u,.53),.77)*(1.+.20*sin(9*u+2.13*t+j)-.21*cos(15.08*u-4.6*t+j*.24));
      return place(angle+.29*sin(2.89*u+4.11*t+j*1.82)+.32*(u-.57)*cos(2.41*t+j)+h*w*v*amp,mix(low,high,f));
    };
    auto patch=[&](C col,double x,double y,double offset,double w,double l){
       auto side=[&](double u,double s){
         return rib(mix(x,y,u),offset+(s*w)*taper(pow(u,l),.75));};
       band(col,[&](double u){return side(u,1);},[&](double u){return side(u,-1);},109);
    };
    C c=hero?cyan:(j==8||j==2?bone:blue);
    double power=S(9.29,10.675,t);
    c=tint(0x0a378d,c,power);
    band(c,[&](double u){return rib(u,-1);},[&](double u){return rib(u,1);},243);
    if(hero||j==7||j==3){
      patch(hero?blue:tint(blue,cyan,power),.016,.91,.66,.323,.85);
      patch(tint(blue,bone,power),.045,.32,-.61,.16,1.17);
      patch(c,.15,.97,-1.22,.052,1.4);
      int count=hero?7:3;
      for(int i=0;i<count;i++){
        double x=(i+.76+.34*cos(2.74*t+j+i*.53))/count;
        x=.035+.812*x;
        double s=.32/count*(1+.26*sin(3.72*t+2.16*i+j));
        double y=.62+.22*sin(2.68*t+1.87*i+j);
        auto at=[&](double u,double sign){
          double z=cos(pi*u);
          return rib(x+z*s, -.163+.26*z+sign*sin(pi*u)*y*(1.+.15*z)+.107*cos(4.4*x+t*4+j));
        };
        // A narrow pointed end and a rounded end give these panes a vein-like taper.
        band(ink,[&](double u){return at(u,1);},[&](double u){return at(u,-1);},46);
      }
    }else{
      patch(j==8||j==2?cyan:ink,.18,.945,-.120,.61,.8);
    }
    if(hero)patch(tint(0x1651c9,blue,power),.03,.89,1.47,.049,1.17);
    for(int m=0;m<9;m++){
      double u=.178+.71*rnd(k+m+33)+.116*cos(3.75*t+4.51*m);
      double off=(m%2?1:-1)*(1.22+.54*rnd(114+m+2*k));
      double r=(3+8*sq(rnd(43+m+j*21)))*amp*(.79+.32*sin(3*t+j+8.24*m));
      pearl(rib(u,off),rib(u-.02,off)-rib(u+.02,off),r,1.72+3.52*rnd(54+m+j),m==3?blue:c);
    }
 }
 void paint()const{
   if(active<.001)return;
   // The thin filaments are trails of the same rotating fluid.
   for(int i=0;i<15;i++){
     double u=.19+(.15+.035*i)*cos(1.13*t+1.06*i);
     double a=tau*rnd(447+i)+.19*sin(3.6*t+i);
     double v0=89+266*rnd(442+i);
     double v1=884+491*rnd(112+i)+281*u;
     swipe(i%3?blue:cyan,[&](double s){return place(a+.47*sin(3.7*t+5*s+i),mix(v0,v1,s));},active*(.92+3.38*rnd(i)),.65,164);
   }
   int order[]={3,6,0,8,7,2,1,5,4};
   for(int j:order)finger(j);
   for(int j=0;j<36;j++){
     double u=(t*1.06+rnd(31*j+36));
     u-=floor(u);
     double a=tau*rnd(448*3+j);
     V p=place(a,u*696);
     V q=place(a,u*696+33);
     pearl(p,p-q,(1+11*sq(rnd(j*8+112)))*active*taper(u),1.+u*4,j%6==2?bone:j%3?cyan:blue);
   }
 }
};
