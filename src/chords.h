#include "score.h"
struct Chords{
 double calm, t,c,angle,over,reach,hiss,pull,hard,drift,fat,flick,jump,pluck,baseX,show;
 V core;
 struct Beat{double amp,X,a,life;int i;bool ring;};
 vector<Beat> beat;
 double impulse[705]{};
 Chords(double T):t(T){
  // Gradual change from a passing sheet to a taut thread
  double tempo=T-35.91;
  c=tempo-.79*max(0.,T-56.39);
  const Mark<double> curve[]={{35.91,0},{38.69,-.18},{40.7,.102},{42.59,-.36},{44.39,-.08},{46.19,.23},{47.71,.106},{50.41,-.122},{52.49,.182},{54.57,-.24},{56.46,0.},{57.6,-.08}};
  const Mark<double> ext[]={{35.91,.29},{37.62,.42},{38.69,.63},{40.35,.46},{42.61,.96},{43.944,1.01},{46.19,.39},{47.705,.85},{49.78,.39},{52.49,.91},{54.59,.75},{55.6,.40},{56.4,.11}};
  const Mark<double> focal[]={{35.9,802},{37.69,732},{39.86,925},{42.59,751},{43.62,696},{45.37,818},{47.71,981},{49.14,930},{50.43,779},{52.45,705},{54.44,824},{55.31,901},{56.4,802},{57.58,801}};
  const Mark<double> Y[]={{35.9,416},{38.69,500},{40.43,398},{42.59,498},{44.42,527},{46.19,368},{47.71,479},{49.32,460},{51.61,349},{52.49,424},{54.59,506},{56.396,448},{57.59,448}};
  angle=track(t,curve)+.16*openHarp()*sin(1.83*(t-42.89));over=track(t,ext);
  calm=S(.47,.929,over);
  baseX=track(t,focal);core={baseX,track(t,Y)};
  reach=S(35.9,38.56,t);
  hiss=S(54.37,56.36,t);
  pull=S(54.81,56.46,t);
  hard=S(56.33,56.432,t);
  drift=S(35.93,37.39,t);
  show=1-S(55.65,56.406,t);
  flick=jump=pluck=0;
  int id=0;
  for(auto k:notes){
    ++id;
    double a=t-k.at;
    if(a<-.246||a>3.31)continue;
    double amp=abs(k.energy),life=.96+1.15*amp;
    double X=k.x+65*a*sin(1.82*id+.091*c);
    beat.push_back({amp,X,a,life,id,k.energy>0});
    flick+=amp*G(a,.025,a<.025?.041:.125);
    jump+=amp*G(a,.012,a<.012?.066:.169)*(id%2?1.:-1.);
    pluck+=amp*G(a,.068,a<.068?.09:.303);
    // A pair of fronts travel away from each attack on the string
    if(a<-.016 || a>1.49)continue;
    for(int i=0;i<=700;i++){
     double d=abs(i*6.-2100-X);
     double v=d-(485+83*amp)*a;
     if(abs(v)>439)continue;
     impulse[i]+=(id%2?-1.:1.)*amp*(G(v,6,81)-.51*G(v,-92,76))*S(-.045,.033,a)*S(1.49,.091,a);
    }
  }
  if(t>=47.04 && t<56.4){
    for(auto b:melody){
      const double age=t-b.at;
      if(age<-.217||age>.72)continue;
      const double amp=-b.up*G(age,0.,age<0.?.103:.149)
                     +.34*b.up*G(age,.209,.115);
      for(int i=212;i<=488;i++){
         double d=i*6.-2100-b.x;
         impulse[i]+=(amp/24.)*G(d,0,109.+168.*abs(age));
      }
    }
  }
  fat=(21+13*reach+16*cos(.71*c+.3)+9*pluck+29*hiss)*(1.-.86*pull)*(1.-.68*calm);
  core.y+=jump*10*show*S(35.96,37.,t);
  if(t<36.43)core=mix(Deep(t).centre(),core,S(35.91,36.43,t));
 }
 double impactAt(double x)const{double i=clamp(350+x/6.,0.,699.99);int j=int(i);return mix(impulse[j],impulse[j+1],i-j);}
 double water(double x)const{
  double start=Deep(t).roof(x+baseX)-core.y;
  double b=60+34*cos(.73*c)+35*G(t,46.8,1.41)+66*hiss;
  double w=b*(sin(.0052*x-.941*c)-sin(-.941*c))+27*(cos(.0081*x+.80*c)-cos(.8*c));
  double nod=24*impactAt(x);
  double fray=hiss*(3.7*sin(.045*x+t*9.7)+6.8*cos(.027*x-t*5.29));
  return mix(start,(1.-.69*calm)*w,drift)*(1.-pull)+show*(nod*(1.-.55*calm)+fray);
 }
 V at(double x,double y=0)const{
  return core+V{x,water(x)+y}.rot(angle);
 }
 double span(double x)const{
  return (.83+.32*cos(x*.008+c*.9)+.22*sin(.013*x-.78*c)+.21*abs(impactAt(x)))*fat;
 }
 // Tangents from the very same displaced stream drive both the backing and foreground halves of each ripple.
 V pool(Beat b,double R,double q)const{
  double m=sin(q);
  double u=b.a/b.life;
  double cap=1.+.058*sin(3*q-c+b.i)+.045*cos(2*q+.64*c)+.021*sin(5*q-b.i*.94+c);
  double x=b.X+R*cos(q)*cap;
  double h=over*cap*R*m*(1.02+.084*cos(c+2*b.i));
  double hold=(1.-(.54+.32*over)*S(0.,271.,R))*(1-.51*calm);
  double y=mix(water(b.X),water(x),hold);
  return core+V{x,y+h}.rot(angle);
 }
 void ring(Beat b,bool front){
  double u=b.a/b.life;
  if(openHarp()>=1.)return;
  if(u<0 || u>=1||!b.ring||show<.003)return;
  // The impact arrives immediately. The rest of the gesture travels out and thins.
  double lead=1-exp(-b.a*17.);
  double R=(17+(72*lead+408*(1-pow(1-u,1.61)))*b.amp)*(.94+.09*sin(c*.53+b.i));
  double w=23.3*b.amp*S(-.021,.047,b.a)*pow(1.-u,.81)*(.91+.09*cos(7*u))*show;
  w*=(.80+.20*S(0.,.071,b.a))*(1.-openHarp());
  double start=front?0:pi;
  auto part=[&](C col,double r,double a,double s,double width,double bias){
   lens(col,[&](double q){return pool(b,r*R,q);},start+a,start+a+s,width*w,bias,53);
  };
  // The nearer rim threads back across the band. The far rim enters behind it.
  if(front){
    part(ink,1,.03,3.06,1.39,.94);
    part(b.i%3==0?blue:cyan,1,.08,3.,.83,.71);
    part(b.i%3==0?cyan:blue,.91,.12,2.38,.28,1.18);
    part(b.i%3==0?cyan:bone,1.015,1.19,1.64,.16,1.62);
    
  }else{
    part(blue,1.,.029,3.06,1.22,1.12);
    part(cyan,.97,.16,2.79,.58,1.31);
    part(bone,.89,.32,1.48,.147,.72);
    
  }
  if(b.amp>.94){
    if(b.amp>1.15)part(front?cyan:blue,.71,.19,2.16,.18,.63);
    for(int j=0;j<4;j++){
      double q=start+2.91-.104*j;
      auto p=pool(b,R*1.081,q);
      pearl(p,p-pool(b,1.081*R,q-.014),w*(.21-.04*j),1.5,j==0?bone:cyan);
    }
  }
 }
 void attack(Beat b){
  if(show<.002||b.a>.911)return;
  double a=b.a;V p=at(b.X);
  double dir=b.i%2?-1.:1.;
  // The treble is a gleam that arrives at the rim just as it crests,
  // then divides along the wave. It is never a detached overlay.
  if(t>46.96){
    for(auto key:melody){
      if(abs(b.a-(t-key.at))>.003)continue;
      dir=-1.;
      double flash=G(a,.0,a<0.?.037:.085),stride=S(-.104,.38,a);
      double r=key.up/75.;
      double x=b.X;
      for(int s:{-1,1}){
         double along=x+s*stride*293.;
         auto glint=[&](double q){
           double z=along+s*q*(119+54*stride);
           return at(z,-span(z)*(.85+.18*cos(2.4*q)));
         };
         double h=r*show*S(-.128,-.008,a)*S(.38,.037,a);
         lens(bone,glint,-.47,1.,(5.+7.*flash)*h,.79,43);
         V v=glint(.672)-glint(.55);
         pearl(glint(.696),v,h*(3.+3.*flash),2.41,cyan);
      }
    }
  }
  if(a<0.){
    double r=S(-.186,0.,a);
    V v=V{.23,dir}.rot(angle);
    pearl(p-v*182*sq(1-r),v,8.91*r*b.amp*show,2.1,bone);return;
  }
  double k=show*b.amp*(b.ring?1.:.68);
  // Bright local onset and capillary jets. No cut in the camera track.
  double attack=G(a,.008,.088);
  ellipse(p,k*(12+39*attack)*S(.35,.027,a),12*k*attack,angle,bone);
  for(int j=0;j<2;j++){
   double u=a/.89;
   double x=b.X+(j?1:-1)*(492*u+46);
   double l=(.5+.5*b.amp)*(169-91*u);
   if(u<1.)lens(j?bone:cyan,[&](double v){return at(v,(j?-.38:.4)*span(v));},x-l,x+l,show*(3+10*b.amp)*(b.ring?1.:.58)*S(-.025,.055,a)*pow(1.-u,.93),.75+1.08*j,32);
  }
  for(int i=0;i<7;i++){
   int key=b.i*52+i;
   double u=a/(.33+.58*rnd(key));if(u>1.)continue;
   double x=b.X+(rnd(key+94)-.5)*268*u;
   double h=(i%3?dir:-dir)*(34+95*rnd(key+23))*b.amp;
   V d={2*(x-b.X),h*(3.96-7.91*u)};
   V q=at(x,4*u*(1-u)*h);
   pearl(q,d.rot(angle),taper(u,.38)*k*(3+5.1*rnd(key+70)),1.83,i==1?bone:i%3?cyan:blue);
  }
 }
 #include "harp.h"
 void flow(){
  // A changing section of the sea rises behind the note, then folds down into the first band.
  if(t<37.66){
   Deep w(t);
   if(t<36.78){
     save();bank([&](double x){return w.roof(x);},false);clip();
     w.air(803,35.91,118,100);pop();
   }
   save();tr({0,-1381*S(35.91,37.65,t)});w.paintSurface();pop();
  }
  dust(t,.56*show);
  for(auto b:beat)ring(b,false);
  double widen=S(35.91,36.85,t);
  for(int j=-2;j<=2;j++){
    if(!j||j==-2)continue;
    double m=widen*show*(1.-.83*pull);
    double l=.5+.5*sin(c*.73+j*.8);
    double width=m*(1.-.94*calm)*(abs(j)==1?11:2.8)*(.5+.82*l+.41*pluck);
    auto F=[&](double x){return at(x,m*j*(98+56*cos(.0041*x+.58*c+j)+81*sin(.0058*x-c*.84))+show*29*sin(j*3.1+.009*x+c));};
    double dx=407*sin(j*.91+c*.66);
    lens(abs(j)==2&&j<0?cyan:blue,F,-1230+dx,1240+dx,width,1.04,175);
    if(j==-1){
     lens(j==1?cyan:bone,F,dx-891,dx+181,width*.24,1.47,89);
     
    }
  }
  harp();
  ligament();
  if(t<56.445)for(auto b:beat){
   if(b.ring&&b.a>=0&&b.a<b.life){
    // the stream opens at each accent, nesting its negative space into the front of the ripple
    double u=b.a/b.life;
    double size=b.amp*(.38+.62*calm)*show*(1.-openHarp());
    double l=(26+191*size)*taper(pow(u,.49),.79);
    if(l>.2){
     auto center=[&](double v){return at(b.X+v*l);};
     double h=20*size*taper(pow(u,.47),.72);
     lens(ink,center,-1.,1.,h,.88,46);
     if(b.amp>.95)lens(bone,[&](double x){return center(x)+V{0,h};},-.73,.62,h*.18,1.46,32);
    }
   }
   ring(b,true);
  }
 }

#include "ligament.h"
#include "chime.h"
};
