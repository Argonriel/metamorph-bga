// Inside Flight::Sky. The lake enters behind the porous skin. Its height,
// phase, glints and moving reflection are shared across the handoff to Coda.
static double horizon(double time,double original){
   if(time>=210.88)return original;
   static constexpr Mark<double> keys[]={
     {202.36,1100},{202.77,851},{203.11,652},{203.36,626},{204.01,645},
     {204.77,654},{205.65,676},{206.40,709},{207.6,780},{208.8,805},
     {209.6,797},{210.19,780},{210.50,758},{210.75,722},{210.88,685},{211.01,642}};
   return mix(track(time,keys),original,S(210.75,210.88,time));
}
Sea lapping()const{
   Sea water(t-11405357./48000.);
   water.xs=mix(water.xs,p.x,.88*S(209.30,207.64,t));
   water.h0+=horizon(t,1180)-water.line(water.xs);
   water.rad=26.+4.6*sin((t-213.10)*.46);
   return water;
}
void lake()const{
   Sea s=lapping();
   save();bank([&](double x){return s.line(x)-.74;},false,317);clip();
   s.sea();pop();
}
struct Jet{
   double x,h,lean,take;
};
// Two sweeps. The distant sheet recoils first. The lip of the near one
// lags behind it. Each bead has a parent lip and an indexed star.
static constexpr Jet jets[]={
  {-397,299,-144,204.00},{-228,335,-107,203.40},{-84,235,-46,204.60},
  {136,197,68,203.40},{263,364,85,204.00},{416,249,151,204.60},
  {-431,227,-179,205.05},{-276,337,-139,205.80},{-62,248,-144,206.40},
  {93,211,57,205.65},{236,362,164,205.95},{399,172,123,205.05}};
struct Bead{int lip;double r,when,detach;};
// Ordering follows Lights::atlas, including the small paired stars.
static constexpr Bead beads[]={
 {1,22,207.30,0},{2,19,207.60,0},{6,18,208.20,0},{7,11,208.05,.103},
 {10,11,208.35,.115},{3,20,207.15,0},{11,25,208.20,0},{5,15,207.60,.04},
 {9,21,208.35,0},{1,13,207.45,.142},{7,31,208.05,0},{0,10,207.30,.122},
 {4,17,207.45,0},{11,10,208.05,.12},{5,12,207.60,.168},{4,13,207.45,.162},
 {3,13,207.15,.167},{8,14,208.35,.125},{0,17,207.30,0},{6,12,208.20,.138},
 {9,10,208.35,.113},{10,32,208.80,0}};
