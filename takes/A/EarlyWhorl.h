#pragma once
// First whirl (short-film v04) fitted between the full film's dividing
// cells and final three percussion strikes. Times relative to JOIN.
// Only contour coordinates change. A single mesh, fish and eye are drawn.
namespace EarlyWhorl {
// Thin whorls grow through the second sheet and fold down into a single crest.
// Each folds along its own spiral. Open panes accelerate toward the hub.
V whirlCentre(double t){
 static const Mark<V> locus[]={
   {9.0,{902,461}},{9.81,{831,498}},{10.09,{776,466}},{10.57,{659,416}},
   {11.14,{938,398}},{11.45,{1033,509}},{11.96,{727,555}},{12.36,{518,461}},
   {12.62,{616,384}},{12.91,{934,399}},{13.17,{1156,483}},{13.67,{1202,437}}};
 return track(t,locus);
}
struct Whorl {
 double t,wheel,curl,glide,bloom,close,active,beat;
 V pivot;
 Whorl(double T):t(T){
   beat=impact(t,.192,.075);
   glide=S(10.01,11.4,t);
   bloom=S(9.28,10.92,t);
   close=S(11.85,12.92,t);
   active=S(8.91,10.41,t)*S(13.74,12.368,t);
   wheel=-1.84*(t-10.92)-.59*S(10.013,10.58,t)-.68*S(11.327,11.95,t)-.95*S(12.10,12.65,t)+.56*close;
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
    double launch=S(12.17+.088*sin(j*3.1),13.56+.15*sin(j*8.1),t);
    double low=28+27*rnd(k+4)+58*(1-bloom)+34*sin(3.44*t+j)+100*rnd(k)*(.9+.44*cos(2*t+j))+68*launch;
    double high=(891+853*rnd(k+7)+174*cos(t*3.27+2.18*j))*(1.-.79*launch);
    double angle=a+.27*sin(2.41*t+1.22*j)+.098*cos(3.72*t+j);
    bool hero=(j==1||j==5||j==4);
    double startTime=8.97+rnd(k)*1.17;
    double amp=S(startTime,startTime+.74,t)*S(13.518+.149*cos(3.21*j),12.36+.27*sin(j),t);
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
    double power=S(9.84,10.92,t);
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
     double radius=(.277+.093*sin(2.84*t+idx))*(1.-.6*pull);
     double thickness=.94+.039*pull+.018*cos(2.17*t+2.12*idx);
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
 double alpha=mix(.437+.09*sin(3.2*t-1.17),S(11.79,9.72,t)*(.55+.14*sin(3.2*t-1.17)),S(8.91,9.91,t));
 if(alpha<.001)return;
 static const Net rear;
 save();layer();
 rear.paint(t,p);
 composite(alpha);pop();
}
// The contact point moves off-centre. Two rounded lobes have one common
// contour until the cross-section at their waist shrinks to zero.
// split = 0, 1, 2 correspond to one cell, pinch-off and two separated cells.
template<class Map> void divideCell(Map surface,double split,double bias,double rim=0.,int samples=86,C col=ink){
 double f=clamp(split,0.,2.);
 if(f<1.)f=1.-pow(1.-f,1.78);
 double blur=.055*sq(1.-f*.49)+.0004;
 double z0=sqrt(blur),z1=sqrt(1.+blur);
 double center=.5*(z1+z0)*min(f,1.)+.068*max(0.,f-1.);
 double edge=max(0.,sqrt(max(0.,sq(max(0.,2*center-z1))-blur)));
 for(int j=0;j<(edge>.000001?2:1);j++){
  double a=j?edge:-1.,b=j?1.:(edge>.000001?-edge:1.);
  auto side=[&](double u,double face,double offset=0.){
    double x=mix(a,b,.5-.5*cos(pi*u));
    double y=sqrt(max(0.,1.-sq((sqrt(x*x+blur)-center)/(z1-center))));
    double s=x+bias*(1.-x*x);
    return surface(s,(face+offset)*y*(1.-bias*.94*x));
  };
  if(rim>.0001){
    auto back=[&](double u,double s){
       double v=.015+.90*u;
       return side(v,1.,rim*s*sin(pi*u));
    };
    band(blue,[&](double u){return back(u,-.12);},[&](double u){return back(u,1.);},55);
  }
  band(col,[&](double u){return side(u,-1);},[&](double u){return side(u,1);},samples);
 }
}
// The contact point moves off-centre. Two rounded lobes have one common
// contour until the cross-section at their waist shrinks to zero.
// split = 0, 1, 2 correspond to one cell, pinch-off and two separated cells.
template<class Map> void enteringCell(Map surface,double split,double bias,double rim=0.,int samples=86,C col=ink,double ease=0.){
 double f=clamp(split,0.,2.);
 if(f<1.)f=1.-pow(1.-f,mix(1.69,1.78,ease));else f=1.+pow(f-1.,mix(1.27,1.,ease));
 double blur=.055*sq(1.-f*.49)+.0004;
 double z0=sqrt(blur),z1=sqrt(1.+blur);
 double center=.5*(z1+z0)*min(f,1.)+mix(.078,.068,ease)*max(0.,f-1.);
 double edge=max(0.,sqrt(max(0.,sq(max(0.,2*center-z1))-blur)));
 for(int j=0;j<(edge>.000001?2:1);j++){
  double a=j?edge:-1.,b=j?1.:(edge>.000001?-edge:1.);
  auto side=[&](double u,double face,double offset=0.){
    double x=mix(a,b,.5-.5*cos(pi*u));
    double y=sqrt(max(0.,1.-sq((sqrt(x*x+blur)-center)/(z1-center))));
    double s=x+bias*(1.-x*x);
    return surface(s,(face+offset)*y*(1.-bias*.94*x));
  };
  // Each daughter takes a separate highlight when the new wall thickens.
  if(rim>.0001&&edge>.0001){
    carve(false);
    double face=j?1.:-1.;
    auto lip=[&](double u,double s){
       double v=(j?.018:.119)+.824*u;
       return side(v,face,face*rim*s*taper(pow(u,j?.76:1.38),.97));
    };
    band(blue,[&](double u){return lip(u,-.07);},[&](double u){return lip(u,1.);},79);
    if(samples>120)band(bone,[&](double u){return lip(.207+.641*u,.63+.204*taper(u));},[&](double u){return lip(.207+.641*u,.63-.204*taper(u));},57);
    carve(true);
  }
  band(col,[&](double u){return side(u,-1);},[&](double u){return side(u,1);},samples);
 }
}
struct Foam {
 double t,on,charge,blast,diving,spin,open,branch;
 vector<Bubble> b;
 vector<vector<V>> planes;
 V pivot={820,472};
 // Paired cells and fine apertures are carried to their v04 coordinates.
 const ::Foam& entry;
 double ease;
 Foam(double T,const ::Foam& parent):t(T),entry(parent),ease(S(8.94,10.02,t)){
   on=impact(t,.17,.064);
   charge=S(3.25,6.06,t);
   blast=S(6.15,6.56,t);
   diving=S(9.43,10.82,t);
   open=S(2.1,3.56,t);
   branch=2*S(7.235,8.145,t);
   spin=.82*sin(1.98*t-.05)+.16*sin(6.25*t)+.55*S(4.8,5.81,t)-.55*blast;
   for(int i=0;i<int(size(sites));i++){
    auto a=sites[i];double j=1.52*t+4*i;
    double s=i==0?16:13+.111*a.r;
    a.p=a.p+V{cos(j)+.42*sin(1.63*j+2*i),sin(j*.82)-.3*cos(2.65*j)}*s;
    a.r*=1.+(.12+.11*on)*sin(2.3*t+i*8.92)*(i==0?.47:1.);
    if(i==0)a.r*=.86+.26*G(t,6.72,.4)+.117*G(t,7.64,.32)+.18*diving;
    if(i==2||i==1)a.r*=1+.2*G(t,8.83,.38);
    b.push_back(a);
   }
   for(int i=0;i<30;i++){
     double a=tau*(i+.32*sin(i*3.17))/30.;
     V pt=unit(a)*(1260+153*rnd(74+i)+35*sin(t*2.3+5*i));
     b.push_back({pivot+V{pt.x,pt.y*.882},107.+122*rnd(i+45)});
   }
   if(ease<1.)for(int i=0;i<int(b.size());i++) {b[i].p=mix(entry.b[i].p,b[i].p,ease); b[i].r=mix(entry.b[i].r,b[i].r,ease); }
   for(int i=0;i<(int)b.size();i++){
    vector<V> edges;
    for(int j=0;j<(int)b.size();j++)if(i!=j){
       V d=b[j].p-b[i].p;
       double d2=d.sq(),height=clamp(.5*(d2+sq(b[i].r)-sq(b[j].r))/d2,.045,.955);
       edges.push_back(d/(d2*height));
    }
    planes.push_back(edges);
   }
 }
 double R(int i,V n)const{
   double q=0;
   for(V ed:planes[i]){double d=max(0.,dot(ed,n)); double s=d*d;q+=s*s;}
   double r=1.073/sqrt(sqrt(q+1.e-22));return ease>=1.?r:mix(min(i>=int(size(sites))?480.:770.,r),r,ease);
 }
 V oldFlow(V p)const{
    double a=t*3.2, x=p.x, y=p.y;
    double xx=x+57*sin(.006*y-a*.78)+17*sin(.009*x+.009*y-a)+18*sin(x*.004+t*4.8);
    double yy=y+52*sin(.006*x-a*.68)+14*cos(.008*x-.01*y-a)+29*cos(y*.005+t*3.4);
    V q=V{xx,yy}-pivot;
    double norm=q.sq()/1000000.;
    double twist=(1-blast)*(.51*sin(t*2.62)+.33)*min(1.43,norm)+.21*cos(2.48*t+.43*norm)*blast;
    return q.rot(twist)*(1.+(.16-.27*min(1.38,norm))*(1.-blast));
 }
 double oldPhase(int i)const{
    if(!i)return branch;
    if(i==1)return 2*S(8.421,9.356,t);
    if(i==2)return 2*S(5.25,5.94,t);
    if(i==6)return 2*S(7.007,7.78,t);
    if(i==3)return 2*S(8.818,9.517,t);
    if(i==4)return 2*S(6.125,6.847,t);
    return 0.;
 }
 double oldStrength(int i)const{
   double r=i<size(sites)?sites[i].r:183;
   double a=4.3*t+3.09*i;
   double size=(i==0?1.015:r>139?.971:.892)+(.018+.014*on)*sin(a);
   double birth=r>125?2.01+.405*rnd(i+44):2.26+1.94*rnd(i*8+74);
   if(!i)birth=2.04;
   size*=S(birth,birth+.38+.47*rnd(i*3),t);
   size*=.902+.044*charge+.054*blast;
   if(r<100)size*=.71+.29*sm(.5+.72*sin(a*.87))-.14*on*sq(cos(a*.7));
   return size;
 }
 // Directional support of the original soft-edged cells. A shared map for
 // the outside lip and daughter lobes keeps the aperture inside its wall.
 V oldUv(int i,V v,double f)const{
    double len=v.len();
    if(len<1e-7)return oldFlow(b[i].p);
    V d=v/len;
    double R0=R(i,d);
    double a=atan2(d.y,d.x);
    double w=f*(1.+.013*sin(3*a+i+4*t)+.019*sin(a*2-i-2.02*t));
    // Ease the central coordinates toward a Euclidean disk.
    double rad=mix(min(b[i].r*.86,R0),R0,S(.12,.88,len));
    return oldFlow(b[i].p+v*(rad*w));
 }
 double oldTilt(int i)const{return !i?-.26+.34*sin(2.68*t-1.)+.37*diving+.56*S(7.54,8.51,t)-.52*S(8.74,9.61,t):1.92*i+.47*cos(1.86*t+2.2*i);}
 V flow(V p)const{return ease>=1.?oldFlow(p):mix(entry.flow(p),oldFlow(p),ease);}
 double phase(int i)const{
   if(ease>=1.)return oldPhase(i);
   double a=i==0?S(9.02,9.54,t):ease;
   if(i==2||i==6)a=S(9.51,10.02,t);
   return mix(entry.phase(i),oldPhase(i),a);
 }
 double tilt(int i)const{
   double a=oldTilt(i);if(ease>=1.)return a;
   double p=entry.tilt(i);
   return mix(p,a,ease);
 }
 double strength(int i)const{return ease>=1.?oldStrength(i):mix(entry.strength(i),oldStrength(i),ease);}
 V uv(int i,V v,double f)const{return ease>=1.?oldUv(i,v,f):mix(entry.uv(i,v,f),oldUv(i,v,f),ease);}
 V focus()const{
    double h=S(7.04,7.89,t);
    V q=mix(V{.18*cos(t*3.68),.23*sin(t*3.23)},V{.52+.056*cos(t*4.3),.142*sin(t*3.9)},h);
    return uv(0,mix(entry.bead().rot(-entry.tilt(0)),q,ease).rot(tilt(0)),strength(0));
 }
 // The narrow strip around each major opening is populated in membrane
 // space. Distances along the local rays limit the size of each pore.
 void fringe(){
   double fade=S(3.11,5.64,t);
   if(fade<.0003)return;
   carve(true);
   struct Spot{V p;double w;};
   vector<Spot> used;
   vector<double> sizes;
   for(int i=0;i<b.size();i++)sizes.push_back(strength(i));
   for(int i=0;i<16;i++){
     auto main=b[i];int n=(i==0?36:(i<6?24:10));
     for(int j=0;j<n;j++){
       int k=i*772+j*19;
       double a=tau*(j+.54*rnd(k+47))/n+.13*cos(.79*t+3.79*i)+.39*i;
       if(sin(3*tau*j/n+2.03*i)+.4*cos(7*tau*j/n-i)<-.43&&rnd(k+12)<.66)continue;
       V e=unit(a);
       double edge=R(i,e)*sizes[i];
       double w=(.7+.4*sin(3.71*t+2.*k))*(12+26*rnd(k+12));
       V p=main.p+e*(edge+18+58*rnd(k+5)+14*cos(3.81*t+k));
       for(int m=0;m<b.size();m++){
          V d=p-b[m].p;
          if(d.sq()>sq(b[m].r*2.+170))continue;
          w=min(w,.86*(d.len()-R(m,d.unit())*sizes[m]*1.015)-6.);
          if(w<1.75)break;
       }
       for(const auto &v:used) if((v.p-p).sq()<9000.) w=min(w,(v.p-p).len()-v.w-8.);
       if(w<1.75)continue;
       used.push_back({p,w});
       w*=fade*(.79+.19*rnd(k+7))*(1.-.55*S(7.21,8.02,t)*int(!i));
       loop(ink,[&](double u){return flow(p+e*(w*.91*cos(u))+e.perp()*(w*1.15*sin(u)*(1+.19*cos(u))));},25);
     }
   }
   carve(false);
 }
 // Fine ribs and pinholes fill only the wider junctions. All the
 // coordinates stay attached to the same moving cell.
 void unite(::Foam::Link c,double m)const{
    int i=c.a,j=c.b;
    V a=b[i].p, z=b[j].p, dir=(z-a).unit(), n=dir.perp();
    double wi=strength(i),wj=strength(j);
    V meet=(a+entry.offset(i,dir,wi)+z+entry.offset(j,dir*-1.,wj))*.5;
    double l=(a-meet).len()+R(i,dir*-1.)*wi,r=(z-meet).len()+R(j,dir)*wj;
    double hi=.5*(R(i,n)+R(i,n*-1.))*wi,hj=.5*(R(j,n)+R(j,n*-1.))*wj;
    double phi=2.-2.*m;
    double f=1.+pow(max(0.,phi-1),1.27);
    double blur=.055*sq(1.-f*.49)+.0004;
    double e=sqrt(max(0.,sq(sqrt(blur)+.156*(f-1.))-blur));
    double two=S(1.004,2.,phi),one=S(1.,.01,phi);
    auto map=[&](double x,double y){
      bool right=x>0;
      double bnd=right?r:l;
      double span=mix(hi,hj,sm(.5+.67*x));
      double bow=one*(1.-x*x)*.109*(hi+hj)*sin(4.39*t+i);
      V pt=meet+dir*(x*bnd*(1.-.07*one))+n*(bow+y*span*(.849+.034*one));
      if(two>0.){
        int id=right?j:i;
        double u=clamp((abs(x)-e)*2./(1.-e)-1.,-1.,1.);
        double v=copysign(sqrt(max(0.,1.-u*u)),y);
        V orig=uv(id,dir*(right?u:-u)+n*v,right?wj:wi);
        return mix(flow(pt),orig,two);
      }
      return flow(pt);
    };
    carve(true);::divideCell(map,phi,0.,0.,119,ink);carve(false);
 }
 void pierce(){
   int n=b.size();
   vector<bool> paired(n);
   auto join=[&](::Foam::Link link){return entry.together(link)*S(9.55,8.94,t);};
   for(auto link:entry.links)if(join(link)>1e-7)paired[link.a]=paired[link.b]=true;
   for(int i=n-1;i>=0;i--){
     if(paired[i])continue;
     double w=strength(i),r=i<size(sites)?sites[i].r:183;if(w<.002)continue;
     double phi=phase(i),spin=tilt(i);
     int samples=i==0?360:r>140?170:80;
     if((r>=115||i%5==0)&&i<size(sites)) {
       for(int k=0;k<(i==0?3:1)&&phi<.73;k++){
         double mid=2.72*i+.93*t+k*2.1+.27*sin(t*3+2*i);
         double len=(i==0?.61:.92)+.24*cos(t*2+i+k);
         auto ray=[&](double u,double off){double a=mid+(2*u-1)*len;return uv(i,unit(a),w*(.981+off*taper(u,1.52)));};
         double touch=1.;
         for(auto c:entry.links)if(c.a==i||c.b==i)touch*=S(c.join-c.ease,c.join-c.ease-.137,t)+S(c.part+c.ease,c.part+c.ease+.137,t);
         touch=mix(touch,1.,ease);
         double h=touch*(.144+.04*sin(t*3.3+2*i))*(1.-S(.05,.72,phi));
         band(blue,[&](double u){return ray(u,h);},[&](double u){return ray(u,0);},66);
         if((i==0&&k==1)||i==1||i==2||i==7)band(bone,[&](double u){return ray(.42+.58*u,h-.014);},[&](double u){return ray(.42+.58*u,h-.014-.052*touch*sin(pi*u)*(1.-S(.05,.72,phi)));},48);
       }
     }
     carve(true);
     if(phi<=.0001)loop(ink,[&](double a){return uv(i,unit(a),w);},samples);
     else {auto edge=[&](double x,double y){
       double z=S(0,1.,phi);
       double ang=mix(i?.296:.174,.32,ease)*z*sin(1.98*t+3*i);
       V q=V{x,y*(1.-z*mix(.182+.051*sin(3.65*t+i)+.093*x,.22+.104*sin(3.65*t+i)+.107*x,ease))}.rot(ang*x);
       return uv(i,q.rot(spin),w);
     };
       if(ease<1.)enteringCell(edge,phi,0.,(i?.101:.139)*S(1.,1.71,phi)*(1.-ease),samples/2,ink,ease);
       else divideCell(edge,phi,0.,0.,samples/2,ink);
     }
     carve(false);
   }
   for(auto link:entry.links)if(join(link)>1e-7)unite(link,join(link));
   fringe();

   // A handful of tiny air pockets travel up the new septum. When the wall
   // dissolves they retreat, leaving the large aperture completely open.
   double m=S(1.04,1.85,entry.branch)*S(9.53,8.91,t);
   if(m>0){
     carve(true);
     for(int j=0;j<7;j++){
        double h=(j-3)*.193+.055*sin(4.5*t+.69*j);
        V q={.044*sin(4.83*t+j*.81),h};
        double w=m*(.016+.045*sq(sin(1.62*j+1.94*t)))*(.84+.19*cos(4.12*t+2.*j));
        loop(ink,[&](double u){return uv(0,(q+V{w*.82*cos(u),w*sin(u)}).rot(tilt(0)),strength(0));},34);
     }
     carve(false);
   }

 }
};
// A water sphere is seen increasingly close up. Its front film stays connected.
struct View {
 double t,hit,burst,angle,sx,sy,z;
 V home,origin,eye;
 View(double T,Orbit &o,const Foam &f):t(T) {
   double h=f.on;
   hit=h;
   burst=S(6.18,6.59,t);
   const Mark<double> radius[]={{6.17,.257},{6.31,.36},{6.49,1.19},{6.76,.92},{7.17,.821},{7.68,1.14},{8.03,1.077},{8.49,.882},{8.895,1.095},{9.23,.84},{9.58,1.044},{9.938,1.502},{10.12,2.31},{10.54,6.7},{10.99,17.6},{11.16,21.}};
   double big=track(t,radius);
   double w=.9+.1*S(2.48,3.65,t);
   double ball=o.radius/1000.*w*(.94+.10*sin(3.31*t)+.092*G(t,4.12,.53));
   z=mix(ball,big,S(6.12,6.32,t));
   double close=S(5.84,6.57,t);
   double reach=S(9.22,10.94,t);
   double tilt=-.23+.36*sin(2.41*t-.43)+.07*cos(t*4.64)-.193*G(t,7.675,.38)+.34*G(t,8.67,.49)-.97*reach;
   angle=mix(o.roll+f.spin+.44*S(2.45,4.14,t),tilt,close);
   sx=z*mix(sqrt(o.sx),1.+.14*sin(3.41*t)+.16*G(t,7.65,.31),close);
   sy=z*mix(o.sy,1.-.128*sin(3.41*t)-.1*G(t,7.65,.31),close);
   V motion={839+153*sin(2.59*t-.02)+77*cos(t*3.79),437+91*sin(3.49*t)+45*cos(t*5.1)};
   motion=mix(motion,V{784+43*sin(3.7*t),445+42*cos(t*4.15)},reach);
   V q=f.focus();
   V follow=motion-V{q.x*sx,q.y*sy}.rot(angle);
   origin=mix(o.cen,follow,close);
   home=mix(o.kernel(),map(q),S(2.3,3.39,t));
   if(f.ease<1.){
     ::View previous(t,o,f.entry);
     double w=f.ease;
     angle=mix(previous.angle,angle,w);sx=mix(previous.sx,sx,w);sy=mix(previous.sy,sy,w);
     V aim=mix(previous.eye,home,w);
     origin=aim-V{q.x*sx,q.y*sy}.rot(angle);
     home=aim;
   }
   eye=home;
 }
 V map(V p)const{return origin+V{p.x*sx,p.y*sy}.rot(angle);}
 void apply()const{tr(origin);turn(angle);scale(sx,sy);}
};
V shellPt(double t,double a,double d=0.){
   double b=S(5.945,6.43,t)*S(6.85,6.49,t);
   double r=1035+1400*S(6.41,6.95,t)+45*sin(3*a+3.09*t)+36*sin(5*a-3.64*t)+21*cos(7*a+4.15*t);
   r+=b*(270*pow(.5+.5*sin(12*a+.79*cos(a*4+8*t)),5)+113*sin(4*a+1.35*t));
   return unit(a)*(r+d);
}
void frontSkin(double t,Foam &f,const View& v){
 if(t<=2.48||v.z<.003||t>=11.16)return;
 save();v.apply();
 layer();
 if(t<3.67){
   double spread=2280*S(2.46,3.67,t);
   auto edge=[&](double u,double h){
    double x=2450*u-1225;
    return V{x,57*sin(t*3.+x*.0065)+107*cos(t*3.3-x*.004)+h*spread*(.81+.22*sin(t*4.8+x*.005+h))}.rot(-f.spin);
   };
   M(edge(0,-1));for(int i=1;i<=140;i++)L(edge(i/140.,-1));
   for(int i=140;i>=0;i--)L(edge(i/140.,1));clip();
 }
 orbitPath([&](double a){return shellPt(t,a);},420);clip();
 clear(cyan);
 f.pierce();
 composite();
 pop();
}
// One continuous silhouette. Tangent angles are integrated at equal arc
// lengths. A turn begins at the head and travels down the flexible spine.
struct Swimmer {
 static const int N=256;
 V spine[N+1],normal[N+1],eye;
 double t,phase,scale,swish,age,stretch,grow,bank,force,launch,lean,fan;
 Swimmer(double T):t(T) {
   const Mark<V> path[]={
    {12.22,{550,525}},{12.62,{616,384}},{12.91,{934,399}},{13.17,{1156,483}},
    {13.48,{1114,378}},{13.84,{1241,308}},{14.18,{1328,367}},{14.56,{1212,489}},
    {14.94,{1018,590}},{15.38,{982,454}},{15.81,{1102,319}},{16.125,{1283,320}},
    {16.57,{1322,554}},{16.927,{1159,602}},{17.26,{1074,458}},{17.72,{926,412}},
    {18.03,{1006,357}},{18.201,{1107,315}},{18.35,{1510,200}},{18.47,{2409,117}},{18.65,{3851,-24}}};
   const Mark<double> turn[]={
    {12.22,-2.23},{12.57,-.77},{12.82,.027},{13.12,.20},{13.56,-.251},
    {13.863,-.223},{14.43,.245},{14.855,.069},{15.43,-.314},{15.9,-.118},
    {16.29,.341},{16.74,.20},{17.218,-.295},{17.69,.011},{18.168,-.322},{18.46,-.121}};
   const Mark<double> size[]={
    {12.063,.188},{12.37,.34},{12.66,.569},{12.936,.854},{13.397,.787},{13.77,.991},{14.14,1.023},
    {14.69,.79},{15.385,.609},{15.89,.78},{16.17,1.14},{16.64,1.007},{17.316,.777},
    {17.827,.692},{18.206,.927},{18.482,1.081}};
   age=S(11.984,12.86,t);
   grow=S(12.313,13.217,t);
   launch=S(18.22,18.481,t);
   stretch=S(12.096,12.958,t);
   eye=mix(whirlCentre(t),track(t,path),S(12.43,12.983,t));
   eye.y-=88.*G(t,13.628,.198);
   phase=7.85*(t-12.65)+.27*sin(5*t)+1.04*S(13.62,13.98,t)+.96*S(14.695,15.31,t)+.81*S(15.93,16.41,t)+.98*S(17.17,17.6,t)+.86*S(18.0,18.29,t);
   scale=track(t,size);
   swish=.85+.25*sin(phase*.72+.52);
   bank=1.-.36*G(t,13.72,.166)-.42*G(t,15.16,.261)-.24*G(t,16.73,.23)-.35*G(t,17.68,.22)-.487*launch;
   lean=track(t,turn);
   force=.95+.193*G(t,13.71,.327)+.275*G(t,15.12,.37)+.243*G(t,17.245,.266)+.42*G(t,18.107,.21);
   fan=(.774+.226*sin(phase-1.46))*(.87+.13*cos(phase*.6))*grow;
   V p=eye+unit(lean)*(138*scale*age)+unit(lean).perp()*(28*scale*age*bank);
   double length=scale*age*(977+158*grow+375*launch);
   for(int i=0;i<=N;i++){
     double u=i*1./N;
     double bend=(.017+.282*u+.18*u*u+.395*S(.39,.868,u))*sin(7.369*u-phase-.144);
     double kick=-.257*G(t,13.54+.48*u,.218)+.282*G(t,13.884+.44*u,.23)+.549*G(t,14.845+.52*u,.341)
        -.347*G(t,15.723+.39*u,.34)-.43*G(t,16.128+.5*u,.292)+.659*G(t,17.039+.49*u,.3)+.328*G(t,18.03+.4*u,.223);
     double a=lean+(bend*force+kick*S(.084,.562,u))*(1.-.848*launch)*stretch+3.89*u*(1.-stretch);
     V d=unit(a);
     if(i)p=p-d*(length/N);
     spine[i]=p;
     // Fan tips shear with the displaced water rather than folding over.
     normal[i]=unit(lean+(a-lean)*(1.-.617*S(.532,.903,u)*stretch)).perp();
   }
   // Unbend along the common tangent of the two swims. The last strong
   // downstroke feeds into the delayed departure and its original wake.
   if(t>16.11) {
     double w=S(16.11,16.981,t);
     ::Swimmer later(t);
     eye=mix(eye,later.eye,w);scale=mix(scale,later.scale,w);
     for(int i=0;i<=N;i++){
       spine[i]=mix(spine[i],later.spine[i],w);
       normal[i]=mix(normal[i],later.normal[i],w);
     }
   }
 }
 V pick(const V *a,double x) const {
    double p=sat(x)*N;int j=min(N-1,(int)p);
    return mix(a[j],a[j+1],p-j);
 }
 V at(double u,double y)const{
    double x=sat(u/.701);
    double w=pow(max(0.,sin(pi*pow(x,.81))),.881);
    w*=1.-.48*G(x,.842,.222)-.29*S(.845,1.,x);
    double h=136.*w*(1.+.067*sin(8*x-phase*.61))*(1.-.071*y);
    double v=sat((u-.628)/.372);
    double fin=pow(v,1.65)*(1.+.065*sin(7.*v+1.8));
    double frill=(1.+.069*sin(8.6*v+phase*.73))*(.932+.085*cos(phase*.72));
    double lobes=fin*frill*(89.+112*fan);
    h+=32.*G(u,.673,.142)*grow+lobes*grow;
    h+=19.*taper(u,.6)*(1.-grow);
    double axis=-8.*w*(1.-x)+fin*27.*sin(phase*.83+1.27);
    double d=(h*bank*mix(.285,1.,grow)*y+axis)*scale*age;
    double back=(.075+.008*cos(phase*.7))*pow(v,1.66)*(.966-.905*y*y+.147*y)*grow;
    double z=sat(u-back);
    return pick(spine,z)+pick(normal,z)*d;
 }
 void paint() const{
   if(age<.015)return;
   // Main pigment occupies the closed contour from nose to tail.
   auto shape=[&](){
     M(at(0,0));
     for(int i=1;i<=N;i++)L(at(i*1./N,-1));
     for(int i=1;i<=66;i++)L(at(1.,-1.+2.*i/66));
     for(int i=N-1;i>=0;i--)L(at(i*1./N,1));
     closep();
   };
   auto accent=[&](C c,double a,double b,double from,double to,double width,double curve,double bias=.84){
     auto p=[&](double u,double s){
       double y=mix(from,to,u)+curve*sin(pi*u)+s*width*taper(pow(u,bias),.88);
       return at(mix(a,b,u),y);
     };
     band(c,[&](double u){return p(u,1);},[&](double u){return p(u,-1);},142);
   };
   auto slit=[&](C c,double a,double b,double from,double to,double height,double arc,double skew=.83){
     auto p=[&](double u,double s){
       double v=.5-.5*cos(u*pi);
       double y=mix(from,to,v)+arc*sin(v*pi)+s*height*pow(sin(u*pi),skew)*(.77+.45*v);
       return at(mix(a,b,v),y);
     };
     band(c,[&](double u){return p(u,1);},[&](double u){return p(u,-1);},64);
   };
   shape();fill(cyan);
   save();shape();clip();
   double u=.5+.5*cos(phase*.69);
   accent(blue,-.014,.998,.81,.24,.426,.15+.12*u,1.21);
   accent(blue,.029,.62,.95,.11,.245,-.28+.18*u);
   accent(bone,.162+.026*u,.665,.754,-.28,.086,-.21+.14*u);
   accent(bone,.015,.33,-.47,-.967,.069,-.152+.075*cos(phase*.82));
   accent(cyan,.42,1.,.301,-.71,.221,-.045);
   accent(blue,.491,.993,-.05,-.82,.146,.03);
   accent(bone,.607,.91,-.204,-.73,.066,-.052);
   accent(ink,.723,.973,.174,.654,.116,.034);
   accent(cyan,.74,1.,.14,.34,.091,.056);
   accent(bone,.772,.984,.74,.827,.037,-.053);
   // Openings stay local to the dorsal bank and trailing fin. A broad
   // unbroken strip through the trunk remains visible throughout the turn.
   double m=S(12.69,13.61,t)*(.816+.149*cos(phase*.54))*(1.-launch);
   double x=.362+.035*sin(phase*.36);
   if(m>.003){
     slit(blue,x-.162*m,x+.162*m,-.16,-.438,.33*m,-.04,1.28);
     slit(ink,x-.146*m,x+.117*m,-.18,-.384,.272*m,-.042,1.22);
     slit(ink,x+.145*m,x+.242*m,-.451,-.623,.15*m,.018);
     slit(blue,x+.018*m,x+.164*m,-.684,-.752,.09*m,-.041);
     for(int j=0;j<5;j++){
        double s=.59+.052*cos(j+.518*phase);
        double d=(.0103-.00157*j)*m;
        double a=x-(.136-.021*j)*m;
        slit(j==2?blue:ink,a-d,a+d,-s,-s-.037,d*8.1,0.);
     }
     slit(ink,.716,.904,-.07,-.64,.145*m,-.087);
     slit(ink,.817,.931,-.701,-.816,.082*m,-.033);
     slit(blue,.847,.958,-.109,-.301,.081*m,.04);
   }
   pop();
 }
 // An alternative dark silhouette enclosed in a single unbroken wave.
 void cutout()const{
   if(age<.015)return;
   double bloom=S(12.373,13.325,t);
   auto membrane=[&](double u,double y){
     double flare=(.875+.125*sin(phase*.763))*(.55+.45*cos(phase*.711+4.7*u));
     
     double outer=1.+bloom*(.20+.45*G(u,.55,.173)+.265*G(u,.35,.15)*flare+.04*sin(19.2*u+phase));
     return at(u,y*.84)+pick(normal,u)*((outer-.84)*y*bank*scale*age*(104*taper(u/.747)+46*G(u,.691,.136)));
   };
   auto section=[&](C c,double a,double b,double y,double z,double w,double slope,double exp){
     auto side=[&](double u,double s){
       double v=.5-.5*cos(pi*u);
       return membrane(mix(a,b,v),mix(y,z,v)+slope*sin(v*pi)+s*w*pow(sin(pi*v),exp));
     };
     band(c,[&](double u){return side(u,1);},[&](double u){return side(u,-1);},169);
   };
   auto outline=[&](){
      M(membrane(0,0));
      for(int i=1;i<=N;i++)L(membrane(i*1./N,-1));
      for(int i=1;i<=60;i++)L(membrane(1.,-1.+2.*i/60));
      for(int i=N-1;i>=0;i--)L(membrane(i*1./N,1));
      closep();
   };
   outline();fill(cyan);save();outline();clip();
   section(blue,.019,.859,.87,.34,.327,.03,.7);
   section(blue,.261,.967,-.87,-.33,.204,.28,.91);
   section(blue,.74,.986,.48,.785,.101,.116,.82);
   section(bone,.008,.158,-.34,-.869,.091,-.17,.67);
   section(cyan,.485,.884,.392,.12,.234,.079,.87);
   section(ink,.733,.946,-.24,-.507,.119,-.209,.68);
   section(ink,.734,.965,.076,.569,.177,.053,1.21);
   section(ink,.212,.514,-.721,-.94,.061,-.047,.811);
   section(ink,.113,.193,-.693,-.781,.037,-.04,.66);
   section(bone,.293,.632,.633,.71,.072,.16,.91);
   auto body=[&](double u,double dir){
     double x=.036+.67*u;
     double w=taper(pow(u,.725),.71)*(.677+.059*cos(phase*.362+5*u)-.124*G(u,.715,.142));
     double axis=-.051-.086*G(u,.116,.189)+.041*sin(4.26*u+phase*.43);
     return membrane(x,axis+dir*w);
   };
   band(ink,[&](double u){return body(u,-1);},[&](double u){return body(u,1);},224);
   for(int i=0;i<5;i++){
     double u=.293+.094*i+.025*sin(phase*.316+.47*i);
     V p=body(u,.05),q=body(u-.012,.05);
     pearl(p,q-p,scale*bloom*(10.2-i*1.46)*(.906+.279*sin(phase*.59-.71*i)),2.62,bone);
   }
   pop();
 }
};
void slipstream(double t){
 for(int i=0;i<5;i++){
   double a=(t-(13.235+i*.716+.091*sin(i*8.1)))/.92;if(a<0||a>=1.)continue;
   double side=i%2?1:-1;
   V center={2070-a*2610,450+side*(419+77*sin(a*5+i))};
   auto at=[&](double v){
    return center+V{(v-.5)*1320,side*(121*sin(v*5+3.9*a-1.)+(v-.5)*183*cos(a*pi))};
   };
   double weight=(i%3==0?48.:23.)*sin(pi*a);
   swipe(i%3==0?cyan:blue,at,weight,1.65);
   if(i%3==0)swipe(ink,[&](double v){return at(.52+.43*v)+V{0,weight*.27};},weight*.35,.76);
   for(int k=0;k<3;k++)pearl(at(1.03+.07*k),{1.,side*.22},weight*(.38-.09*k),2.4,k==2?blue:cyan);
 }
}
struct Jets{
 vector<Bead> beads;
 Jets(){
   auto group=[&](double start,int k,int count,bool fast){
    for(int i=0;i<count;i++){
      int s=k*371+i*7;
      double a=start+rnd(s)*(.11+.17*!fast);
      double side=rnd(s+11)<.5?1:-1;
      double u=fast?.945+.055*rnd(s+65):(i%4==1?.028+.48*rnd(s+7):.77+.226*rnd(s+7));
      Swimmer f(heldTime(a));
      Swimmer prev(heldTime(a-.012));
      V p=f.at(u,side);
      V impulse=(p-prev.at(u,side))*(1./.012);
      V forward=f.pick(f.normal,u).perp();
      V dir=(forward+f.pick(f.normal,u)*(side*(.27+.74*rnd(s+8)))).unit();
      V v=dir*((fast?158.:65.)+264*rnd(s+9))+impulse.unit()*min(301.,.21*impulse.len());
      double radius=(fast?1.31:1.)*(3.2+10.81*sq(rnd(s+3)))*f.scale;
      C c=i%9==0?bone:i%3==2?blue:cyan;
      beads.push_back({a,.382+.588*rnd(s+4),radius,(rnd(s+5)-.5)*1.92,131.+311*rnd(s+2),p,v,c,s});
    }
   };
   for(int i=0;i<19;i++) {
      double a=12.73+.293*i,b=13.353+.289*i;
      if(a<16.1)group(a,i+271,6,false);
      if(b>=16.1)group(b,i+271,6,false);
   }
   int k=75;
   for(double b:{12.88,13.674,14.044,14.79,15.51,16.114,16.676,17.231,17.924,18.239})group(b,k++,14,true);
 }
 void paint(double t)const{
   for(const Bead &b:beads){
     double u=(t-b.birth)/b.life;
     if(u<=0||u>=1)continue;
     auto position=[&](double x){
        V p=b.p+b.v.rot(x*b.curve*.461)*(x*(1.15-.351*x)*b.life);
        return p+V{-b.wind*x*x,61.*x*x};
     };
     V p=position(u),d=(p-position(u-.017)).unit();
     double size=b.r*taper(pow(u,.71),.69);
     pearl(p,d,size,1.24+3.16*sq(1.-u),b.c);
     if(b.key%4==1)pearl(p-d*(5.59*size),d,size*.422,1.29,b.c);
   }
 }
};
void streaks(const Swimmer &f){
   // Faint tapered water arcs follow the trunk on the outside of a turn.
   double t=f.t;
   double v=S(12.642,13.282,t)*S(18.547,18.23,t);
   for(int i=0;i<5;i++){
      double s=i%2?1:-1;
      double st=.12+.094*i+.088*sin(f.phase*.47+i*1.64);
      double en=min(1.,st+.42+.181*cos(f.phase*.394+3*i));
      double w=v*pow(.5+.5*sin(.6*f.phase+1.77*i),1.49)*f.scale;
      if(w<.004)continue;
      auto at=[&](double x){
         double u=mix(st,en,x);
         return f.at(u,s)+f.pick(f.normal,u)*(s*(6.+taper(x)*w*(75.+26*sin(i*4+f.phase*.414))+12*x));
      };
      swipe(i==4?blue:i%2?blue:cyan,at,w*(i<2?13.:6.),.75,95);
      for(int j=0;j<3;j++){
          double a=.28+.29*j+.129*sin(f.phase*.42+j);
          pearl(at(a)+f.pick(f.normal,a)*(s*31*w),at(a+.012)-at(a),w*(6.-j),2.68,j==1?bone:cyan);
      }
   }
}

void drawEntry(double t) {
 Orbit o(t);::Foam upstream(t);Foam f(t,upstream);View v(t,o,f);
 EarlyWhorl::backFilm(t,v.eye);
 Whorl spiral(t);spiral.pivot=mix(v.eye,spiral.pivot,S(10.34,11.08,t));spiral.paint();
 v.eye=mix(v.eye,spiral.pivot,S(9.94,10.265,t));
 frontSkin(t,f,v);
 if(t<9.445)ripple(upstream,::View(t,o,upstream));
 if(t>=11.984){
    Swimmer fish(t);
    v.eye=fish.eye;
    static const Jets trails;
    slipstream(t);
    if(t>=16.11)school(t);
    trails.paint(t);streaks(fish);
    if(negative)fish.cutout();else fish.paint();
 }
 seed(v.eye,(10+2*impact(t))*(1.-.23*S(16.33,17.46,t)));
}
}
