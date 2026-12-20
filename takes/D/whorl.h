// Thin whorls grow through the second sheet and fold down into a single crest.
// Each folds along its own spiral. Open panes accelerate toward the hub.
V whirlCentre(double t){
 static const Mark<V> locus[]={
   {9.0,{902,461}},{9.81,{831,498}},{10.09,{776,466}},{10.57,{659,416}},
   {11.14,{938,398}},{11.45,{1033,509}},{11.96,{727,555}},{12.251,{553,419}},
   {12.48,{439,373}},{12.669,{413,519}},{12.855,{548,641}},{13.,{711,662}},
   {13.194,{922,593}},{13.47,{1119,381}},{13.67,{1194,319}},{13.86,{1249,320}}};
 return track(t,locus);
}
// The moving tip of the crescent is also the future eye.
double crescentLean(double t){
 const Mark<double> turn[]={{11.6,2.7},{12.26,2.48},{12.58,1.641},{12.8,.63},{13.,-.082},{13.25,-.769},{13.49,-.811},{13.71,-.281},{13.84,-.194}};
 return track(t,turn);
}
V arcGather(double t, V q, double u, double y);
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
   // Start on a different bearing; the angular speed and the musical
   // accents stay intact. Cyan is on top when the head leaves the hub.
   wheel-=4.698;
   curl=.97+2.3*glide+1.11*G(t,11.89,.52)-1.11*close;
   // The water sorts by color while broken seams stay open between swells.
   // Gradually unwind the hub so that the first bend of the fish feels earned.
   curl-=.421*S(11.23,13.06,t);
   // The eye leaves the pivot at 13 s. Move the gathering point aft
   // as the fish grows, so both banks meet inside the shoulder.
   pivot=whirlCentre(t)-unit(crescentLean(t))*(62*S(13.2,13.62,t));
 }
 V place(double a,double r) const {
    double x=r*.001;
    double p=a+wheel+curl*log(1.+x*2.52)+.113*sin(2.*a+3.*x-2.88*t)+.096*cos(a+6.23*x+3.11*t);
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
    // Index remains attached to the same material throughout the turn.
    // Angles are unwrapped about each ink's own centre so every strip can
    // slide sideways into its neighbours without a discontinuity at 2 pi.
    static const double lanes[]={5.307,.815,.022,3.58,1.681,2.495,4.226,4.733,-.072};
    static const double reach[]={.168,.243,.137,.516,.727,.358,.222,.594,.075};
    int group=hero?0:(j==8||j==2)?2:1;
    double gather=S(10.589+.14*rnd(k+7),12.937+.05*sin(j),t);
    double loose=1.-S(10.788+.31*rnd(k+1),12.874,t);
    double comb=mix(low,(32.+7.*group)*(1.-.98*S(12.482,13.041,t)),gather);
    double tip=mix(high,(1643.-66*group)*(1.-.84*launch),gather)*(1.-.785*S(13.58,14.15,t));

    auto rib=[&](double u,double v){
      double f=u;
      double w=taper(pow(u,.53),.77)*(1.+.20*sin(9*u+2.13*t+j)-.21*cos(15.08*u-4.6*t+j*.24));
      double r=mix(comb,tip,f);
      double fuse=S(10.56+.36*(1.-u)+.112*rnd(k+7),12.88+.097*(1.-u),t);
      double old=angle+.29*sin(2.89*u+4.11*t+j*1.82)+.32*(u-.57)*cos(2.41*t+j);
      double channel=group==0?1.666:group==1?4.416:-.03;
      // A short delay between the narrowing and the collapse lets the
      // fine ends of the outer streams peel away from the fish.
      double drift=mix(lanes[j],channel,.098*fuse+.884*S(.17,1.,close));
      double direct=drift+.178*sin(4.29*u-1.48*t+3.6*group)+.067*cos(2.4*t+u*9.+group)
                  +.12*sin(t*5.1+group*4.93)*u;
      double sweep=taper(pow(u,.392),.441)*(.95+.085*sin(2.9*t+5.4*u+group)+.093*beat);
      double crease=.119*sin(8.5*u-2.75*t+2.11*j)+.056*cos(13.6*u+1.37*t+4.2*j);
      // Fan out before peeling off the crest. Keep every pigment on
      // its own moving strip: cyan to back, blue to belly, ivory between.
      direct-=(group==0?1.064:group==1?-1.985:-.192)*S(12.966,13.778,t);
      direct+=crease*(1.-close)*(group==2?.56:1.);
      double weight=(group==2?.732:.617)+.108*cos(7.91*u+2.7*t+1.78*j);
      if(group==0)weight*=1.-.47*S(13.35,13.817,t);
      double width=mix(h*w,weight*reach[j]*sweep*(1.-.71*close),fuse);
      double a=mix(old,direct+(j==0?-tau:j==8?tau:0.),fuse)+width*v*amp;
      // Draw the wake as a curved envelope. Its ink bands travel in
      // parallel, but their outer ends take longer to follow the eye.
      double pull=S(11.973-.05*u,12.938+.071*u,t);
      if(pull<=0.)return place(a,r);
      double x=r*.001;
      double p=a+wheel+curl*log(1.+x*2.52)+.113*sin(2.*a+3.*x-2.88*t)+.096*cos(a+6.23*x+3.11*t);
      static const double bank[]={48.,58.,11.,325.,158.,285.,202.,112.,-12.};
      static const double spread[]={22.,33.,5.,44.,66.,52.,29.,44.,8.};
      double motion=S(13.207,13.791,t);
      double span=taper(pow(u,.734),1.13)*(1.-.899*motion)*(.952+.076*sin(3.*t+u*6.2+1.6*group)+.046*beat);
      double flutter=1.+.084*cos(10.1*u-4.8*t+2.*j);
      double dy=span*((hero?-1.:1.)*bank[j]*flutter-v*spread[j]*amp);
      double dx=r/(1.+(1.33-1.18*motion)*u);
      double arc=crescentLean(t-.118*u)+3.81*u/(.69+u)*(1.-.937*S(13.154+.086*u,13.729+.037*u,t));
      arc+=.067*sin(7.91*u-4.35*t)+.022*cos(13*u+1.2*t+group);
      double seam=(j==0?-tau:j==8?tau:0.);
      double target=-pi+(group==1?0.:-tau)+seam+arc-atan2(dy,dx);
      double q=mix(p,target,pull);
      V d=unit(q);
      double rad=r*(1.+.129*sin(2*q+3*t)+.038*cos(4*q-4.7*t)+.04*beat);
      V loc=V{d.x*(1.161+.146*sin(4.45*t)),d.y*(.88+.06*cos(2.6*t))}*rad;
      loc.x+=.35*loc.y*cos(2.25*t);
      V q1=pivot+mix(loc.rot(.239*sin(3.2*t))-V{320*close*x,0},d*hypot(dx,dy),pull);
      if(t<13.287)return q1;
      double y=((hero?-1.:1.)*bank[j]*flutter-v*spread[j]*amp);
      return arcGather(t,q1,u,y);
    };
    auto patch=[&](C col,double x,double y,double offset,double w,double l){
       if(loose<.007)return;
       auto side=[&](double u,double s){
         return rib(mix(x,y,u),offset+(s*w*loose)*taper(pow(u,l),.75));};
       band(col,[&](double u){return side(u,1);},[&](double u){return side(u,-1);},109);
    };
    C c=hero?cyan:(j==8||j==2?bone:blue);
    double power=S(9.29,10.675,t);
    c=tint(0x0a378d,c,power);
    band(c,[&](double u){return rib(u,-1);},[&](double u){return rib(u,1);},243);
    if(j==4||j==7){
      // Open a tapered channel inside the broadest crest. It follows the
      // same water as the thin veins, thinning to a hair at the fish.
      double seam=gather*S(.82,.13,close);
      double start=.043+.028*sin(2.73*t+j);
      auto cut=[&](double v,double sign){
        double u=mix(start,.81+.048*cos(2.03*t+3.1*j),v);
        double s=.47+.217*sin(8.73*u+2.54*t+j);
        return rib(u,s+sign*seam*(hero?.118:.103)*taper(pow(v,.728),.875));
      };
      if(seam>.002){
        band(ink,[&](double u){return cut(u,-1);},[&](double u){return cut(u,1);},127);
        swipe(hero?bone:cyan,[&](double v){return cut(.049+.533*v,-.21);},
              (hero?2.68:1.76)*seam,.721,92);
      }
    }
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
          double size=1.-S(10.73+.58*rnd(k+i),12.14+.67*rnd(k+81+i)+.23*(1.-x),t);
          return rib(x+z*s*size, -.163+(.26*z+sign*sin(pi*u)*y*(1.+.15*z))*size+.107*cos(4.4*x+t*4+j));
        };
        // A narrow pointed end and a rounded end give these panes a vein-like taper.
        band(ink,[&](double u){return at(u,1);},[&](double u){return at(u,-1);},46);
      }
    }else{
      patch(j==8||j==2?cyan:ink,.18,.945,-.120,.61,.8);
    }
    if(hero)patch(tint(0x1651c9,blue,power),.03,.89,1.47,.049,1.17);
    if(gather>.01&&(j==1||j==3||j==8)){
      // Only the trailing edge keeps a fine crest.
      swipe(j==3?cyan:bone,[&](double u){return rib(.019+.78*u,-1.14);},(j==1?2.87:1.73)*gather*amp,.95,145);
    }
    for(int m=0;m<9;m++){
      double u=.178+.71*rnd(k+m+33)+.116*cos(3.75*t+4.51*m);
      double off=(m%2?1:-1)*(1.22+.54*rnd(114+m+2*k));
      double r=(.264+.736*loose)*(3+8*sq(rnd(43+m+j*21)))*amp*(.79+.32*sin(3*t+j+8.24*m));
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
     swipe(i%3?blue:cyan,[&](double s){return place(a+.47*sin(3.7*t+5*s+i),mix(v0,v1,s));},active*(1.-.53*S(10.86,12.9,t))*(.92+3.38*rnd(i)),.65,164);
   }
   int order[]={3,6,0,8,7,2,1,5,4};
   for(int j:order)finger(j);
   for(int j=0;j<36;j++){
     double u=(t*1.06+rnd(31*j+36));
     u-=floor(u);
     double a=tau*rnd(448*3+j);
     V p=place(a,u*696);
     V q=place(a,u*696+33);
     pearl(p,p-q,(1+11*sq(rnd(j*8+112)))*active*(1.-.524*S(10.9,12.9,t))*taper(u),1.+u*4,j%6==2?bone:j%3?cyan:blue);
   }
 }
};