static double basin(double time){
    return horizon(time,1180)+98.+16.*sin(3.6*(time-203.1));
}
static double axis(double time){return 726.+72.*S(203.21,205.75,time)-43.*S(205.80,207.22,time);}
static double unfold(double time,bool fore){
    return S(fore?203.12:203.055,fore?203.97:203.53,time)*S(fore?207.34:205.22,fore?206.01:204.24,time);
}
static V foot(double time,double x,bool fore){
    double f=min(1.,abs(x)/550.);
    return {axis(time)+x,basin(time)+(fore?1:-1)*(47.-31.*f*f)+24.*sin(x*.007+time*3.)+x*.083*sin(time*2.94+.85)};
}
static V tip(double time,int j){
    const auto& a=jets[j];
    bool fore=j>=6;
    double u=time-a.take;
    double start=fore?203.14:203.07;
    double spread=S(start,fore?204.21:203.61,time);
    double s=(1.+.043*sin(time*3.1+j*1.43))*(.39+.61*spread);
    double dx=a.x*s;
    V base=foot(time,dx,fore);
    double up=unfold(time,fore),small=fore?.23:.27;
    double live=exp(-sq(u/(u<0?(fore?.52:.44):.434)));
    double lag=S(start,min(a.take,start+(fore?.69:.41)),time);
    double wave=sin(time*4.71+.013*a.x+(fore?1.23:0.));
    double A=up*(small+.102*wave)+(.96-small)*live*lag*S(0.,.41,up);
    A+=.21*up*G(time,fore?204.6:203.47,.34);
    return base+V{a.lean*A+46.*up*wave,-a.h*A-30.*up};
}
static V beadPath(int i,double time){
    const auto& b=beads[i];
    const Jet& j=jets[b.lip];
    double r=j.take+b.detach;
    double u=sat((time-r)/(b.when-r));
    V a=tip(r,b.lip),z=Lights::atlas[i].p;
    double dir=(j.x<0?-1.:1.);
    double lift=max(19.,(a.y-z.y)*.47);
    V v1=a+V{.39*(z.x-a.x)+dir*(b.detach>0?29.:69.),-lift};
    V v2=z+V{-.34*(z.x-a.x)+dir*(b.detach>0?-30.:32.),.34*(a.y-z.y)};
    double q=u*(1.+.24*(1.-u));
    double phase=q+.51*q*q*(1.-q);
    V pt=bez(a,v1,v2,z,phase);
    double drift=(i%2?1.:-1.)*taper(phase,1.29);
    if(i==16)pt.x-=80.*taper(phase,1.5);
    return pt+V{32.*sin(phase*4.63+i*7.51),17.*sin(phase*6.46+i*1.3)}*drift;
}
void curtain(bool fore)const{
   double h=unfold(t,fore);
   if(h<.0001)return;
   const double span=680.*(.43+.57*S(fore?203.12:203.05,fore?204.17:203.54,t));
   int id=fore?6:0;
   V top[8];
   top[0]=foot(t,-span,fore);top[7]=foot(t,span,fore);
   for(int i=1;i<=6;++i)top[i]=tip(t,id+i-1);
   auto hem=[&](double x){return foot(t,x,fore);};
   auto lip=[&](double u){
      int seg=clamp(int(u),0,6);
      double z=sat(u-seg);
      V l=top[seg],r=top[seg+1];
      double hx=(l.x+r.x)*.5;
      double base=hem(hx-axis(t)).y;
      // One rounded shoulder on either side of the low saddle.
      // Vary the tension and the radius at each neck as the bead detaches.
      double asym=.5+.14*sin(t*3.47+seg*1.1);
      double ht=h*(42.+27.*sin(1.776*seg+t*3.71)+8.*m.snap);
      double left=seg==0?0.:jets[id+seg-1].lean;
      double right=seg==6?0.:jets[id+seg].lean;
      double lenL=max(0.,base-l.y),lenR=max(0.,base-r.y);
      double leanL=left*lenL/350.,leanR=right*lenR/350.;
      double xmid=mix(l.x-leanL*.42,r.x-leanR*.42,asym);
      V m={xmid,hem(xmid-axis(t)).y-ht};
      double slope=h*.19*sin(seg+t*4.52)+.1*(r.y-l.y)/180.;
      V n={1.,slope};
      double U=(r.x-l.x)*.23;
      double bend=.69+.26*cos(4.5*t+seg*2.59);
      if(seg==0)return mix(hem(mix(l.x,r.x,z)-axis(t)),bez(l,l+V{span*.31,0},r+V{-leanR-112.*h,lenR*.87},r,z),S(0.,.16,h));
      if(seg==6)return mix(hem(mix(l.x,r.x,z)-axis(t)),bez(l,l+V{-leanL+128.*h,lenL*.80},r-V{span*.27,0},r,z),S(0.,.16,h));
      V out=z<asym ? bez(l,l+V{-.65*leanL+9.*h,lenL*bend},m-n*U,m,z/asym)
                   : bez(m,m+n*U,r+V{-.71*leanR-13.*h,lenR*(1.23-.56*bend)},r,(z-asym)/(1.-asym));
      return mix(hem(mix(l.x,r.x,z)-axis(t)),out,S(0.,.16,h));
   };
   auto sole=[&](double s){
      return hem(span*(s*2.-1.))+V{0.,(fore?32.:22.)*h*taper(s)};
   };
   auto edge=[&](double s){return lip(s*7.);};
   save();
   M(top[0]);for(int i=1;i<=301;i++)L(edge(i/301.));
   for(int i=150;i>=0;i--)L(sole(i/150.));clip();
   clear(blue);
   // Carve the lit upper side and sharp creases out of a single matte.
   auto flow=[&](double x){
     double phase=.011*x+3.88*t;
     return hem(x)+V{0.,h*(-39.+31.*sin(phase*.6)+21.*cos(.016*x-3.1*t))};
   };
   bank([&](double x){return flow(x-axis(t)).y;},true,350);
   fill(fore?cyan:ink);
   if(!fore){
      for(int j=0;j<6;j++){
         double a=j+1.;
         lens(blue,lip,a-.52,a-.01,12.*h,.62,44);
         lens(blue,lip,a+.01,a+.48,16.*h,.76,48);
      }
   }
   for(int j=0;j<6;j++){
      double mid=span*((j+.5)/3.-1.)+56.*sin(3.9*t+j);
      double width=133.+53.*sin(2.*t+j);
      auto stripe=[&](double u){
         auto q=flow(mid+width*u);
         return q+V{0.,h*(24.*sin(2.82*u+j+t*3.)+16.*u-22.)};
      };
      lens(j%3?blue:ink,stripe,-1.,1.,h*(8.+7.*sq(sin(t*3+j))),.8,60);
      if(j%2)lens(cyan,[&](double u){return stripe(u)+V{0.,18.*h};},-.64,1.,h*5.,.75,42);
   }
   for(int i=0;i<7;i++){
      lens(fore?bone:cyan,lip,i+.026,i+.945,(fore?9.8:9.)*h,1.12,61);
      if(!fore)lens(bone,lip,i+.16,i+.61,3.6*h,1.12,41);
      if(i==0)continue;
      V q=top[i];V f=hem(q.x-axis(t));
      double z=abs(q.y-f.y);
      double side=q.x<axis(t)?1.:-1.;
      auto cut=[&](double s){
          return mix(lip(i+side*.11),V{q.x+side*(88.+37.*sin(i+t*3.)),f.y+17.},s)+
            V{side*(-14.-10.*sin(4.*t+i)),max(0.,z-50.)*.24}*sin(pi*s);
      };
      lens(ink,cut,.21,.92,h*(13.+7.*cos(i+t*4)),.76,40);
      lens(fore?blue:cyan,cut,.01,.62,3.9*h,.86,34);
      for(int k=0;k<3;k++){
         double s=.32+.18*k+.043*cos(i+4.4*t+k);
         double w=h*(3.+13.*sq(rnd(i*25+k)))*S(16.,109.,z);
         ellipse(cut(s)+V{-side*(23.+k*3.),0.},w*1.31,w*.61,side*.82,k==2?bone:ink);
      }
   }
   for(int i=0;i<5;i++){
       double phase=1.6*i+3.7*t;
       double x=span*(.33*(i-2)+.1*cos(phase));
       auto glint=[&](double u){return hem(x+u*196.)+V{0.,h*(11.*cos(3.*u+phase)+18.*u)};};
       lens(i%2?cyan:ink,glint,-1.,1.,h*(5.+5.*sq(cos(phase))),1.2);
   }
   pop();
   for(int j=id;j<id+6;j++){
       const Jet& a=jets[j];
       V q=top[j-id+1];
       double life=t-a.take;
       double k=h*(.42+.58*S(.34,.0,life))*(.60+.40*G(life,0.,.18));
       V dir=V{a.lean,-a.h}.unit();
       double width=(j==7||j==10?25.:16.)*k;
       if(width>.2){
          auto tuft=[&](double f){return q-dir*(width*f*3.4)+dir.perp()*(width*.28*sin(pi*f));};
          lens(fore?cyan:blue,tuft,-.16,1.,width*.64,.56,36);
          pearl(q,dir,width,1.3,fore?cyan:blue);
          pearl(q+dir*(width*.53),dir,width*.37,1.13,fore?bone:cyan);
       }
   }
}
void sprayBack()const{
   for(int j=0;j<12;j++){
       const Jet& a=jets[j];
       // Small secondary spray turns back to the lake; only the longest
       // arcs continue into the sky. They all start at the same moving tip.
       for(int l=0;l<10;l++){
          int key=j*157+l*17;
          double start=a.take-.065+.23*rnd(key);
          double u=(t-start)/(.64+.58*rnd(key+1));
          if(u<=0.||u>=1.)continue;
          V startPt=tip(start,j);
          double width=(a.x<0?-1.:1.)*(310.*rnd(key+4)-83.);
          double lift=37.+139.*rnd(key+8),fall=basin(t)-startPt.y;
          V q=startPt+V{width*u,-4.*lift*u*(1.-u)+fall*u*u};
          V v={width,-4.*lift*(1.-2*u)+2.*fall*u};
          pearl(q,v,(1.5+5.*sq(rnd(key+2)))*taper(u,.6),1.03+2.2*sq(1.-u),l%4==0?bone:l%3?cyan:blue);
       }
   }
}
void rings(bool close)const{
   // The inner edge of the cell is stretched into the returning fronts.
   for(int n=0;n<6;n++){
      constexpr double off[]={203.075,203.32,204.0,204.74,205.65,206.4};
      double age=t-off[n],life=2.47-.126*n;
      if(age<0||age>=life)continue;
      double s=age/life,r=(n<2?323.:84.)+age*639./(1.+.34*s);
      double w=(n==0?9.5:6.)*S(0.,.23,age)*S(1.,.29,s);
      auto rim=[&](double a){
         double x=r*cos(a);
         return V{axis(t)+x,basin(t)+r*.144*sin(a)+17.*cos(3.*a+2.*t)+.034*x*sin(t*3.18)+8.*sin(x*.009-.52*t)};
      };
      if(close){
        lens(blue,[&](double a){return rim(a)+V{0.,w*.85};},.0,pi,1.6*w,.7,123);
        lens(cyan,rim,.0,pi,w,.69,126);
        lens(bone,rim,.88+.54*cos(3*t+n),2.08+.61*cos(t*3+n),w*.74,1.09,86);
      }else{
        auto farEdge=[&](double a){
           V q=rim(a);double base=basin(t);
           q.y=base+80.*tanh((q.y-base)/80.);
           return q;
        };
        lens(n%2?cyan:blue,farEdge,pi+.09,6.22,w*.58*S(985.,430.,r),.88,90);
      }
   }
}
void constellation()const{
   for(int i=0;i<int(size(beads));i++){
      const auto& star=Lights::atlas[i];
      const auto& b=beads[i];
      double lift=jets[b.lip].take+b.detach;
      double u=sat((t-lift)/(b.when-lift));
      if(t<lift)continue;
      V q=beadPath(i,t);
      V v=(beadPath(i,min(b.when,t+.004))-beadPath(i,t-.004)).unit();
      double w=b.r*(.65+.35*S(0.,.13,u))*(1.-.15*u)*(1.-S(.67,1.,u))*S(lift,lift+.063,t);
      double r=Lights::dotSize(star)*S(lift,lift+.041,t);
      double pulse=hit(t,b.when,.148,.061);
      double glimmer=S(b.when-.46,b.when,t);
      C c=tint(star.color,Lights::dye(star),S(b.when+.035,b.when+.39,t));
      V core=q;
      if(w>.15){
        // Sample the unmodified path for specks only. Leave clean space
        // between each airborne bead and its three loose particles.
        double lag=min(t-lift,.27+.22*(b.r/32.))*S(1.,.76,u);
        if(lag>0.003){
           auto wake=[&](double s){return beadPath(i,t-s*lag);};
           for(int k=0;k<3;k++){
             double a=.61+.22*k;
             pearl(wake(a)+v.perp()*(w*(k%2?-.73:1.1)),v,(.12+.057*k)*w,1.6,k==0?bone:cyan);
           }
        }
        // The paper-coloured rim folds toward its highlight, leaving a point.
        double len=1.+.71*sq(1.-u);
        double round=S(.08,.93,u);
        // Keep the highlight on the windward face, independent of changes
        // in the flight direction as the horizontal velocity crosses zero.
        V dir=mix(v,V{.0,-1.},round).unit();
        C color=i%4==0?blue:cyan;
        lensDrop(q,dir,w,len,color,1.54*t+i);
        core=q+(dir*(.42*len)-dir.perp()*.36)*(w*(1.-glimmer));
        lens(bone,[&](double a){return q+dir*(cos(a)*w*len*.86)+dir.perp()*(sin(a)*w*.83);},-1.14,.53,w*.113,.98,24);
      }
      ball(core,r*(.32+.68*S(.52,.95,u))+w*.079+pulse*5.,tint(c,bone,max(pulse,glimmer*S(b.when+.25,b.when,t))));
      if(pulse>.035){
         // A tiny pinprick, never a persistent star glyph.
         double a=(b.r*.63+7.)*pulse;
         lens(bone,[&](double x){return q+V{x*a,0};},-1.,1.,2.9*pulse,1.,19);
      }
   }
}
void burst()const{
   curtain(false);
   spray({726,679},t-203.10,72,158,-1.57,2.64,618,8.5,1.09);
   curtain(true);
   sprayBack();
   rings(true);
   constellation();
}
