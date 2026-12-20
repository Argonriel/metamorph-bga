// The circled figure is a sliver of the film: a blunt end, two windows
// and a slit running out into unequal, hair-thin points. Body coordinates
// are measured by distance into the preceding path, in units of length.
struct Sliver {
 double end, lane, speed, length, stroke;
 bool low;
 C pigment;
};
constexpr Sliver shoal[]={
 {1318,-22,581,260,.73,false,cyan},
 {1101, 48,532,172,.55,false,blue},
 { 923,-43,531,167,.77,false,cyan},
 { 776, 52,495,293,.91,false,cyan},
 { 535,-54,458,228,.70,false,blue},
 { 377, 36,452,193,.65,false,cyan},
 { 102,-49,438,342,.74,false,cyan},
 {1590, 28,673,226,.77,true,cyan},
 {1250,-50,610,182,.55,true,blue},
 {1076, 54,560,324,.87,true,cyan},
 { 836,-38,540,223,.63,true,cyan},
 { 541, 71,498,212,.67,true,blue},
 { 416,-42,474,162,.74,true,cyan},
 { 176, 39,433,295,.91,true,cyan},
};
struct Current {
  Sliver fish;double t,phase;int id;
  V route(double u) const{
    static const Mark<V> north[]={
      {-3100,{-2590,730}},{-1200,{-664,260}},{-461,{-26,267}},
      {0,{410,151}},{373,{772,156}},{710,{1101,138}},
      {985,{1366,143}},{1150,{1513,195}},{1323,{1480,358}},
      {1530,{1335,507}},{1760,{1123,475}}};
    static const Mark<V> south[]={
      {-3100,{4190,204}},{-1200,{2391,655}},{-462,{1666,620}},
      {0,{1226,749}},{340,{892,719}},{665,{563,756}},
      {935,{317,698}},{1110,{201,560}},{1280,{258,399}},
      {1450,{417,350}},{1820,{779,460}}};
    return fish.low?track(u,south):track(u,north);
  }
  V lane(double s,double time) const {
    V p=route(s);
    V n=(route(s+3.)-route(s-3.)).unit().perp();
    double wave=fish.lane*(.88+.27*cos(2.11*time+.0045*s+phase))+
       29*sin(.0075*s-1.76*time+phase)+14*sin(.012*s-2.84*time+.39*phase);
    double y=fish.low?1:-1;
    p.y+=y*(44*G(time,16.81,.332)+19*G(time,17.45,.256));
    p.y+=24.*sin(.0038*s+2.76*time+phase*.31);
    // The two currents curl inward only once the centre is free.
    p.y+=-y*(fish.low?72:95)*S(18.381,19.36,time)*S(112.,850.,s);
    if(!fish.low)p.y-=96.*S(957.,1204.,s)*S(19.075,18.788,time);
    if(id==3)p.y+=99.*S(17.89,19.36,time)-52.*G(time,18.527,.237)-26.*G(time,17.62,.271);
    if(id==1)p.y+=85.*G(time,17.34,.418);
    if(id==4)p.y+=37.*G(time,18.49,.26);
    if(id==2)p.y-=8.*G(time,17.13,.26);
    if(id==7)p.y+=138.*S(18.479,19.31,time);
    if(id==11)p.y-=131.*S(18.386,19.275,time);
    if(id==5)p.y+=77.*S(18.276,19.165,time);
    return p+n*wave;
  }
  double distance(double time)const{
    double x=time-19.;
    return fish.end+fish.speed*x+(id==0?106.*G(time,17.477,.758):0.)+33.*(sin(4.51*x+phase)-sin(phase))+
      36.*(cos(2.38*x+.47*phase)-cos(.47*phase))-
      96.*S(18.897,17.81,time+.096*sin(phase));
  }
  void paint()const{
    if(distance(t)<-710.)return;
    // Follow the actual curved stream. The shoulder rolls first and the tips
    // follow the same turn later. Sample in arc length to preserve the silhouette.
    const int N=88;
    V path[N+1],normal[N+1];
    double beat=phase+(t-16.)*(7.88+1.36*sin(phase))+.481*sin(3.84*t+phase*.84);
    double length=fish.length*(.96+.089*cos(beat*.58)+.04*sin(beat));
    V tip=lane(distance(t),t);
    V p=tip;
    double d=distance(t),step=length/N,stretch=0.;
    V prior={};
    for(int k=0;k<=N;k++){
       double x=k*1./N;
       double a=t-stretch/(fish.speed*1.58);
       V n=lane(d,a)-lane(d-5.,a-.0037);
       double bend=(.048+.214*x+.318*x*x)*sin(beat-5.87*x)+.193*x*cos(beat*.73-6.11*x);
       V tang=n.unit().rot(bend);
       if(k)tang=(prior*.53+tang*.47).unit();
       if(k)p=p-tang*step;
       path[k]=p;normal[k]=tang.perp();
       prior=tang;
       d-=step/clamp(n.len()*.20,.66,1.69);stretch+=step;
    }
    double thick=fish.stroke*(1.+.149*cos(beat*.51)+.089*sin(.93*beat));
    auto at=[&](V uv){
       double u=sat(uv.x)*N;
       int k=min(N-1,(int)u);
       V q=mix(path[k],path[k+1],u-k);
       V n=mix(normal[k],normal[k+1],u-k);
       return q+n*(uv.y*length*thick);
    };
    double fin=.111+.041*sin(beat-4.12);
    double end=.107+.049*cos(.73*beat);
    double notch=.593+.025*cos(beat*.71);
    V last={0,0};
    auto arc=[&](V p1,V p2,V p3,int count=21){
       for(int k=1;k<=count;k++){
         double r=k*1./count,f=1.-r;
         L(at(last*(f*f*f)+p1*(3*f*f*r)+p2*(3*f*r*r)+p3*(r*r*r)));
       }
       last=p3;
    };
    M(tip);
    arc({.036,.048},{.202,.088},{.367,.084});
    arc({.577,.079},{.729,.042},{1.,fin},32);
    arc({.892,.060},{notch+.017,.079},{notch,.005});
    arc({notch-.009,-.036},{.711,-.052},{.878,-end});
    arc({.694,-.063},{.651,-.081},{.449,-.087});
    arc({.24,-.098},{.032,-.049},{0,0},32);
    fill(fish.pigment);
    for(int j=0;j<2;j++){
       double mid=(j?.474:.318)+.014*cos(beat*.536+.97*j);
       double radius=(j?.055:.045)+.011*sin(phase+1.95*j)+.005*cos(beat+2.21*j);
       loop(ink,[&](double a){
         V v=V{radius*cos(a),(.032+.006*j+.006*cos(phase+1.5*j))*sin(a)*(1.+.081*cos(a))}.rot(.079*sin(beat*.5+2*j));
         return at(v+V{mid,.004+.012*sin(beat*.384+.83*j)});
       },50);
    }
    if(fish.length>246&&fish.pigment==cyan)
       swipe(bone,[&](double u){return at({.233+.526*u,.073+.005*sin(pi*u*2.)-.017*u});},.0051*length,.947);
  }
};
void school(double t){
  if(t<15.17)return;
  for(int i=0;i<int(size(shoal));i++)Current{shoal[i],t,2.466*i+.35,i}.paint();
}
