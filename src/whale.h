// 1 ties the crest in a loose knot, 2 turns it into tilted sections.
// 0 preserves the earlier animal silhouette for comparison.
static const int mode=[](){auto q=getenv("SHAPE");return q?clamp(atoi(q),0,2):2;}();
// The snapped ribbons gather into one wave. Its upper edge arches clear of the water
// and its underside opens, then the exact same band folds around the red light.
V sunPath(double t){
 static const Mark<V> tracklist[]={
  {57.57,{801,448}},{58.35,{795,385}},{59.97,{867,458}},{61.21,{735,345}},
  {62.39,{643,277}},{63.9,{808,186}},{65.36,{1007,142}},{66.46,{1061,196}},
  {66.89,{1105,117}},{67.48,{1091,147}},{68.84,{922,324}},{69.86,{756,362}},
  {70.43,{663,393}},{71.03,{651,383}},{72.48,{868,454}},{73.41,{866,435}},{74.4,{804,413}},
  {75.19,{817,455}},{75.94,{785,466}},{76.19,{798,505}},{76.52,{799,469}},{76.92,{823,489}}};
 double a=t-JOIN;
 V end={823+37*sin(7*a),489.-30*cos(5*a)-61*G(a,.81,.1)};
 return mix(track(t,tracklist),end,S(76.59,JOIN,t));
}
struct Sounding {
 static constexpr int N=290;
 double t,dt,phase,L0,attack,birth,roll,flush,whale,angle,lean,song,cast,slide,pluck;
 V light,centre,axis[N+1],normal[N+1];
 double depthTop[N+1],depthBase[N+1];
 V sample(const V *a,double u) const{
  double v=sat(u)*N;int i=min(N-1,int(v));return mix(a[i],a[i+1],v-i);
 }
 double dep(const double *a,double u)const{
  double v=sat(u)*N;int i=min(N-1,int(v));return mix(a[i],a[i+1],v-i);
 }
 V P(double u,double v)const{
  return sample(axis,u)+sample(normal,u)*mix(dep(depthTop,u),dep(depthBase,u),v);
 }
 V Nrm(double u)const{return sample(normal,u);}
 double opening(double u)const {
  return S(60.16+.92*u,62.66+1.17*u,t)*S(69.34+.72*u,66.84+.69*u,t);
 }
#include "tension.h"
 Sounding(double now):t(now),dt(t-57.59){
  static const Mark<V> pos[]={{59.4,{595,563}},{60.7,{632,508}},{61.41,{712,544}},{62.43,{764,493}},{63.6,{757,428}},{64.97,{793,386}},{65.85,{815,389}},{66.54,{865,398}},{67.32,{894,445}},{68.11,{961,557}},{69.9,{949,549}}};
  static const Mark<double> len[]={{59.9,1972},{61.55,1760},{62.43,1580},{63.8,1302},{64.98,1180},{65.86,1188},{66.58,1236},{67.33,1455},{68.38,1724},{69.42,2190}};
  static const Mark<double> pitch[]={{59.4,-.13},{61.21,-.11},{62.43,-.255},{63.73,-.245},{64.6,-.159},{65.57,-.034},{66.43,.013},{67.13,.158},{68.6,.31},{70.21,.076}};
  centre=track(t,pos);L0=track(t,len);angle=track(t,pitch);
  phase=1.53*dt+.24*sin(dt*1.75);
  light=sunPath(t);
  song=0;
  for(double at:{61.205,62.431,66.564,67.17,70.855,74.36})song+=G(t,at,t<at?.098:.438);
  birth=S(58.44,60.98,t);
  attack=S(57.59,58.45,t);
  roll=S(68.34,73.87,t);
  flush=S(73.52,75.74,t);
  whale=opening(.41);
  cast=G(t,66.71,.35);
  slide=S(67.21,69.64,t);
  pluck=G(t,61.22,.61)+G(t,66.76,.71)+G(t,71.22,.66);
  lean=.10*sin(t*2.18)+.13*song;
  V bone[N+1];
  // Integrate an inextensible centreline from head to tail. The travelling
  // pitch change grows only past the shoulder.
  V prev;
  for(int i=0;i<=N;i++){
    double u=i/double(N);
    double bend=angle+.057*cos(phase-.65*u)
       +.47*sin(tau*.99*u+.888)
       +(.058+.527*u*u)*sin(phase-5.51*u)
       -.28*G(u,.87,.128)+.21*G(t,67.05+.75*u,.49);
    V h=unit(bend);
    if(i)bone[i]=bone[i-1]-(h+prev).unit()*(L0/N);
    prev=h;
  }
  V offset=centre-sample(bone,.435);
  double close=S(68.24,70.62,t);
  static const Mark<double> radii[]={{68.2,703.},{69.4,632.},{70.44,554.},{71.37,464.},{72.84,321.},{73.61,307.},{74.34,335.},{75.48,290.}};
  static const Mark<double> turns[]={{68.2,.02},{69.4,-.09},{70.69,-.31},{71.54,-.46},{72.51,-.18},{73.47,-.53},{74.51,-.04},{75.48,.42}};
  static const Mark<double> openings[]={{68.2,.5},{69.52,1.77},{70.8,3.94},{71.59,4.48},{72.93,5.29},{73.5,5.02},{74.42,5.85},{75.56,6.28}};
  double turnAngle=track(t,turns);
  double wrap=track(t,openings);
  double radius=track(t,radii);
  Tension curl(t,light);
  for(int i=0;i<=N;i++){
    double u=i/double(N),f=mode?0.:opening(u),d=.5-u;
    double x=800+2510*d;
    double wav=134*sin(7.58*u+1.08*dt+.36)+41*cos(14.1*u-1.6*dt+.57)+27*sin(3.52*dt+9.1*u);
    double level=551-46*sin(.92*dt)+33*song;
    V flat={x,level+wav};
    double q=d*wrap;
    // Trace a wide, gradually tightening arc. The bend is governed by
    // one span of music, so the quieter response never jolts the frame.
    double lobe=.069*cos(3*q+t*1.53)+.022*sin(5*q-1.11*t);
    double r=radius*(1.+lobe*(1.-.45*roll));
    double shift=133*(1.-roll);
    V arc=light+V{r*sin(q)*(1.+.18*(1.-roll)),r*cos(q)*(.74+.26*roll)-shift}.rot(turnAngle);
    V sea=mix(flat,arc,close);
    if(curl.bind>0.)sea=mix(sea,curl.edge(tau*u+curl.twirl*curl.bind,.084),curl.bind);
    axis[i]=mix(sea,bone[i]+offset,f);
    double surf=pow(max(0.,sin(u*pi)),.58);
    double thickness=(21.+23*sq(sin(u*5.11+dt*1.72))+13*song+21*G(t,70.83,.61))*surf;
    thickness*=1.-.16*G(t,74.93,.36);
    double ratio=(u<1)?pow(1-u,1.12):0.;
    double nose=pow(max(0.,1-exp(-u*21.)),.47);
    double flank=pow(max(0.,sin(pi*pow(u,.672))),.89);
    double top=L0*nose*(.042*ratio+.079*flank+.008*surf);
    double underside=L0*nose*(.115*ratio+.059*flank+.005*surf);
    top*=1.-.39*S(.43,.851,u);
    underside*=1.-.54*S(.36,.79,u);
    top+=L0*(.009*G(u,.805,.142)+.039*G(u,.911,.068))*S(1.,.933,u);
    underside+=L0*(.005*G(u,.804,.129)+.011*G(u,.907,.061))*S(1.,.94,u);
    thickness*=1.-extent();
    depthTop[i]=-mix(thickness,top,f)*birth*(1.-flush);
    depthBase[i]=mix(thickness,underside,f)*birth*(1.-flush);
  }
  light=pilot(light);
  for(int i=0;i<=N;i++){
    normal[i]=(axis[max(0,i-1)]-axis[min(N,i+1)]).unit().perp();
  }
 }
 void inlay(C pigment,double a,double b,double v1,double v2,double width,double k)const{
  auto edge=[&](double z,double dir){
    double s=mix(a,b,z),v=mix(v1,v2,sm(z));
    return P(s,v+dir*width*taper(pow(z,k),.77));
  };
  band(pigment,[&](double z){return edge(z,1.);},[&](double z){return edge(z,-1.);},132);
 }
 double extent()const{
   return mode?S(59.56,62.56,t)*S(69.95,67.025,t):0.;
 }
 void dorsal()const{
  double f=opening(.633)*S(60.69,62.75,t)*S(69.11,67.27,t);
  if(f<.0005)return;
  V a=P(.527,.064),b=P(.779,.112);
  V tip=P(.681,.0)+V{-.043,-.073}.rot(angle)*L0*f;
  M(a);B(P(.609,.016),tip+V{.037,.033}*L0*f,tip);
  B(tip+V{.005,.046}*L0*f,P(.721,-.008),b);L(P(.642,.24));fill(blue);
  M(a);B(P(.609,.016),tip+V{.037,.033}*L0*f,tip);B(P(.654,.05),P(.588,.14),a);fill(cyan);
 }
 void flipper()const{
  double f=S(61.58,63.77,t)*S(68.71,66.96,t);if(f<.001)return;
  V R=P(.221,.685);
  double kick=.14*cos(1.43*dt+1.88)+.16*G(t,66.6,.63);
  V fore=unit(-.45+angle+kick-.245*f),across=fore.perp();
  double reach=f*L0;
  V end=R-fore*(reach*.339);
  auto edge=[&](double u,double v){
    V p=mix(R,end,u)+across*(.025*reach*sin(tau*u+.26)*taper(u)+.023*reach*sq(u)*cos(phase-2.14*u));
    double w=reach*(.004+.054*taper(pow(u,.68),.82))*pow(max(0.,1.-u),.81);
    return p+across*(w*v);
  };
  auto grad=[&](C col,double v,double w){
    band(col,[&](double u){return edge(u,v);},[&](double u){return edge(u,w);},109);
  };
  grad(blue,-1.,1.);grad(cyan,.12,1.);
  lens(ink,[&](double u){return edge(u,-.126-.55*sin(u*5.6));},0.,.86,.0079*reach,.77,91);
  lens(bone,[&](double u){return edge(u,.863);},.075,.814,.0033*reach,1.02,71);
 }
#include "flume.h"
#include "geometry.h"
 void body()const{
  if(birth<.001||flush>=1.)return;
  if(!mode){flare();dorsal();}
  auto at=[](double x){return .5-.5*cos(pi*x);};
  band(blue,[&](double x){return P(at(x),0.);},[&](double x){return P(at(x),1.);},320);
  save();
  M(P(0,0));for(int j=1;j<=N;++j)L(P(j/double(N),0));
  for(int j=N-1;j>=0;j--)L(P(j/double(N),1));clip();
  inlay(cyan,.001,.989,.04,.26,.162,.59);
  inlay(ink,.035,.953,.14,.73,.198,1.14);
  inlay(blue,.121,.812,.179,.91,.073,.87);
  inlay(ink,.194,.89,.671,.53,.186,.83);
  inlay(cyan,.002,.744,.772,.843,.208,.67);
  inlay(blue,.007,.589,.862,.725,.097,1.23);
  inlay(bone,.008,.436,.921,.964,.031,.73);
  inlay(ink,.002,.272,.51,.658,.042,.82);
  inlay(cyan,.014,.465,.88,.963,.07,.81);
  inlay(bone,.005,.323,.065,.049,.022,.49);
  inlay(ink,.413,.762,.13,.502,.094,1.13);
  inlay(cyan,.61,.997,.404,.25,.119,1.28);
  if(!mode&&whale>.0001){
    for(int j=0;j<4;j++){
     auto line=[&](double u){return P(.002+.007*j+.24*u,.532+.066*j+.115*taper(u,.74)+.184*u);};
     lens(j==0?ink:j==2?bone:blue,line,0,1.,L0*whale*(j==0?.004:.0023),.64,92);
    }
    for(int j=0;j<3;j++){
     V at=P(.378+j*.025,.072+.002*j);
     ellipse(at,whale*L0*(.00867-.00191*j),whale*L0*(.00581-.00105*j),angle-.16,ink);
    }
  }
  pop();
  if(!mode)flipper();
 }
};
