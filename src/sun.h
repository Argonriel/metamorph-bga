 // The sun descends near one bearing. The lens follows the sea, so the disk drifts just once.
 static double mill(double t){
  const Mark<double> p[]={{0.,760},{4.2,816},{9.1,793},{11.8,821},{15.84,872},{17.16,832},{18.4,805}};
  return track(t,p);
 }
 void gleam(){
  double burn=S(16.14,15.68,t);
  if(burn<.001)return;
  for(int j=0;j<42;j++){
   double v=ff((j+.17*sin(.91*t+j*.63))/42.+t*.032);
   double h=3.+632*pow(v,1.72);
   double wave=1.44*t-10.6*v+.43*cos(8.4*v-.64*t);
   double sheen=.5+.5*sin(2.62*t+j*2.19+v*4.1);
   double width=(.69+.48*sheen)*(18+rad*.84+sq(v)*114)*(.75+.27*cos(v*17-t*1.62));
   double cx=xs+(6.+71*sq(v))*sin(v*7.25-t*.76)+(1.+35*v)*sin(j*2.26+t*1.17)
             +v*36*cos(wave)+21*v*sin(2.9*t-12*v);
   double y=line(xs)+h+(5.+19*v)*sin(wave)*v;
   double w=(2.2+v*5.35)*(.49+.73*sheen)*S(1.,.63,v)*S(0.,.046,v)*burn;
   if(w<.09)continue;
   auto p=[&](double u){
    double x=cx+width*u;
    return V{x,y+.34*(line(x)-line(xs))+(1.46+v*3.2)*sin(2.85*u-t*1.6+4*j)};
   };
   // The moving boundary is material, with two solid inks sharing each tapered glint.
   double tide=.5+.5*sin(wave);
   double frac=0;
   double fast=.5+.5*cos(.64*t+wave*.8);
   double bridge=G(t,15.57,.59);
   double lag=cos(2.61*j-.97*t+6*v);
   bool left=j%2==1;
   if(version==1){
    // A. A shallow belt of red that fills and drains at the skyline.
    double edge=.292+.074*sin(t*1.49)+.057*sin(2.56*t-.71);
    frac=S(edge+.098,edge-.096,v)*(.84+.21*lag)+.047*tide;
   }else if(version==2){
    // B. Red from the far rim follows the passing wave and dissolves into pearly crests.
    double front=pow(.5+.5*cos(2.04*t-12.11*v+.47*sin(wave)),2.63);
    frac=.84*S(.415,.075,v)+(.74+.27*lag)*front*S(1.0,.44,v)+.08*lag;
   }else if(version==3){
    // C. A travelling specular break runs sideways along the reflective slivers.
    left=sin(2.1*j)>0;
    frac=.105+.57*S(.75,.03,v)+.282*sin(2.21*t-6.84*v+j*.41)+.102*lag;
   }else{
    // D. Two ripples meet and bounce, leaving dark gaps between them.
    double A=.24+.182*cos(1.19*t+.3),B=.536+.232*sin(1.19*t-.55);
    frac=.21*S(.45,.1,v)+G(v,A,.14)*(.85+.27*lag)+G(v,B,.091)*(.74-.34*lag);
    w*=.86+.22*sin(1.54*t+2*wave+j);
   }
   frac=sat(frac+.28*bridge*S(.84,0.,v));
   C cool=(j%6==1||j%13==2)?cyan:bone;
   double bias=.54+.9*rnd(38+j);
   auto side=[&](double u,int dir){
    double a=(u+1.)*.5;
    V tangent=(p(u+.006)-p(u-.006)).unit();
    return p(u)+tangent.perp()*(dir*w*taper(pow(sat(a),bias),.75));
   };
   auto paint=[&](C col,double lo,double hi){
    if(hi-lo<.003)return;
    band(col,[&](double s){return side(mix(lo,hi,s),1);},[&](double s){return side(mix(lo,hi,s),-1);},int(8+(hi-lo)*16));
   };
   paint(cool,-1.,1.);
   if(left)paint(red,-1.,2*frac-1.);else paint(red,1-2*frac,1.);
   if(j%3==1)lens(cyan,p,1.11,1.51,w*.42);
  }
 }
 // A ridge on a swell breaks the surface for barely two seconds and slips under again.
 void dorsal(){
  double u=S(5.13,9.65,t);
  if(u<=0||u>=1)return;
  double x=mix(29.,1460.,u),rise=74*taper(u,.83);
  double half=273+232*taper(u);
  double bottom=horizon(x);
  double phase=S(5.91,7.,t)*S(9.21,7.67,t);
  auto spine=[&](double a){
    double q=x+half*a;
    double H=rise*taper((a+1)*.5,.92)*(.88+.27*a);
    return V{q,horizon(q)-H};
  };
  auto water=[&](double a){V p=spine(a);return V{p.x,horizon(p.x)+taper(.5+.5*a)*rise*.38};};
  band(blue,[&](double a){return spine(2*a-1);},[&](double a){return water(2*a-1);},140);
  double fin=rise*.77*phase;
  V p=spine(-.31);
  if(fin>.05){
    M(spine(-.55));B(spine(-.38)+V{0,-3*phase},p+V{-fin*.63,-fin*.12},p+V{-fin*1.22,-fin});
    B(p+V{fin*.12,-fin*.91},p+V{fin*.30,-fin*.07},spine(.19));
    L(water(.21));L(water(-.53));fill(blue);
    M(p+V{-1.21*fin,-fin});B(p+V{-.46*fin,-1.02*fin},p+V{.69*fin,-.09*fin},spine(.11));
    B(p+V{.41*fin,-.18*fin},p+V{-.33*fin,-.81*fin},p+V{-1.21*fin,-fin});fill(cyan);
  }
  lens(cyan,spine,-.15,.97,5.9*taper(u),1.4,85);
  lens(bone,[&](double a){return spine(a)+V{0,rise*.15};},.16,.73,2.4*taper(u),.47,61);
  for(int j=0;j<3;j++){
    double q=.19-.052*j;
    ellipse(spine(q)+V{0,.39*rise},rise*(.102-.022*j),rise*(.047-.01*j),-.22,ink);
  }
  for(int j=0;j<4;j++){
    double start=-.94+.54*j;
    lens(j==1?bone:cyan,[&](double a){return water(a)+V{0,4*sin(3*a+3*t+j)};},start-.15,min(.99,start+.45),rise*(j==1?.032:.069),1.26);
  }
 }
